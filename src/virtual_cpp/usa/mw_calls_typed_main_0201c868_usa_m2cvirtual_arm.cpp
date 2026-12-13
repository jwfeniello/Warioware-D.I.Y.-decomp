/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AckMpSendWindow main_0201c868_usa_m2cvirtual
#define ComputeChannelMask target_0201c684
/* NAMES END */
#include "wwdiy/multiplayer.h"

extern "C" unsigned ComputeChannelMask(MpSRMgr *, unsigned destMask, unsigned doneMask);

/* The AIDs in `aidMask` confirmed `window` of `sender`. Confirmations for
 * another window are ignored. If the sender has more to send it moves on
 * to the next window; otherwise the AIDs are added to windowAckMask, and
 * the transfer is finished once every AID still served has confirmed. */
extern "C" void AckMpSendWindow(MpSRMgr *manager, MpSendHandle *sender,
                                        unsigned aidMask, unsigned window) {
    if (window != sender->base.window) {
        return;
    }
    if (MP_VIRTUALS(sender)->hasDataToSend() == 0) {
        sender->windowAckMask = sender->windowAckMask | aidMask;
        if (!(~sender->windowAckMask & ComputeChannelMask(manager, sender->destMask, sender->base.doneMask))) {
            sender->base.finished = 1;
        }
        return;
    }
    sender->base.window += 1;
    sender->base.packetIndex = 0;
}
