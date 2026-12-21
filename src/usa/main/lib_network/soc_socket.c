/* SOC: making a socket. */
#include "wwdiy/net_stack.h"

int SOCL_CreateSocket();
extern u8 gSoclParamUdp[];
extern u8 gSoclParamTcp[];

/* TCP for the stream type, else UDP (the result is passed on). */
void SOC_Socket(int addressFamily, int type) {
    if (type == SOC_TYPE_STREAM) {
        SOCL_CreateSocket(gSoclParamTcp);
        return;
    }
    SOCL_CreateSocket(gSoclParamUdp);
}
