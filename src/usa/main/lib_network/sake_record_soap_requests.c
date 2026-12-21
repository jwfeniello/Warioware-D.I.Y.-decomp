/* GameSpy sake: writing the requests; SOCL: start-up of the socket layer. */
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
