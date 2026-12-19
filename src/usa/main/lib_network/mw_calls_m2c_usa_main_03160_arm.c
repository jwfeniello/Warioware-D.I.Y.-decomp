/* CPS: the socket of a thread, closing TCP, and the DHCP client. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CPS_SocUnRegister main_0207df4c_usa_m2c
#define CPS_SocRegister main_0207df38_usa_m2c
#define dhcp_discover_server main_0207f48c_usa_m2c
#define CPS_SocDup main_0207e044_usa_m2c
#define tcp_write_do2 main_0207e540_usa_m2c
#define strtol10 main_0207f924_usa_m2c
#define dhcp_request_server main_0207f4e4_usa_m2c
#define CPSi_TcpShutdownRaw main_0207e16c_usa_m2c
#define gCpsWork target_021cdb44
#define CPS_SocBind target_0207df90
#define OSi_ThreadInfo target_021d4680
#define CPS_SocDatagramMode target_0207df64
#define CPS_SocUse target_0207dff0
#define CPS_SocRelease target_0207e024
#define tcp_write_do target_0207e47c
#define dhcp_analyze_response target_0207f13c
#define tcp_send_ack target_0207cd58
#define tcp_send_finack target_0207cd6c
#define OS_YieldThread target_02093548
#define dhcp_send_discover target_0207ef70
#define dhcp_send_request target_0207f034
/* NAMES END */
#include "wwdiy/net_stack.h"

int tcp_send_ack();
int tcp_send_finack();
int CPS_SocDatagramMode();
int CPS_SocBind();
int CPS_SocUse();
int CPS_SocRelease();
int tcp_write_do();
int OS_YieldThread();
extern NetThreadInfo OSi_ThreadInfo;
extern int dhcp_send_discover();
extern int dhcp_send_request();
extern int dhcp_analyze_response();
extern CpsWork gCpsWork;

/* What the analysis of a DHCP answer returns. */
#define DHCP_ANSWER_NONE 0
#define DHCP_ANSWER_OFFER 1
#define DHCP_ANSWER_ACK 2

/* Why an address is requested: the first time, or to keep it from the same
 * server (renew) or from any server (rebind). */
#define DHCP_REQUEST_RENEW 1
#define DHCP_REQUEST_REBIND 2
#define DHCP_MIN_RETRY_TIME 60

/* Takes the socket away from the running thread, or gives it one. */
void CPS_SocUnRegister(void) {
    OSi_ThreadInfo.current->socket = 0;
}

void CPS_SocRegister(CpsSocket *socket) {
    OSi_ThreadInfo.current->socket = socket;
}

/* Looks for a DHCP server: asks everyone up to 4 times. 1 if one offered an
 * address. */
int dhcp_discover_server(void) {
    int answer;
    int try;

    CPS_SocUse();
    CPS_SocDatagramMode();
    CPS_SocBind(DHCP_CLIENT_PORT, DHCP_SERVER_PORT, BROADCAST_IP);
    try = 0;
    do {
        answer = dhcp_analyze_response(dhcp_send_discover(), try);
        if (answer == DHCP_ANSWER_OFFER) {
            break;
        }
        try += 1;
    } while (try < DHCP_TRY_COUNT);
    CPS_SocRelease();
    if (answer == DHCP_ANSWER_OFFER) {
        return 1;
    }
    return 0;
}

/* Lets another thread work on the socket of the running one. */
void CPS_SocDup(NetThread *thread) {
    thread->socket = OSi_ThreadInfo.current->socket;
}

/* Sends two pieces of data, the second only if the first went out. */
void tcp_write_do2(u8 *data1, u32 length1, u8 *data2, u32 length2, CpsSocket *socket, int needProbe) {
    if ((tcp_write_do(data1, length1, socket, needProbe) != 0) && (length2 != 0)) {
        tcp_write_do(data2, length2, socket, 0);
    }
}

/* Reads a decimal number; `end` gets the first character after it. */
int strtol10(char *text, char **end) {
    int value;
    u8 digit;

    *end = text;
    value = 0;
    for (;;) {
        digit = *(u8 *)text - '0';
        if (digit > 9U) {
            break;
        }
        value = (10 * value) + digit;
        text += 1;
        *end = text;
    }
    return value;
}

/* Asks the server for the offered address, or to keep the present one, up to
 * 4 times. `seconds` gets the time until the next request: half the lease if
 * the server agreed (returns 1), else half of the time before, down to a
 * last try after a second when less than a minute is left. */
int dhcp_request_server(u32 *seconds, int kind) {
    int answer;
    int try;
    u32 retryTime;

    CPS_SocUse();
    CPS_SocDatagramMode();
    if (kind == DHCP_REQUEST_RENEW) {
        CPS_SocBind(DHCP_CLIENT_PORT, DHCP_SERVER_PORT, gCpsWork.dhcpServerIp);
    } else {
        CPS_SocBind(DHCP_CLIENT_PORT, DHCP_SERVER_PORT, BROADCAST_IP);
    }
    try = 0;
    do {
        answer = dhcp_analyze_response(dhcp_send_request(kind), try);
        if (answer != DHCP_ANSWER_NONE) {
            break;
        }
        try += 1;
    } while (try < DHCP_TRY_COUNT);
    CPS_SocRelease();
    if (answer == DHCP_ANSWER_ACK) {
        *seconds = gCpsWork.leaseTime >> 1;
        gCpsWork.leaseRetryTime = (gCpsWork.leaseTime * 3) >> 3;
        return 1;
    }
    retryTime = gCpsWork.leaseRetryTime >> 1;
    gCpsWork.leaseRetryTime = retryTime;
    *seconds = retryTime;
    switch (kind) {
    case DHCP_REQUEST_RENEW:
        if (retryTime < DHCP_MIN_RETRY_TIME) {
            *seconds = 1;
            gCpsWork.leaseRetryTime = gCpsWork.leaseTime >> 3;
        }
        break;
    case DHCP_REQUEST_REBIND:
        if (retryTime < DHCP_MIN_RETRY_TIME) {
            *seconds = 1;
        }
        break;
    }
    return 0;
}

/* Ends the sending side of a connection; one that already ends only gets an
 * answer to what the other side sent. (The last argument is sent as the
 * urgent pointer; here it only tells where the packet was made.) */
void CPSi_TcpShutdownRaw(CpsSocket *socket) {
    u8 state;

    OS_YieldThread();
    state = socket->state;
    if (state == CPS_STATE_SYN_RECEIVED || state == CPS_STATE_ESTABLISHED) {
        tcp_send_finack(socket, 25);
        socket->state = CPS_STATE_FIN_WAIT1;
        return;
    }
    if (state == CPS_STATE_CLOSED) {
        return;
    }
    tcp_send_ack(socket, 26);
}
