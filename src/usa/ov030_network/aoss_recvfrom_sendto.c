#include "wwdiy/dwc_core.h"

void SOC_RecvFrom();
void SOC_SendTo();

/* Socket calls with the address length in its first byte. */

void AOSS_Recvfrom(s32 socket, void *buffer, s32 size, s32 flags, s8 *from, s32 *fromLength) {
    *from = (s8) *fromLength;
    SOC_RecvFrom(socket, buffer, size, flags, from);
}

void AOSS_Sendto(s32 socket, const void *buffer, s32 size, s32 flags, s8 *to, s32 toLength) {
    *to = (s8) toLength;
    SOC_SendTo(socket, buffer, size, flags, to);
}
