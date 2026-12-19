/* SOCL: closed sockets. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SOCL_SocketIsInTrash main_0207a5d0_usa_m2c_abi_sweep_sp2p4_natural
#define gSoclSocketTrash target_021cd9b4
#define SOCLi_SocketGetNextPtr target_0207a558
/* NAMES END */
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
