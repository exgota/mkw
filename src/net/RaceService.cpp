// Client of the GameSpy race service (NintendoRacingService.asmx): rankings, competitions, ghosts and score uploads.
// Every request writes a SOAP message, sends it, and a reply function reads the XML and passes the result on.
#include <rk_types.h>

extern "C" {
enum RaceServiceResult {
    RACE_SERVICE_OK = 0,
    RACE_SERVICE_ERROR_RESPONSE = 7,
    RACE_SERVICE_HTTP_ERROR = 0x64,
    RACE_SERVICE_PARSE_ERROR = 0x65,
    RACE_SERVICE_OUT_OF_MEMORY = 0x68,
    RACE_SERVICE_INVALID_PARAMETERS = 0x69,
    RACE_SERVICE_NOT_AVAILABLE = 0x6a,
    RACE_SERVICE_CANCELLED = 0x6b
};
enum { SOAP_OK = 0, SOAP_CANCELLED = 0x12, SERVICE_AVAILABLE = 1 };

extern int __GSIACResult;
extern char __GSIACGamename[];
char lbl_1_bss_4A68[0x80]; // address of the service

char* strcpy(char* to, const char* from);
void* memset(void* block, int value, u32 size);
int snprintf(char* out, u32 size, const char* format, ...);
void* gsimalloc(u32 size);
void gsifree(void* block);
int gsXmlMoveToStart(void* xml);
int gsXmlMoveToNext(void* xml, const char* name);
int gsXmlMoveToParent(void* xml);
int gsXmlReadChildAsInt(void* xml, const char* name, int* value);
int gsXmlReadChildAsStringNT(void* xml, const char* name, char* out, int size);
int gsXmlReadChildAsHexBinary(void* xml, const char* name, void* out, int size, int* length);
int gsXmlReadChildAsBase64Binary(void* xml, const char* name, void* out, int* length);
void* gsXmlCreateStreamWriter(const char** namespaces, int count);
int gsXmlWriteOpenTag(void* xml, const char* space, const char* tag);
int gsXmlWriteIntElement(void* xml, const char* space, const char* tag, int value);
int gsXmlWriteBase64BinaryElement(void* xml, const char* space, const char* tag, const void* data, int size);
int gsXmlWriteCloseTag(void* xml, const char* space, const char* tag);
int gsXmlCloseWriter(void* xml);
void gsXmlFreeWriter(void* xml);

typedef void (*RaceServiceCallback)(int soapResult, void* response, void* userData);
typedef void (*SoapReply)(int soapResult, void* request, void* xml, void* userData);
int gsiExecuteSoap_800F4234(const char* url, const char* action, void* xml, SoapReply reply, void* userData); // sends a SOAP request

struct CallbackData {
    RaceServiceCallback callback;
    void* userData;
};

struct RegionData {
    int id;
    char name[0x20];
};
struct RegionalDataResponse {
    int result;
    int responseCode;
    int regionCount;
    RegionData* regions;
    int unk10;
};

struct ContestGhost {
    int profileId;
    int courseId;
    int level;
    int size;
    void* data;
};
struct ContestDataResponse {
    int result;
    int responseCode;
    char* contestMessage;
    char* specialMessage;
    int ghostCount;
    ContestGhost* ghosts;
    int unk18;
};

struct Ranking {
    int ownerId;
    int rank;
    int time;
    int unk0C;
    int userDataSize;
    u8 userData[0x50];
};
struct RankingsResponse {
    int result;
    int responseCode;
    int count;
    Ranking* rankings;
    int unk10;
};

struct SubmitResponse {
    int result;
    int responseCode;
    int unk08;
};

// XML namespaces of a request
static const char raceNamespace[0x28] = "ns1=\"http://gamespy.net/RaceService/\"";
const char* lbl_1_data_E2C0[] = {raceNamespace};

// Sets the address of the service
char* fn_1_168FCC(const char* url) {
    return strcpy(lbl_1_bss_4A68, url);
}

// Reply to GetRegionalData
void fn_1_168FDC(int soapResult, void*, void* xml, void* userData) {
    CallbackData* data = (CallbackData*)userData;
    RegionalDataResponse response;
    int count;
    int i;

    memset(&response, 0, sizeof(response));
    if (soapResult == 0) {
        if (!gsXmlMoveToStart(xml) || !gsXmlMoveToNext(xml, "GetRegionalDataResult")) {
            response.result = RACE_SERVICE_PARSE_ERROR;
        } else if (!gsXmlReadChildAsInt(xml, "responseCode", &response.responseCode)) {
            response.result = RACE_SERVICE_PARSE_ERROR;
        } else if (response.responseCode != 0) {
            response.result = RACE_SERVICE_ERROR_RESPONSE;
        } else {
            count = 0;
            if (gsXmlReadChildAsInt(xml, "regioncount", &count) &&
                gsXmlMoveToNext(xml, "regionDataArray")) {
                response.regions = (RegionData*)gsimalloc(count * sizeof(RegionData));
                for (i = 0; i < count; i++) {
                    if (!gsXmlMoveToNext(xml, "RegionData") ||
                        !gsXmlReadChildAsInt(xml, "regionid", &response.regions[i].id) ||
                        !gsXmlReadChildAsStringNT(xml, "regionname", response.regions[i].name, 0x20)) {
                        gsifree(response.regions);
                        response.result = RACE_SERVICE_PARSE_ERROR;
                    }
                }
                response.regionCount = count;
                response.result = RACE_SERVICE_OK;
            }
        }
    } else {
        if (soapResult == SOAP_CANCELLED) {
            response.result = RACE_SERVICE_CANCELLED;
        } else {
            response.result = RACE_SERVICE_HTTP_ERROR;
        }
    }
    if (data->callback != 0) {
        data->callback(soapResult, &response, data->userData);
    }
    gsifree(data);
    gsifree(response.regions);
}

// Builds the address of the service on first use
static inline int checkService() {
    if (__GSIACResult == SERVICE_AVAILABLE) {
        if (lbl_1_bss_4A68[0] == 0) {
            snprintf(lbl_1_bss_4A68, 0x80, "http://%s.race.pubsvs.gs.nintendowifi.net/RaceService/NintendoRacingService.asmx", __GSIACGamename);
        }
        return 1;
    }
    return 0;
}

// Requests the list of regions. The game id is also sent as the region.
int fn_1_1691B4(int gameId, RaceServiceCallback callback, void* userData) {
    void* writer;
    if (!checkService()) {
        return RACE_SERVICE_NOT_AVAILABLE;
    }
    CallbackData* data = (CallbackData*)gsimalloc(sizeof(CallbackData));
    if (data == 0) {
        return RACE_SERVICE_OUT_OF_MEMORY;
    }
    data->callback = callback;
    data->userData = userData;

    writer = gsXmlCreateStreamWriter(lbl_1_data_E2C0, 1);
    if (writer != 0) {
        if (!gsXmlWriteOpenTag(writer, "ns1", "GetRegionalData") ||
            !gsXmlWriteIntElement(writer, "ns1", "gameid", gameId) ||
            !gsXmlWriteIntElement(writer, "ns1", "regionid", gameId) ||
            !gsXmlWriteCloseTag(writer, "ns1", "GetRegionalData") ||
            !gsXmlCloseWriter(writer)) {
            gsXmlFreeWriter(writer);
            return RACE_SERVICE_OUT_OF_MEMORY;
        }
        if (!gsiExecuteSoap_800F4234(lbl_1_bss_4A68, "SOAPAction: \"http://gamespy.net/RaceService/GetRegionalData\"", writer, fn_1_168FDC, data)) {
            gsXmlFreeWriter(writer);
            gsifree(data);
            return RACE_SERVICE_OUT_OF_MEMORY;
        }
    }
    return RACE_SERVICE_OK;
}

// Reply to GetContestData: messages and ghosts of a competition
void fn_1_16936C(int soapResult, void*, void* xml, void* userData) {
    CallbackData* data = (CallbackData*)userData;
    char* contestMessage;
    char* specialMessage;
    int i;
    ContestDataResponse response;

    contestMessage = (char*)gsimalloc(0x400);
    specialMessage = (char*)gsimalloc(0x400);
    memset(&response, 0, sizeof(response));
    response.responseCode = RACE_SERVICE_PARSE_ERROR;
    if (soapResult == 0) {
        if (!gsXmlMoveToStart(xml) ||
            !gsXmlMoveToNext(xml, "GetContestDataResult") ||
            !gsXmlReadChildAsInt(xml, "responseCode", &response.responseCode)) {
            response.result = RACE_SERVICE_PARSE_ERROR;
        } else if (response.responseCode != 0) {
            response.result = RACE_SERVICE_ERROR_RESPONSE;
        } else if (contestMessage == 0 || specialMessage == 0) {
            response.result = RACE_SERVICE_OUT_OF_MEMORY;
        } else if (!gsXmlReadChildAsStringNT(xml, "contestmessage", contestMessage, 0x400) ||
                   !gsXmlReadChildAsStringNT(xml, "specialmessage", specialMessage, 0x400) ||
                   !gsXmlReadChildAsInt(xml, "ghostcount", &response.ghostCount) ||
                   !gsXmlMoveToNext(xml, "contestGhostDataArray")) {
            response.result = RACE_SERVICE_PARSE_ERROR;
        } else {
            response.ghosts = (ContestGhost*)gsimalloc(response.ghostCount * sizeof(ContestGhost));
            if (response.ghosts == 0) {
                response.result = RACE_SERVICE_OUT_OF_MEMORY;
            } else {
                response.contestMessage = contestMessage;
                response.specialMessage = specialMessage;
                memset(response.ghosts, 0, response.ghostCount * sizeof(ContestGhost));
                for (i = 0; i < response.ghostCount; i++) {
                    if (!gsXmlMoveToNext(xml, "ContestGhostData") ||
                        !gsXmlReadChildAsInt(xml, "profileid", &response.ghosts[i].profileId) ||
                        !gsXmlReadChildAsInt(xml, "courseid", &response.ghosts[i].courseId) ||
                        !gsXmlReadChildAsInt(xml, "level", &response.ghosts[i].level) ||
                        !gsXmlReadChildAsHexBinary(xml, "rawdata", 0, 0x3e80, &response.ghosts[i].size)) {
                        gsifree(response.ghosts);
                        response.result = RACE_SERVICE_PARSE_ERROR;
                        break;
                    }
                    response.ghosts[i].data = gsimalloc(response.ghosts[i].size);
                    if (response.ghosts[i].data == 0) {
                        response.result = RACE_SERVICE_OUT_OF_MEMORY;
                        break;
                    }
                    memset(response.ghosts[i].data, 0, response.ghosts[i].size);
                    if (!gsXmlReadChildAsHexBinary(xml, "rawdata", response.ghosts[i].data, 0x3e80, &response.ghosts[i].size)) {
                        response.result = RACE_SERVICE_PARSE_ERROR;
                        break;
                    }
                }
                response.result = RACE_SERVICE_OK;
            }
        }
    } else {
        if (soapResult == SOAP_CANCELLED) {
            response.result = RACE_SERVICE_CANCELLED;
        } else {
            response.result = RACE_SERVICE_HTTP_ERROR;
        }
    }
    if (data->callback != 0) {
        data->callback(soapResult, &response, data->userData);
    }
    gsifree(data);
    if (response.ghostCount > 0 && response.ghosts != 0) {
        for (int i = 0; i < response.ghostCount; i++) {
            gsifree(response.ghosts[i].data);
        }
    }
    gsifree(contestMessage);
    gsifree(specialMessage);
    gsifree(response.ghosts);
}

// Requests the data of a competition
int fn_1_1696F4(int gameId, int regionId, int courseId, RaceServiceCallback callback, void* userData) {
    void* writer;
    if (!checkService()) {
        return RACE_SERVICE_NOT_AVAILABLE;
    }
    CallbackData* data = (CallbackData*)gsimalloc(sizeof(CallbackData));
    if (data == 0) {
        return RACE_SERVICE_OUT_OF_MEMORY;
    }
    data->callback = callback;
    data->userData = userData;

    writer = gsXmlCreateStreamWriter(lbl_1_data_E2C0, 1);
    if (writer != 0) {
        if (!gsXmlWriteOpenTag(writer, "ns1", "GetContestData") ||
            !gsXmlWriteIntElement(writer, "ns1", "gameid", gameId) ||
            !gsXmlWriteIntElement(writer, "ns1", "regionid", regionId) ||
            !gsXmlWriteIntElement(writer, "ns1", "courseid", courseId) ||
            !gsXmlWriteCloseTag(writer, "ns1", "GetContestData") ||
            !gsXmlCloseWriter(writer)) {
            gsXmlFreeWriter(writer);
            return RACE_SERVICE_OUT_OF_MEMORY;
        }
        if (!gsiExecuteSoap_800F4234(lbl_1_bss_4A68, "SOAPAction: \"http://gamespy.net/RaceService/GetContestData\"", writer, fn_1_16936C, data)) {
            gsXmlFreeWriter(writer);
            gsifree(data);
            return RACE_SERVICE_OUT_OF_MEMORY;
        }
    }
    return RACE_SERVICE_OK;
}

// Reply to all three ranking requests
void fn_1_1698B8(int soapResult, void*, void* xml, void* userData) {
    CallbackData* data = (CallbackData*)userData;
    RankingsResponse response;
    int i;
    int failed;

    memset(&response, 0, sizeof(response));
    response.responseCode = RACE_SERVICE_PARSE_ERROR;
    if (soapResult == 0) {
        if (!gsXmlMoveToStart(xml) ||
            !gsXmlMoveToNext(xml, "responseCode") ||
            !gsXmlMoveToParent(xml) ||
            !gsXmlReadChildAsInt(xml, "responseCode", &response.responseCode)) {
            response.result = RACE_SERVICE_PARSE_ERROR;
        } else if (response.responseCode != 0) {
            response.result = RACE_SERVICE_ERROR_RESPONSE;
        } else if (!gsXmlMoveToNext(xml, "dataArray") ||
                   !gsXmlReadChildAsInt(xml, "numrecords", &response.count)) {
            response.result = RACE_SERVICE_PARSE_ERROR;
        } else if (response.count == 0) {
            response.result = RACE_SERVICE_OK;
        } else {
            response.rankings = (Ranking*)gsimalloc(response.count * sizeof(Ranking));
            if (response.rankings == 0) {
                response.result = RACE_SERVICE_OUT_OF_MEMORY;
            } else {
                failed = 0;
                memset(response.rankings, 0, response.count * sizeof(Ranking));
                for (i = 0; i < response.count; i++) {
                    if (!gsXmlMoveToNext(xml, "RankingData") ||
                        !gsXmlReadChildAsInt(xml, "ownerid", &response.rankings[i].ownerId) ||
                        !gsXmlReadChildAsInt(xml, "rank", &response.rankings[i].rank) ||
                        !gsXmlReadChildAsInt(xml, "time", &response.rankings[i].time) ||
                        !gsXmlReadChildAsBase64Binary(xml, "userdata", response.rankings[i].userData, &response.rankings[i].userDataSize)) {
                        gsifree(response.rankings);
                        response.rankings = 0;
                        failed = 1;
                        response.result = RACE_SERVICE_PARSE_ERROR;
                        break;
                    }
                }
                if (!failed) {
                    response.result = RACE_SERVICE_OK;
                }
            }
        }
    } else {
        if (soapResult == SOAP_CANCELLED) {
            response.result = RACE_SERVICE_CANCELLED;
        } else {
            response.result = RACE_SERVICE_HTTP_ERROR;
        }
    }
    if (data->callback != 0) {
        data->callback(soapResult, &response, data->userData);
    }
    gsifree(data);
    if (response.rankings != 0) {
        gsifree(response.rankings);
        response.rankings = 0;
    }
}

// Requests the ten best times
int fn_1_169B40(int gameId, int regionId, int courseId, int, RaceServiceCallback callback, void* userData) {
    void* writer;
    if (!checkService()) {
        return RACE_SERVICE_NOT_AVAILABLE;
    }
    CallbackData* data = (CallbackData*)gsimalloc(sizeof(CallbackData));
    if (data == 0) {
        return RACE_SERVICE_OUT_OF_MEMORY;
    }
    data->callback = callback;
    data->userData = userData;

    writer = gsXmlCreateStreamWriter(lbl_1_data_E2C0, 1);
    if (writer != 0) {
        if (!gsXmlWriteOpenTag(writer, "ns1", "GetTopTenRankings") ||
            !gsXmlWriteIntElement(writer, "ns1", "gameid", gameId) ||
            !gsXmlWriteIntElement(writer, "ns1", "regionid", regionId) ||
            !gsXmlWriteIntElement(writer, "ns1", "courseid", courseId) ||
            !gsXmlWriteCloseTag(writer, "ns1", "GetTopTenRankings") ||
            !gsXmlCloseWriter(writer)) {
            gsXmlFreeWriter(writer);
            return RACE_SERVICE_OUT_OF_MEMORY;
        }
        if (!gsiExecuteSoap_800F4234(lbl_1_bss_4A68, "SOAPAction: \"http://gamespy.net/RaceService/GetTopTenRankings\"", writer, fn_1_1698B8, data)) {
            gsXmlFreeWriter(writer);
            gsifree(data);
            return RACE_SERVICE_OUT_OF_MEMORY;
        }
    }
    return RACE_SERVICE_OK;
}

// Requests the ten times above a player
int fn_1_169D04(int gameId, int regionId, int courseId, int profileId, int, RaceServiceCallback callback, void* userData) {
    void* writer;
    if (!checkService()) {
        return RACE_SERVICE_NOT_AVAILABLE;
    }
    CallbackData* data = (CallbackData*)gsimalloc(sizeof(CallbackData));
    if (data == 0) {
        return RACE_SERVICE_OUT_OF_MEMORY;
    }
    data->callback = callback;
    data->userData = userData;

    writer = gsXmlCreateStreamWriter(lbl_1_data_E2C0, 1);
    if (writer != 0) {
        if (!gsXmlWriteOpenTag(writer, "ns1", "GetTenAboveRankings") ||
            !gsXmlWriteIntElement(writer, "ns1", "gameid", gameId) ||
            !gsXmlWriteIntElement(writer, "ns1", "regionid", regionId) ||
            !gsXmlWriteIntElement(writer, "ns1", "courseid", courseId) ||
            !gsXmlWriteIntElement(writer, "ns1", "profileid", profileId) ||
            !gsXmlWriteCloseTag(writer, "ns1", "GetTenAboveRankings") ||
            !gsXmlCloseWriter(writer)) {
            gsXmlFreeWriter(writer);
            return RACE_SERVICE_OUT_OF_MEMORY;
        }
        if (!gsiExecuteSoap_800F4234(lbl_1_bss_4A68, "SOAPAction: \"http://gamespy.net/RaceService/GetTenAboveRankings\"", writer, fn_1_1698B8, data)) {
            gsXmlFreeWriter(writer);
            gsifree(data);
            return RACE_SERVICE_OUT_OF_MEMORY;
        }
    }
    return RACE_SERVICE_OK;
}

// Requests the times of a player's friends
int fn_1_169EE8(int gameId, int regionId, int courseId, int profileId, int, RaceServiceCallback callback, void* userData) {
    void* writer;
    if (!checkService()) {
        return RACE_SERVICE_NOT_AVAILABLE;
    }
    CallbackData* data = (CallbackData*)gsimalloc(sizeof(CallbackData));
    if (data == 0) {
        return RACE_SERVICE_OUT_OF_MEMORY;
    }
    data->callback = callback;
    data->userData = userData;

    writer = gsXmlCreateStreamWriter(lbl_1_data_E2C0, 1);
    if (writer != 0) {
        if (!gsXmlWriteOpenTag(writer, "ns1", "GetFriendRankings") ||
            !gsXmlWriteIntElement(writer, "ns1", "gameid", gameId) ||
            !gsXmlWriteIntElement(writer, "ns1", "regionid", regionId) ||
            !gsXmlWriteIntElement(writer, "ns1", "courseid", courseId) ||
            !gsXmlWriteIntElement(writer, "ns1", "profileid", profileId) ||
            !gsXmlWriteCloseTag(writer, "ns1", "GetFriendRankings") ||
            !gsXmlCloseWriter(writer)) {
            gsXmlFreeWriter(writer);
            return RACE_SERVICE_OUT_OF_MEMORY;
        }
        if (!gsiExecuteSoap_800F4234(lbl_1_bss_4A68, "SOAPAction: \"http://gamespy.net/RaceService/GetFriendRankings\"", writer, fn_1_1698B8, data)) {
            gsXmlFreeWriter(writer);
            gsifree(data);
            return RACE_SERVICE_OUT_OF_MEMORY;
        }
    }
    return RACE_SERVICE_OK;
}

// Reply to SubmitGhost
void fn_1_16A0CC(int soapResult, void*, void* xml, void* userData) {
    CallbackData* data = (CallbackData*)userData;
    SubmitResponse response;

    memset(&response, 0, sizeof(response));
    response.responseCode = RACE_SERVICE_PARSE_ERROR;
    if (soapResult == 0) {
        if (!gsXmlMoveToStart(xml) ||
            !gsXmlMoveToNext(xml, "SubmitGhostResponse") ||
            !gsXmlReadChildAsInt(xml, "SubmitGhostResult", &response.responseCode)) {
            response.result = RACE_SERVICE_PARSE_ERROR;
        } else if (response.responseCode != 0) {
            response.result = RACE_SERVICE_ERROR_RESPONSE;
        }
    } else {
        if (soapResult == SOAP_CANCELLED) {
            response.result = RACE_SERVICE_CANCELLED;
        } else {
            response.result = RACE_SERVICE_HTTP_ERROR;
        }
    }
    if (data->callback != 0) {
        data->callback(soapResult, &response, data->userData);
    }
    gsifree(data);
}

// Registers an uploaded ghost
int fn_1_16A1D8(int gameId, int regionId, int courseId, int profileId, int score, int fileId, RaceServiceCallback callback, void* userData) {
    void* writer;
    CallbackData* data;
    if (!checkService()) {
        return RACE_SERVICE_NOT_AVAILABLE;
    }
    data = (CallbackData*)gsimalloc(8);
    if (data == 0) {
        return RACE_SERVICE_OUT_OF_MEMORY;
    }
    data->callback = callback;
    data->userData = userData;
    writer = gsXmlCreateStreamWriter(lbl_1_data_E2C0, 1);
    if (writer != 0) {
        if (!gsXmlWriteOpenTag(writer, "ns1", "SubmitGhost") ||
            !gsXmlWriteIntElement(writer, "ns1", "gameid", gameId) ||
            !gsXmlWriteIntElement(writer, "ns1", "regionid", regionId) ||
            !gsXmlWriteIntElement(writer, "ns1", "courseid", courseId) ||
            !gsXmlWriteIntElement(writer, "ns1", "profileid", profileId) ||
            !gsXmlWriteIntElement(writer, "ns1", "score", score) ||
            !gsXmlWriteIntElement(writer, "ns1", "fileid", fileId) ||
            !gsXmlWriteCloseTag(writer, "ns1", "SubmitGhost") ||
            !gsXmlCloseWriter(writer)) {
            gsXmlFreeWriter(writer);
            return RACE_SERVICE_OUT_OF_MEMORY;
        }
        if (!gsiExecuteSoap_800F4234(lbl_1_bss_4A68, "SOAPAction: \"http://gamespy.net/RaceService/SubmitGhost\"", writer, fn_1_16A0CC, data)) {
            gsXmlFreeWriter(writer);
            gsifree(data);
            return RACE_SERVICE_OUT_OF_MEMORY;
        }
    }
    return RACE_SERVICE_OK;
}

// Reply to SubmitScores
void fn_1_16A3FC(int soapResult, void*, void* xml, void* userData) {
    CallbackData* data = (CallbackData*)userData;
    SubmitResponse response;
    memset(&response, 0, sizeof(response));
    response.responseCode = RACE_SERVICE_PARSE_ERROR;
    if (soapResult == 0) {
        if (!gsXmlMoveToStart(xml) ||
            !gsXmlMoveToNext(xml, "SubmitScoresResult") ||
            !gsXmlReadChildAsInt(xml, "responseCode", &response.responseCode)) {
            response.result = RACE_SERVICE_PARSE_ERROR;
        } else if (response.responseCode != 0) {
            response.result = RACE_SERVICE_ERROR_RESPONSE;
        }
    } else {
        if (soapResult == SOAP_CANCELLED) {
            response.result = RACE_SERVICE_CANCELLED;
        } else {
            response.result = RACE_SERVICE_HTTP_ERROR;
        }
    }
    if (data->callback != 0) {
        data->callback(soapResult, &response, data->userData);
    }
    gsifree(data);
}

// Submits several times at once
int fn_1_16A508(int gameId, int regionId, int profileId, void** playerInfos, int* courseIds, int* times, int count, int scoreMode, RaceServiceCallback callback, void* userData) {
    if (!checkService()) {
        return RACE_SERVICE_NOT_AVAILABLE;
    }
    CallbackData* data = (CallbackData*)gsimalloc(8);
    if (data == 0) {
        return RACE_SERVICE_OUT_OF_MEMORY;
    }
    if (courseIds == 0 || times == 0 || count < 1) {
        return RACE_SERVICE_INVALID_PARAMETERS;
    }
    data->callback = callback;
    data->userData = userData;
    void* writer = gsXmlCreateStreamWriter(lbl_1_data_E2C0, 1);
    if (writer != 0) {
        if (!gsXmlWriteOpenTag(writer, "ns1", "SubmitScores") ||
            !gsXmlWriteOpenTag(writer, "ns1", "gameData") ||
            !gsXmlWriteIntElement(writer, "ns1", "regionid", regionId) ||
            !gsXmlWriteIntElement(writer, "ns1", "profileid", profileId) ||
            !gsXmlWriteIntElement(writer, "ns1", "gameid", gameId) ||
            !gsXmlWriteIntElement(writer, "ns1", "scoremode", scoreMode) ||
            !gsXmlWriteOpenTag(writer, "ns1", "ScoreDatas")) {
            gsXmlFreeWriter(writer);
            return RACE_SERVICE_OUT_OF_MEMORY;
        }
        for (int i = 0; i < count; i++) {
            if (!gsXmlWriteOpenTag(writer, "ns1", "ScoreData") ||
                !gsXmlWriteIntElement(writer, "ns1", "time", times[i]) ||
                !gsXmlWriteIntElement(writer, "ns1", "courseid", courseIds[i]) ||
                !gsXmlWriteBase64BinaryElement(writer, "ns1", "playerinfobase64", playerInfos[i], 0x50) ||
                !gsXmlWriteCloseTag(writer, "ns1", "ScoreData")) {
                gsXmlFreeWriter(writer);
                return RACE_SERVICE_OUT_OF_MEMORY;
            }
        }
        if (!gsXmlWriteCloseTag(writer, "ns1", "ScoreDatas") ||
            !gsXmlWriteCloseTag(writer, "ns1", "gameData") ||
            !gsXmlWriteCloseTag(writer, "ns1", "SubmitScores") ||
            !gsXmlCloseWriter(writer)) {
            gsXmlFreeWriter(writer);
            return RACE_SERVICE_OUT_OF_MEMORY;
        }
        if (!gsiExecuteSoap_800F4234(lbl_1_bss_4A68, "SOAPAction: \"http://gamespy.net/RaceService/SubmitScores\"", writer, fn_1_16A3FC, data)) {
            gsXmlFreeWriter(writer);
            gsifree(data);
            return RACE_SERVICE_OUT_OF_MEMORY;
        }
    }
    return RACE_SERVICE_OK;
}

}
