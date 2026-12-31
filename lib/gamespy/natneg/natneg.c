#include "nninternal.h"
#include "../common/gsAvailable.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned char NNMagicData[] = {NN_MAGIC_0, NN_MAGIC_1, NN_MAGIC_2,
                               NN_MAGIC_3, NN_MAGIC_4, NN_MAGIC_5};

static DArray negotiate_list = NULL;
static unsigned int matchup1ip = 0;
static unsigned int matchup2ip = 0;
static unsigned int matchup3ip = 0;
static int activeNatify = 0;
static SOCKET ertSock = INVALID_SOCKET;
static SOCKET mappingSock = INVALID_SOCKET;
static NatType natType = unknown;
static NatMappingScheme natMappingScheme = unrecognized;
static gsi_time natifyStartTime = 0;
static NatDetectionResultsFunc natifyCallback = NULL;
static NAT nat;

char* Matchup3Hostname = NULL;
char* Matchup2Hostname = NULL;
char* Matchup1Hostname = NULL;

typedef struct _Negotiator {
  SOCKET negotiateSock;
  SOCKET gameSock;
  int cookie;
  int clientindex;
  NegotiateState state;
  int initAckRecv[4];
  int retryCount;
  int maxRetryCount;
  gsi_time retryTime;
  unsigned int guessedIP;
  unsigned short guessedPort;
  unsigned char gotRemoteData;
  unsigned char sendGotRemoteData;
  NegotiateProgressFunc progressCallback;
  NegotiateCompletedFunc completedCallback;
  void* userdata;
  NegotiateResult result;
  SOCKET connectedSocket;
  struct sockaddr_in remoteaddr;
} Negotiator, *NegotiatorPtr;

void NNFreeNegotiateList(void) {
  if (negotiate_list != NULL) {
    ArrayFree(negotiate_list);
    negotiate_list = NULL;
  }
}

#pragma dont_inline on
static unsigned int GetLocalIP_natneg(void) {
  int num_local_ips;
  struct hostent* phost;
  struct in_addr* addr;
  unsigned int localip = 0;

  phost = getlocalhost();
  if (phost == NULL)
    return 0;

  for (num_local_ips = 0;; num_local_ips++) {
    addr = (struct in_addr*)phost->h_addr_list[num_local_ips];
    if (addr == NULL)
      break;
    if (addr->s_addr != htonl(0x7f000001)) {
      localip = addr->s_addr;
      if (IsPrivateIP(addr))
        return localip;
    }
  }

  return localip;
}
#pragma dont_inline reset

static unsigned short GetLocalPort(SOCKET sock) {
  struct sockaddr_in saddr;
  int saddrlen = sizeof(saddr);
  if (gsiSocketIsError(getsockname(sock, (struct sockaddr*)&saddr, &saddrlen)))
    return 0;
  return saddr.sin_port;
}

static int CheckMagic(char* data) {
  return (memcmp(data, NNMagicData, NATNEG_MAGIC_LEN) == 0);
}

static void SendPacket(SOCKET sock, unsigned int toaddr, unsigned short toport,
                       void* data, int len) {
  struct sockaddr_in saddr;
  saddr.sin_family = AF_INET;
  saddr.sin_port = htons(toport);
  saddr.sin_addr.s_addr = toaddr;
  sendto(sock, (const char*)data, len, 0, (struct sockaddr*)&saddr,
         sizeof(struct sockaddr_in));
}

static NegotiatorPtr FindNegotiatorForCookie(int cookie) {
  int i;
  if (negotiate_list == NULL)
    return NULL;
  for (i = 0; i < ArrayLength(negotiate_list); i++) {
    NegotiatorPtr neg = (NegotiatorPtr)ArrayNth(negotiate_list, i);
    if (neg->cookie == cookie)
      return neg;
  }
  return NULL;
}

static NegotiatorPtr AddNegotiator(void) {
  Negotiator neg;
  memset(&neg, 0, sizeof(neg));
  if (negotiate_list == NULL)
    negotiate_list = ArrayNew(sizeof(Negotiator), 4, NULL);
  ArrayAppend(negotiate_list, &neg);
  return (NegotiatorPtr)ArrayNth(negotiate_list,
                                 ArrayLength(negotiate_list) - 1);
}

static void RemoveNegotiator(NegotiatorPtr neg) {
  int i;
  for (i = 0; i < ArrayLength(negotiate_list); i++) {
    if (neg == (NegotiatorPtr)ArrayNth(negotiate_list, i)) {
      ArrayRemoveAt(negotiate_list, i);
      return;
    }
  }
}

static inline void SendReport(NegotiatorPtr neg) {
  NatNegPacket p;
  struct in_addr addr;

  memcpy(p.magic, NNMagicData, NATNEG_MAGIC_LEN);
  p.version = NN_PROTVER;
  p.packettype = NN_REPORT;
  p.cookie = (int)htonl((unsigned int)neg->cookie);
  p.Packet.Report.clientindex = (unsigned char)neg->clientindex;
  p.Packet.Report.negResult =
      (unsigned char)(neg->result == nr_success ? gsi_true : gsi_false);
  p.Packet.Report.natType = natType;
  p.Packet.Report.natMappingScheme = natMappingScheme;

  if (strlen(__GSIACGamename) > 0)
    memcpy(p.Packet.Report.gamename, __GSIACGamename,
           sizeof(p.Packet.Report.gamename));

  addr.s_addr = matchup1ip;
  gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network, GSIDebugLevel_Notice,
                "Sending REPORT to %s:%d (result: %d)\n", inet_ntoa(addr),
                MATCHUP_PORT1, p.Packet.Report.negResult);

  SendPacket(neg->negotiateSock, matchup1ip, MATCHUP_PORT1, &p,
             REPORTPACKET_SIZE);
}

static void StartReport(NegotiatorPtr neg, NegotiateResult result,
                        SOCKET gamesocket, struct sockaddr_in* remoteaddr) {
  neg->result = result;
  neg->connectedSocket = gamesocket;
  if (remoteaddr != NULL)
    memcpy(&neg->remoteaddr, remoteaddr, sizeof(struct sockaddr_in));

  if (result == nr_deadbeatpartner || result == nr_inittimeout) {
    neg->state = ns_finished;
    neg->completedCallback(neg->result, neg->connectedSocket, &neg->remoteaddr,
                           neg->userdata);
    NNCancel(neg->cookie);
  } else {
    SendReport(neg);
    neg->state = ns_reportsent;
    neg->retryTime = current_time() + REPORT_RETRY_TIME;
    neg->retryCount = 0;
    neg->maxRetryCount = REPORT_RETRY_COUNT;
  }
}

static void SendInitPackets(NegotiatorPtr neg) {
  char buffer[INITPACKET_SIZE + 64];
  NatNegPacket* p = (NatNegPacket*)buffer;
  struct in_addr addr;
  unsigned int localip;
  unsigned short localport;
  int packetlen;

  memcpy(p->magic, NNMagicData, NATNEG_MAGIC_LEN);
  p->version = NN_PROTVER;
  p->packettype = NN_INIT;
  p->cookie = (int)htonl((unsigned int)neg->cookie);
  p->Packet.Init.clientindex = (unsigned char)neg->clientindex;
  p->Packet.Init.usegameport =
      (unsigned char)((neg->gameSock == INVALID_SOCKET) ? 0 : 1);

  localip = ntohl(GetLocalIP_natneg());
  buffer[15] = (char)((localip >> 24) & 0xFF);
  buffer[16] = (char)((localip >> 16) & 0xFF);
  buffer[17] = (char)((localip >> 8) & 0xFF);
  buffer[18] = (char)(localip & 0xFF);
  buffer[19] = 0;
  buffer[20] = 0;

  strcpy(buffer + INITPACKET_SIZE, __GSIACGamename);
  packetlen = INITPACKET_SIZE + (int)strlen(__GSIACGamename) + 1;

  if (p->Packet.Init.usegameport && !neg->initAckRecv[NN_PT_GP]) {
    p->Packet.Init.porttype = NN_PT_GP;
    addr.s_addr = matchup1ip;
    gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network,
                  GSIDebugLevel_Notice, "Sending INIT (GP) to %s:%d...\n",
                  inet_ntoa(addr), MATCHUP_PORT1);
    SendPacket(neg->gameSock, matchup1ip, MATCHUP_PORT1, p, packetlen);
  }

  if (!neg->initAckRecv[NN_PT_NN1]) {
    p->Packet.Init.porttype = NN_PT_NN1;
    addr.s_addr = matchup1ip;
    gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network,
                  GSIDebugLevel_Notice, "Sending INIT (NN1) to %s:%d...\n",
                  inet_ntoa(addr), MATCHUP_PORT1);
    SendPacket(neg->negotiateSock, matchup1ip, MATCHUP_PORT1, p, packetlen);
  }

  localport = ntohs(GetLocalPort(
      p->Packet.Init.usegameport ? neg->gameSock : neg->negotiateSock));
  buffer[19] = (char)((localport >> 8) & 0xFF);
  buffer[20] = (char)(localport & 0xFF);

  if (!neg->initAckRecv[NN_PT_NN2]) {
    p->Packet.Init.porttype = NN_PT_NN2;
    addr.s_addr = matchup2ip;
    gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network,
                  GSIDebugLevel_Notice, "Sending INIT (NN2) to %s:%d...\n",
                  inet_ntoa(addr), MATCHUP_PORT2);
    SendPacket(neg->negotiateSock, matchup2ip, MATCHUP_PORT2, p, packetlen);
  }

  if (!neg->initAckRecv[NN_PT_NN3]) {
    p->Packet.Init.porttype = NN_PT_NN3;
    addr.s_addr = matchup3ip;
    gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network,
                  GSIDebugLevel_Notice, "Sending INIT (NN3) to %s:%d...\n",
                  inet_ntoa(addr), MATCHUP_PORT3);
    SendPacket(neg->negotiateSock, matchup3ip, MATCHUP_PORT3, p, packetlen);
  }

  neg->retryTime = current_time() + INIT_RETRY_TIME;
  neg->maxRetryCount = INIT_RETRY_COUNT;
}

static inline void SendPingPacket(NegotiatorPtr neg) {
  NatNegPacket p;
  struct in_addr addr;

  memcpy(p.magic, NNMagicData, NATNEG_MAGIC_LEN);
  p.version = NN_PROTVER;
  p.packettype = NN_CONNECT_PING;
  p.cookie = (int)htonl((unsigned int)neg->cookie);
  p.Packet.Connect.remoteIP = neg->guessedIP;
  p.Packet.Connect.remotePort = htons(neg->guessedPort);
  p.Packet.Connect.gotyourdata = neg->gotRemoteData;
  p.Packet.Connect.finished = (unsigned char)(neg->state == ns_connectping ? 0 : 1);

  addr.s_addr = neg->guessedIP;
  gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network, GSIDebugLevel_Notice,
                "Sending PING to %s:%d (got remote data: %d)\n",
                inet_ntoa(addr), neg->guessedPort, neg->gotRemoteData);

  SendPacket((neg->gameSock != INVALID_SOCKET) ? neg->gameSock
                                               : neg->negotiateSock,
             neg->guessedIP, neg->guessedPort, &p, CONNECTPACKET_SIZE);

  neg->retryTime = current_time() + PING_RETRY_TIME;
  neg->maxRetryCount = PING_RETRY_COUNT;
  if (neg->gotRemoteData)
    neg->sendGotRemoteData = 1;
}

static unsigned int NameToIp(const char* name) {
  unsigned int ret;
  struct hostent* hent;

  ret = inet_addr(name);
  if (ret == INADDR_NONE) {
    hent = gethostbyname(name);
    if (!hent)
      return 0;
    ret = *(unsigned int*)hent->h_addr_list[0];
  }
  return ret;
}

static unsigned int ResolveServer(const char* overrideHostname,
                                  const char* defaultHostname) {
  char hostname[64];

  if (overrideHostname == NULL) {
    snprintf(hostname, sizeof(hostname), "%s.%s", __GSIACGamename,
             defaultHostname);
    overrideHostname = hostname;
  }
  return NameToIp(overrideHostname);
}

static int ResolveServers(void) {
  if (matchup1ip == 0)
    matchup1ip = ResolveServer(Matchup1Hostname, MATCHUP1_HOSTNAME);
  if (matchup2ip == 0)
    matchup2ip = ResolveServer(Matchup2Hostname, MATCHUP2_HOSTNAME);
  if (matchup3ip == 0)
    matchup3ip = ResolveServer(Matchup3Hostname, MATCHUP3_HOSTNAME);

  if (matchup1ip == 0 || matchup2ip == 0 || matchup3ip == 0)
    return 0;
  return 1;
}

static int CheckNatifyStatus(SOCKET sock) {
  int active = 1;

  if (sock != INVALID_SOCKET) {
    if (current_time() - natifyStartTime < NATIFY_TIMEOUT) {
      active = NatifyThink(sock, &nat);
    } else {
      active = 0;
    }

    if (!active) {
      gsi_bool success = DetermineNatType(&nat);
      natifyCallback(success, nat);
      natType = nat.natType;
      natMappingScheme = nat.mappingScheme;

      if (ertSock != INVALID_SOCKET)
        closesocket(ertSock);
      ertSock = INVALID_SOCKET;
      if (mappingSock != INVALID_SOCKET)
        closesocket(mappingSock);
      mappingSock = INVALID_SOCKET;
    }
  }

  return active;
}

NegotiateError
NNBeginNegotiationWithSocket(SOCKET gamesocket, int cookie, int clientindex,
                             NegotiateProgressFunc progresscallback,
                             NegotiateCompletedFunc completedcallback,
                             void* userdata) {
  NegotiatorPtr neg;

  if (__GSIACResult != GSIACAvailable)
    return ne_socketerror;

  if (!ResolveServers())
    return ne_dnserror;

  neg = AddNegotiator();
  if (neg == NULL)
    return ne_allocerror;

  neg->gameSock = gamesocket;
  neg->clientindex = clientindex;
  neg->cookie = cookie;
  neg->progressCallback = progresscallback;
  neg->completedCallback = completedcallback;
  neg->userdata = userdata;
  neg->negotiateSock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
  neg->retryCount = 0;
  neg->gotRemoteData = 0;
  neg->sendGotRemoteData = 0;
  neg->guessedIP = 0;
  neg->guessedPort = 0;
  neg->maxRetryCount = 0;
  neg->result = nr_noresult;

  if (neg->negotiateSock == INVALID_SOCKET) {
    RemoveNegotiator(neg);
    return ne_socketerror;
  }

  SendInitPackets(neg);
  return ne_noerror;
}

void NNCancel(int cookie) {
  NegotiatorPtr neg = FindNegotiatorForCookie(cookie);
  if (neg == NULL)
    return;
  if (neg->negotiateSock != INVALID_SOCKET)
    closesocket(neg->negotiateSock);
  neg->negotiateSock = INVALID_SOCKET;
  neg->state = ns_canceled;
}

static void NegotiateThink(NegotiatorPtr neg) {
  static __attribute__((aligned(32))) char indata[NNINBUF_LEN];
  struct sockaddr_in saddr;
  int saddrlen = sizeof(struct sockaddr_in);
  int error;

  if (activeNatify) {
    activeNatify = CheckNatifyStatus(ertSock);
    activeNatify = CheckNatifyStatus(mappingSock);
  }

  if (neg == NULL)
    return;

  if (neg->state == ns_canceled) {
    gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Memory, GSIDebugLevel_Notice,
                  "Removing canceled negotiator\n");
    RemoveNegotiator(neg);
    return;
  }

  if (neg->negotiateSock != INVALID_SOCKET) {
    while (CanReceiveOnSocket(neg->negotiateSock)) {
      error = recvfrom(neg->negotiateSock, indata, NNINBUF_LEN, 0,
                       (struct sockaddr*)&saddr, &saddrlen);
      if (gsiSocketIsError(error)) {
        error = GOAGetLastError(neg->negotiateSock);
        gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network,
                      GSIDebugLevel_Notice, "RECV SOCKET ERROR: %d\n", error);
        break;
      }

      NNProcessData(indata, error, &saddr);
      if (neg->state == ns_canceled)
        break;
      if (neg->negotiateSock == INVALID_SOCKET)
        break;
    }
  }

  if (neg->state == ns_initsent || neg->state == ns_connectping) {
    if (current_time() > neg->retryTime) {
      if (neg->retryCount > neg->maxRetryCount) {
        gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network,
                      GSIDebugLevel_Notice, "RETRY FAILED...\n");
        if (neg->state == ns_initsent)
          StartReport(neg, nr_inittimeout, INVALID_SOCKET, NULL);
        else
          StartReport(neg, nr_pingtimeout, INVALID_SOCKET, NULL);
      } else {
        neg->retryCount++;
        if (neg->state == ns_initsent)
          SendInitPackets(neg);
        else
          SendPingPacket(neg);
        gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network,
                      GSIDebugLevel_Notice, "[retry]\n");
      }
    }
  }

  if (neg->state == ns_finished && current_time() > neg->retryTime) {
    struct sockaddr_in saddr2;
    saddr2.sin_family = AF_INET;
    saddr2.sin_port = htons(neg->guessedPort);
    saddr2.sin_addr.s_addr = neg->guessedIP;
    if (neg->gameSock == INVALID_SOCKET)
      StartReport(neg, nr_success, neg->negotiateSock, &saddr2);
    else
      StartReport(neg, nr_success, neg->gameSock, &saddr2);
  }

  if (neg->state == ns_initack && current_time() > neg->retryTime) {
    StartReport(neg, nr_deadbeatpartner, INVALID_SOCKET, NULL);
  }

  if (neg->state == ns_reportsent && current_time() > neg->retryTime) {
    if (neg->retryCount > neg->maxRetryCount) {
      gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network,
                    GSIDebugLevel_Notice, "REPORT retry FAILED...\n");
      neg->completedCallback(neg->result, neg->connectedSocket,
                             &neg->remoteaddr, neg->userdata);
      if (neg->gameSock == INVALID_SOCKET)
        neg->negotiateSock = INVALID_SOCKET;
      NNCancel(neg->cookie);
    } else {
      SendReport(neg);
      neg->retryCount++;
      neg->retryTime = current_time() + REPORT_RETRY_TIME;
    }
  }
}

void NNThink(void) {
  int i;

  if (negotiate_list == NULL || ArrayLength(negotiate_list) == 0) {
    NegotiateThink(NULL);
    return;
  }

  for (i = ArrayLength(negotiate_list) - 1; i >= 0; i--) {
    NegotiateThink((NegotiatorPtr)ArrayNth(negotiate_list, i));
  }
}

static void SendConnectAck(NegotiatorPtr neg, struct sockaddr_in* toaddr) {
  NatNegPacket p;

  memcpy(p.magic, NNMagicData, NATNEG_MAGIC_LEN);
  p.version = NN_PROTVER;
  p.packettype = NN_CONNECT_ACK;
  p.cookie = (int)htonl((unsigned int)neg->cookie);
  p.Packet.Init.clientindex = (unsigned char)neg->clientindex;

  SendPacket(neg->negotiateSock, toaddr->sin_addr.s_addr,
             ntohs(toaddr->sin_port), &p, INITPACKET_SIZE);
}

static void ProcessConnectPacket(NegotiatorPtr neg, NatNegPacket* p,
                                 struct sockaddr_in* fromaddr) {
  struct in_addr addr;

  addr.s_addr = p->Packet.Connect.remoteIP;
  gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network, GSIDebugLevel_Notice,
                "Got connect packet (finish code: %d), guess: %s:%d\n",
                p->Packet.Connect.finished, inet_ntoa(addr),
                ntohs(p->Packet.Connect.remotePort));

  if (p->Packet.Connect.finished == FINISHED_NOERROR)
    SendConnectAck(neg, fromaddr);

  if (neg->state >= ns_connectping)
    return;

  if (p->Packet.Connect.finished != FINISHED_NOERROR) {
    NegotiateResult err = nr_unknownerror;
    if (p->Packet.Connect.finished == FINISHED_ERROR_DEADBEAT_PARTNER)
      err = nr_deadbeatpartner;
    else if (p->Packet.Connect.finished == FINISHED_ERROR_INIT_PACKETS_TIMEDOUT)
      err = nr_inittimeout;
    StartReport(neg, err, INVALID_SOCKET, NULL);
    return;
  }

  neg->guessedIP = p->Packet.Connect.remoteIP;
  neg->guessedPort = ntohs(p->Packet.Connect.remotePort);
  neg->retryCount = 0;
  neg->state = ns_connectping;
  neg->progressCallback(ns_connectping, neg->userdata);
  SendPingPacket(neg);
}

static void ProcessPingPacket(NegotiatorPtr neg, NatNegPacket* p,
                              struct sockaddr_in* fromaddr) {
  struct in_addr addr;

  if (neg->state < ns_connectping)
    return;

  addr.s_addr = fromaddr->sin_addr.s_addr;
  gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network, GSIDebugLevel_Notice,
                "Got ping from: %s:%d (gotmydata: %d, finished: %d)\n",
                inet_ntoa(addr), ntohs(fromaddr->sin_port),
                p->Packet.Connect.gotyourdata, p->Packet.Connect.finished);

  neg->guessedIP = fromaddr->sin_addr.s_addr;
  neg->guessedPort = ntohs(fromaddr->sin_port);
  neg->gotRemoteData = 1;

  if (!p->Packet.Connect.gotyourdata) {
    SendPingPacket(neg);
  } else {
    if (neg->state == ns_connectping) {
      if (!neg->sendGotRemoteData)
        SendPingPacket(neg);
      neg->state = ns_finished;
      neg->retryTime = current_time() + FINISHED_IDLE_TIME;
    } else if (!p->Packet.Connect.finished) {
      SendPingPacket(neg);
    }
  }
}

static void ProcessInitPacket(NegotiatorPtr neg, NatNegPacket* p,
                              struct sockaddr_in* fromaddr) {
  switch (p->packettype) {
  case NN_INITACK:
    if (p->Packet.Init.porttype > NN_PT_NN3)
      return;
    neg->initAckRecv[p->Packet.Init.porttype] = 1;
    if (neg->state == ns_initsent) {
      if (neg->initAckRecv[NN_PT_NN1] && neg->initAckRecv[NN_PT_NN2] &&
          neg->initAckRecv[NN_PT_NN3] &&
          (neg->gameSock == INVALID_SOCKET || neg->initAckRecv[NN_PT_GP])) {
        neg->state = ns_initack;
        neg->retryTime = current_time() + PARTNER_WAIT_TIME;
        neg->progressCallback(neg->state, neg->userdata);
      }
    }
    break;
  case NN_ERTTEST:
    p->packettype = NN_ERTACK;
    SendPacket(neg->negotiateSock, fromaddr->sin_addr.s_addr,
               ntohs(fromaddr->sin_port), p, INITPACKET_SIZE);
    break;
  case NN_REPORT_ACK:
    neg->state = ns_reportack;
    neg->completedCallback(neg->result, neg->connectedSocket, &neg->remoteaddr,
                           neg->userdata);
    if (neg->gameSock == INVALID_SOCKET)
      neg->negotiateSock = INVALID_SOCKET;
    NNCancel(neg->cookie);
    break;
  default:
    break;
  }
}

void NNProcessData(char* data, int len, struct sockaddr_in* fromaddr) {
  NatNegPacket p;
  NegotiatorPtr neg;
  unsigned char ptype;
  struct in_addr addr;

  if (!CheckMagic(data))
    return;

  ptype = *(unsigned char*)(data + 7);
  addr.s_addr = fromaddr->sin_addr.s_addr;
  gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network, GSIDebugLevel_Notice,
                "Got data (%d bytes) from %s:%d\n", len, inet_ntoa(addr),
                ntohs(fromaddr->sin_port));

  if (ptype == NN_CONNECT || ptype == NN_CONNECT_PING) {
    if (len < CONNECTPACKET_SIZE)
      return;
    memcpy(&p, data, CONNECTPACKET_SIZE);
    neg = FindNegotiatorForCookie((int)ntohl((unsigned int)p.cookie));
    if (neg == NULL)
      return;
    if (ptype == NN_CONNECT)
      ProcessConnectPacket(neg, &p, fromaddr);
    else
      ProcessPingPacket(neg, &p, fromaddr);
  } else {
    if (len < INITPACKET_SIZE)
      return;
    memcpy(&p, data, INITPACKET_SIZE);
    neg = FindNegotiatorForCookie((int)ntohl((unsigned int)p.cookie));
    if (neg == NULL)
      return;
    ProcessInitPacket(neg, &p, fromaddr);
  }
}
