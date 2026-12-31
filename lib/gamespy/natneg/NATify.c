#include "nninternal.h"
#include "NATify.h"
#include <stdlib.h>

static char* AddrToString(unsigned int ip, unsigned short port, char* buf) {
  static char strings[2][22];
  static int strindex = 0;
  char* str;
  struct in_addr addr;

  if (buf != NULL) {
    str = buf;
  } else {
    strindex ^= 1;
    str = strings[strindex];
  }

  if (ip) {
    addr.s_addr = ip;
    if (port)
      sprintf(str, "%s:%d", inet_ntoa(addr), port);
    else
      sprintf(str, "%s", inet_ntoa(addr));
  } else if (port) {
    sprintf(str, ":%d", port);
  } else {
    str[0] = '\0';
  }

  return str;
}

static int natify_map3 = 0;
static int natify_map2 = 0;
static int natify_map1b = 0;
static int natify_map1a = 0;
static int natify_ert3 = 0;
static int natify_ert2 = 0;
static int natify_ert1 = 0;

#pragma dont_inline on
static unsigned int GetLocalIP(void) {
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

void OutputMapping(const AddressMapping* theMap) {
  if (theMap == NULL) {
    gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network,
                  GSIDebugLevel_Notice, "Mapping: NULL\n");
    return;
  }

  gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network, GSIDebugLevel_Notice,
                "Mapping: %s -> %s\n",
                AddrToString(theMap->privateIp, theMap->privatePort, NULL),
                AddrToString(theMap->publicIp, theMap->publicPort, NULL));
}

static int NatifyReceive(SOCKET sock, NAT* nat) {
  static __attribute__((aligned(32))) char indata[NNINBUF_LEN];
  NatNegPacket p;
  struct sockaddr_in saddr;
  int saddrlen = sizeof(struct sockaddr_in);
  int error;

  if (natify_ert1 && natify_ert2 && natify_ert3 && natify_map1a &&
      natify_map1b && natify_map2 && natify_map3) {
    return 0;
  }

  if (sock != INVALID_SOCKET) {
    while (CanReceiveOnSocket(sock)) {
      unsigned char ptype;
      error = recvfrom(sock, indata, NNINBUF_LEN, 0, (struct sockaddr*)&saddr,
                       &saddrlen);
      if (gsiSocketIsError(error)) {
        error = GOAGetLastError(sock);
        gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network,
                      GSIDebugLevel_Notice, "NATIFY RECV SOCKET ERROR: %d\n",
                      error);
        break;
      }

      if (memcmp(indata, NNMagicData, NATNEG_MAGIC_LEN) != 0)
        return 1;

      ptype = (unsigned char)indata[7];
      if (error < INITPACKET_SIZE)
        return 1;

      if (ptype == NN_ERTTEST) {
        memcpy(&p, indata, INITPACKET_SIZE);
        switch (p.Packet.Init.porttype) {
        case NN_PT_NN1:
          natify_ert1 = 1;
          gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network,
                        GSIDebugLevel_Notice, "Received ERT1 from %s\n",
                        AddrToString(saddr.sin_addr.s_addr,
                                     ntohs(saddr.sin_port), NULL));
          break;
        case NN_PT_NN2:
          nat->ipRestricted = gsi_false;
          natify_ert2 = 1;
          gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network,
                        GSIDebugLevel_Notice, "Received ERT2 from %s\n",
                        AddrToString(saddr.sin_addr.s_addr,
                                     ntohs(saddr.sin_port), NULL));
          break;
        case NN_PT_NN3:
          nat->portRestricted = gsi_false;
          natify_ert3 = 1;
          gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network,
                        GSIDebugLevel_Notice, "Received ERT3 from %s\n",
                        AddrToString(saddr.sin_addr.s_addr,
                                     ntohs(saddr.sin_port), NULL));
          break;
        default:
          break;
        }
      } else if (ptype == NN_ADDRESS_REPLY) {
        struct sockaddr_in localaddr;
        int namelen;
        unsigned short localport;

        memcpy(&p, indata, INITPACKET_SIZE);
        p.cookie = (int)ntohl((unsigned int)p.cookie);
        switch (p.cookie) {
        case packet_map1a:
          natify_map1a = 1;
          break;
        case packet_map1b:
          natify_map1b = 1;
          break;
        case packet_map2:
          natify_map2 = 1;
          break;
        case packet_map3:
          natify_map3 = 1;
          break;
        default:
          break;
        }

        nat->mappings[p.cookie].privateIp = GetLocalIP();
        namelen = sizeof(struct sockaddr_in);
        if (gsiSocketIsError(
                getsockname(sock, (struct sockaddr*)&localaddr, &namelen))) {
          localport = 0;
        } else {
          localport = localaddr.sin_port;
        }
        nat->mappings[p.cookie].privatePort = ntohs(localport);
        nat->mappings[p.cookie].publicIp = p.Packet.Init.localip;
        nat->mappings[p.cookie].publicPort = ntohs(p.Packet.Init.localport);

        gsDebugFormat(GSIDebugCat_NatNeg, GSIDebugType_Network,
                      GSIDebugLevel_Notice, "Received ADDRESS_REPLY from %s\n",
                      AddrToString(saddr.sin_addr.s_addr, ntohs(saddr.sin_port),
                                   NULL));
        OutputMapping(&nat->mappings[p.cookie]);
      }

      if (sock == INVALID_SOCKET)
        break;
    }
  }

  return 1;
}

int NatifyThink(SOCKET sock, NAT* nat) {
  return NatifyReceive(sock, nat);
}

gsi_bool DetermineNatType(NAT* nat) {
  nat->natType = unknown;
  nat->promiscuity = promiscuity_not_applicable;
  nat->qr2Compatible = gsi_true;

  if (nat->mappings[packet_map1a].publicIp == 0 ||
      nat->mappings[packet_map2].publicIp == 0 ||
      nat->mappings[packet_map3].publicIp == 0) {
    return gsi_false;
  }

  if (!nat->portRestricted && !nat->ipRestricted &&
      nat->mappings[packet_map1a].publicIp ==
          nat->mappings[packet_map1a].privateIp) {
    nat->natType = no_nat;
  } else if (nat->mappings[packet_map1a].publicIp ==
             nat->mappings[packet_map1a].privateIp) {
    nat->natType = firewall_only;
  } else if (!nat->ipRestricted && !nat->portRestricted &&
             abs(nat->mappings[packet_map3].publicPort -
                 nat->mappings[packet_map2].publicPort) >= 1) {
    nat->natType = symmetric;
    nat->promiscuity = promiscuous;
  } else if (nat->ipRestricted && !nat->portRestricted &&
             abs(nat->mappings[packet_map3].publicPort -
                 nat->mappings[packet_map2].publicPort) >= 1) {
    nat->natType = symmetric;
    nat->promiscuity = port_promiscuous;
  } else if (!nat->ipRestricted && nat->portRestricted &&
             abs(nat->mappings[packet_map3].publicPort -
                 nat->mappings[packet_map2].publicPort) >= 1) {
    nat->natType = symmetric;
    nat->promiscuity = ip_promiscuous;
  } else if (nat->ipRestricted && nat->portRestricted &&
             abs(nat->mappings[packet_map3].publicPort -
                 nat->mappings[packet_map2].publicPort) >= 1) {
    nat->natType = symmetric;
    nat->promiscuity = not_promiscuous;
  } else if (nat->portRestricted) {
    nat->natType = port_restricted_cone;
  } else if (nat->ipRestricted && !nat->portRestricted) {
    nat->natType = restricted_cone;
  } else if (!nat->ipRestricted && !nat->portRestricted) {
    nat->natType = full_cone;
  } else {
    nat->natType = unknown;
  }

  if (nat->mappings[packet_map1a].publicPort ==
          nat->mappings[packet_map1a].privatePort &&
      nat->mappings[packet_map2].publicPort ==
          nat->mappings[packet_map2].privatePort &&
      nat->mappings[packet_map3].publicPort ==
          nat->mappings[packet_map3].privatePort) {
    nat->mappingScheme = private_as_public;
  } else if (nat->mappings[packet_map1a].publicPort ==
                 nat->mappings[packet_map2].publicPort &&
             nat->mappings[packet_map2].publicPort ==
                 nat->mappings[packet_map3].publicPort) {
    nat->mappingScheme = consistent_port;
  } else if (nat->mappings[packet_map1a].publicPort ==
                 nat->mappings[packet_map1a].privatePort &&
             nat->mappings[packet_map3].publicPort -
                     nat->mappings[packet_map2].publicPort ==
                 1) {
    nat->mappingScheme = mixed;
  } else if (nat->mappings[packet_map3].publicPort -
                 nat->mappings[packet_map2].publicPort ==
             1) {
    nat->mappingScheme = incremental;
  } else {
    nat->mappingScheme = unrecognized;
  }

  if (nat->mappings[packet_map1b].publicPort != 0 &&
      nat->mappings[packet_map1a].publicPort !=
          nat->mappings[packet_map1b].publicPort) {
    nat->qr2Compatible = gsi_false;
  }

  return gsi_true;
}
