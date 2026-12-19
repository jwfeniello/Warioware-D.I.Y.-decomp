/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AOSS_Setsockopt ov030_02224f38_usa
#define AOSS_FD_ZERO ov030_0222505c_usa
#define AOSS_FD_SET ov030_02225068_usa
#define MY_MD5Init ov030_0222880c_usa
/* NAMES END */
#include "wwdiy/dwc_core.h"

typedef struct PollFd {        /* SOCPollFD */
    volatile u32 socket;
    volatile u16 events;
    volatile u16 result;
} PollFd;

typedef struct Md5Context {
    volatile u32 state[4];
    volatile u32 count[2];     /* 0x10 in bits */
} Md5Context;

/* Not needed on the DS. */
void AOSS_Setsockopt(void)
{
}

void AOSS_FD_ZERO(PollFd *fd)
{
    fd->socket = 0u;
    fd->events = 0u;
    fd->result = 0u;
}

/* Waits for data to read (event 1). */
u32 AOSS_FD_SET(u32 socket, PollFd *fd)
{
    fd->socket = socket;
    fd->events = 1u;
    return 1u;
}

void MY_MD5Init(Md5Context *context)
{
    context->count[1] = 0u;
    context->count[0] = 0u;
    context->state[0] = 0x67452301u;
    context->state[1] = 0xefcdab89u;
    context->state[2] = 0x98badcfeu;
    context->state[3] = 0x10325476u;
}
