/* SOCL: closed sockets. */
#include "wwdiy/net_stack.h"

extern SoclSocket *gSoclSocketTrash;
SoclSocket **SOCLi_SocketGetNextPtr();

/* 1 if the socket is closed but not freed yet. */
int SOCL_SocketIsInTrash(int socket) {
    if (SOCLi_SocketGetNextPtr(&gSoclSocketTrash, socket) != NULL) {
        return 1;
    }
    return 0;
}
