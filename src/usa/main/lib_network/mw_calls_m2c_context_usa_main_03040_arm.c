/* SOC: making a socket. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SOC_Socket main_0207a5f4_usa_context
#define SOCL_CreateSocket target_02078780
#define gSoclParamUdp target_020c790c
#define gSoclParamTcp target_020c7924
/* NAMES END */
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
