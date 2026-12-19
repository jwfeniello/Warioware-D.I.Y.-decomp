/* GameSpy sake: writing the requests; SOCL: start-up of the socket layer. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sakeiStartUpdateRecordRequest main_02077398_usa_m2c
#define sakeiUpdateRecordFillSoapRequest main_02077340_usa_m2c
#define sakeiGetSpecificRecordsFillSoapRequest main_02077ee4_usa_m2c
#define sakeiStartSearchForRecordsRequest main_02077d98_usa_m2c
#define SOCLi_DhcpTimeout main_0207841c_usa_m2c
#define SOCL_LinkIsOn main_02078434_usa_m2c
#define sakeiDeleteRecordFillSoapRequest main_020773c4_usa_m2c
#define sakeiStartGetMyRecordsRequest main_02077e70_usa_m2c
#define sakeiStartGetSpecificRecordsRequest main_02077f78_usa_m2c
#define sakeiGetMyRecordsFillSoapRequest main_02077dec_usa_m2c
#define SOCLi_StartupSOCL main_02078214_usa_m2c
#define SOCLi_SetMyIP main_020783b0_usa_m2c
#define sakeiStartDeleteRecordRequest main_0207740c_usa_m2c
#define gSoclConfigPtr target_020c7904
#define sakeiStartRequest target_02076df8
#define gSoclGlobals target_021cd944
#define gsXmlWriteStringElement target_02055f18
#define str_ns1_020c7470 target_020c7470
#define gsXmlWriteIntElement target_020560a0
#define sakeiFillSoapRequestFieldNames target_02077458
#define str_tableid_020c7524 target_020c7524
#define str_recordid_020c752c target_020c752c
#define str_ns1_020c77c0 target_020c77c0
#define str_tableid_020c78b8 target_020c78b8
#define gCpsDnsIp target_021cdba4
#define sakeiFillSoapRequestFieldValues target_02076ed8
#define sakeiFillSoapRequestRecordIds target_020774cc
#define gSakeUpdateRecordInfo target_020c7368
#define gSakeDeleteRecordInfo target_020c73b0
#define gSakeGetSpecificRecordsInfo target_020c7650
#define gSakeGetMyRecordsInfo target_020c7674
#define gSakeSearchForRecordsInfo target_020c76bc
#define gSoclParamUdpSend target_020c793c
#define gCpsNetMask target_021cdb60
#define gCpsGatewayIp target_021cdb70
#define gCpsMyIp target_021cdb94
#define SOCLi_StartupCommandPacketQueue target_0207844c
#define SOCL_CreateSocket target_02078780
#define WCM_GetApMacAddress target_020871c0
/* NAMES END */
#include "wwdiy/net_stack.h"

int gsXmlWriteStringElement();
int gsXmlWriteIntElement();
int sakeiStartRequest();
int sakeiFillSoapRequestFieldValues();
int sakeiFillSoapRequestFieldNames();
int sakeiFillSoapRequestRecordIds();
extern SakeRequestInfo gSakeUpdateRecordInfo;
extern SakeRequestInfo gSakeDeleteRecordInfo;
extern SakeRequestInfo gSakeGetSpecificRecordsInfo;
extern SakeRequestInfo gSakeGetMyRecordsInfo;
extern SakeRequestInfo gSakeSearchForRecordsInfo;
extern const char str_ns1_020c7470[];
extern const char str_tableid_020c7524[];
extern const char str_recordid_020c752c[];
extern const char str_ns1_020c77c0[];
extern const char str_tableid_020c78b8[];
extern u8 gSoclParamUdpSend[];
extern SoclGlobals gSoclGlobals;
extern int gCpsDnsIp[2];
extern int gCpsNetMask;
extern int gCpsGatewayIp;
extern int gCpsMyIp;
extern SoclConfig *gSoclConfigPtr;
int SOCLi_StartupCommandPacketQueue();
int SOCL_CreateSocket();
u8 *WCM_GetApMacAddress();

/* The "start" functions choose the kind of request; the "fill" functions
 * write its input into the XML that is sent. */
void sakeiStartUpdateRecordRequest(SakeRequest *request) {
    sakeiStartRequest(request, &gSakeUpdateRecordInfo);
}

int sakeiUpdateRecordFillSoapRequest(SakeRequest *request) {
    SakeUpdateRecordInput *input;

    input = (SakeUpdateRecordInput *)request->input;
    gsXmlWriteStringElement(request->soapRequest, str_ns1_020c7470, str_tableid_020c7524, input->tableId);
    gsXmlWriteIntElement(request->soapRequest, str_ns1_020c7470, str_recordid_020c752c, input->recordId);
    sakeiFillSoapRequestFieldValues(request, input->fields, input->fieldCount);
    return SAKE_START_SUCCESS;
}

int sakeiGetSpecificRecordsFillSoapRequest(SakeRequest *request) {
    SakeGetSpecificRecordsInput *input;

    input = (SakeGetSpecificRecordsInput *)request->input;
    gsXmlWriteStringElement(request->soapRequest, str_ns1_020c77c0, str_tableid_020c78b8, input->tableId);
    sakeiFillSoapRequestRecordIds(request, input->recordIds, input->recordIdCount);
    sakeiFillSoapRequestFieldNames(request, input->fieldNames, input->fieldCount);
    return SAKE_START_SUCCESS;
}

void sakeiStartSearchForRecordsRequest(SakeRequest *request) {
    sakeiStartRequest(request, &gSakeSearchForRecordsInfo);
}

/* No DHCP server answered: waiters stop waiting, without an address. */
void SOCLi_DhcpTimeout(void) {
    gSoclGlobals.dhcpState = gSoclGlobals.dhcpState | SOCL_DHCP_DONE;
}

/* 1 while connected to an access point. */
int SOCL_LinkIsOn(void) {
    if (WCM_GetApMacAddress() != 0) {
        return 1;
    }
    return 0;
}

int sakeiDeleteRecordFillSoapRequest(SakeRequest *request) {
    SakeDeleteRecordInput *input;

    input = (SakeDeleteRecordInput *)request->input;
    gsXmlWriteStringElement(request->soapRequest, str_ns1_020c7470, str_tableid_020c7524, input->tableId);
    gsXmlWriteIntElement(request->soapRequest, str_ns1_020c7470, str_recordid_020c752c, input->recordId);
    return SAKE_START_SUCCESS;
}

void sakeiStartGetMyRecordsRequest(SakeRequest *request) {
    sakeiStartRequest(request, &gSakeGetMyRecordsInfo);
}

void sakeiStartGetSpecificRecordsRequest(SakeRequest *request) {
    sakeiStartRequest(request, &gSakeGetSpecificRecordsInfo);
}

int sakeiGetMyRecordsFillSoapRequest(SakeRequest *request) {
    SakeGetMyRecordsInput *input;

    input = (SakeGetMyRecordsInput *)request->input;
    gsXmlWriteStringElement(request->soapRequest, str_ns1_020c77c0, str_tableid_020c78b8, input->tableId);
    sakeiFillSoapRequestFieldNames(request, input->fieldNames, input->fieldCount);
    return SAKE_START_SUCCESS;
}

/* Allocates the command packets and opens the socket that all UDP sending
 * goes through. Returns a negative error code or 0. */
int SOCLi_StartupSOCL(void) {
    int result;

    result = SOCLi_StartupCommandPacketQueue(gSoclConfigPtr->commandPacketCount);
    if (result >= 0) {
        gSoclGlobals.udpSendSocket = SOCL_CreateSocket(gSoclParamUdpSend);
    }
    return result;
}

/* Without DHCP: gives CPS the addresses of the configuration. */
void SOCLi_SetMyIP(void) {
    gCpsMyIp = gSoclConfigPtr->hostIp;
    gCpsNetMask = gSoclConfigPtr->netMask;
    gCpsGatewayIp = gSoclConfigPtr->gatewayIp;
    gCpsDnsIp[0] = gSoclConfigPtr->dnsIp[0];
    gCpsDnsIp[1] = gSoclConfigPtr->dnsIp[1];
    gSoclGlobals.dhcpState = gSoclGlobals.dhcpState | SOCL_DHCP_DONE;
}

void sakeiStartDeleteRecordRequest(SakeRequest *request) {
    sakeiStartRequest(request, &gSakeDeleteRecordInfo);
}
