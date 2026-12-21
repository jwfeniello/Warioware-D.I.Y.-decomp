/* SSL: switching it on. */
#include "wwdiy/net_stack.h"

int KeepVersionText();
extern NetThreadInfo OSi_ThreadInfo;

/* Address of the library's version text, which must stay in the ROM. */
#define SSL_VERSION_TEXT 0x02000C00

/* Turns SSL on or off for the socket of the running thread. */
void CPS_SetSsl(s8 useSsl) {
    CpsSocket *socket;

    KeepVersionText(SSL_VERSION_TEXT);
    socket = OSi_ThreadInfo.current->socket;
    if (socket != NULL) {
        socket->useSsl = useSsl;
    }
}
