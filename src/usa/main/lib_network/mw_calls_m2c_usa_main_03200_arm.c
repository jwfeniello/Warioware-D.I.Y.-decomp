/* SSL: priority of the slow arithmetic, and parts of the handshake. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define enter_computebound main_0207fe70_usa_m2c
#define version_ok main_02080c20_usa_m2c
#define CPS_SetSslHandshakePriority main_0207fe60_usa_m2c
#define add1_be8 main_02081550_usa_m2c
#define CPS_GetSslHandshakePriority main_0207fe50_usa_m2c
#define rcv_client_key_exchange main_0208129c_usa_m2c
#define gSslPriorities target_020c798c
#define cache_session target_0207fcc4
#define decrypt_premaster_secret target_02080d94
#define create_master_secret target_02081070
#define create_key_block target_020810d0
#define OS_SetThreadPriority target_02093600
#define OSi_ThreadInfo target_021d4680
#define OS_GetThreadPriority target_020936a8
/* NAMES END */
#include "wwdiy/net_stack.h"

int cache_session();
int decrypt_premaster_secret();
int create_master_secret();
int create_key_block();
int OS_SetThreadPriority();
extern SslPriorities gSslPriorities;
extern NetThreadInfo OSi_ThreadInfo;
u32 OS_GetThreadPriority();

#define SSL_MAJOR_VERSION 3

/* Gives the running thread the priority for long calculations and returns
 * its old one; -1 if no such priority is set. */
u32 enter_computebound(void) {
    NetThread *thread;
    u32 oldPriority;

    if (gSslPriorities.handshake >= OS_PRIORITY_COUNT) {
        return -1U;
    }
    thread = OSi_ThreadInfo.current;
    oldPriority = OS_GetThreadPriority(thread);
    OS_SetThreadPriority(thread, gSslPriorities.handshake);
    return oldPriority;
}

int version_ok(u8 majorVersion) {
    if (majorVersion == SSL_MAJOR_VERSION) {
        return 1;
    }
    return 0;
}

void CPS_SetSslHandshakePriority(int priority) {
    gSslPriorities.handshake = priority;
}

/* Adds 1 to the 8-byte big-endian number that ends before `end`. */
void add1_be8(u8 *end) {
    int count;
    u8 value;

    count = 8;
    do {
        end -= 1;
        value = *end + 1;
        *end = value;
        if (value != 0) {
            return;
        }
        count -= 1;
    } while (count != 0);
}

int CPS_GetSslHandshakePriority(void) {
    return gSslPriorities.handshake;
}

/* Server side: the client's secret came. Makes the keys and keeps the
 * session for later connections. */
void rcv_client_key_exchange(SslConnection *connection, u8 *message) {
    decrypt_premaster_secret(connection, message, connection->privateKey);
    create_master_secret(connection);
    cache_session(connection, 0, 0);
    create_key_block(connection);
    connection->state = SSL_STATE_CLIENT_KEY_EXCHANGE;
}
