/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsSendSlotComplete main_020188dc_usa_m2cvirtual
#define RewindMpSendHandle target_02018934
/* NAMES END */
#include "wwdiy/multiplayer.h"

extern "C" void RewindMpSendHandle(void *sender, unsigned packetIndex);

/* Handles a peer's answer about packet `packet` of a sender: with `resend`
 * set, steps the sender back to that packet and returns 0. Otherwise
 * returns 1 when the sender has finished, or when it has no data left and
 * `packet` is the last one sent (probably an acknowledgement). */
extern "C" int IsSendSlotComplete(MpSendHandle *sender, int packet, unsigned char resend) {
    if (sender->base.finished != 0) {
        return 1;
    }
    if (resend != 0) {
        RewindMpSendHandle(sender, (unsigned) packet);
        return 0;
    }
    if ((MP_VIRTUALS(sender)->hasDataToSend() == 0) &&
        (packet == ((int) sender->base.packetIndex - 1))) {
        return 1;
    }
    return 0;
}
