/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateChannelRetryTimer main_02018864_usa_m2cvirtual
#define RewindMpSendHandle target_02018934
/* NAMES END */
#include "wwdiy/multiplayer.h"

extern "C" void RewindMpSendHandle(...);

/* The senders' per-frame update (vtable slot 3): once a sender has sent
 * every packet of its data or window without finishing, it counts frames;
 * after MP_SEND_RETRY_FRAMES it steps packetIndex back by one so the last
 * packet goes out again. Otherwise the timer restarts. */
extern "C" void UpdateChannelRetryTimer(MpSendHandle *sender) {
    unsigned frames;

    if ((sender->base.finished == 0) &&
        ((MP_VIRTUALS(sender)->hasDataToSend() == 0) ||
         (sender->base.packetIndex >= sender->base.windowSize)) &&
        (sender->base.packetIndex >= 1U)) {
        frames = sender->retryTimer + 1;
        sender->retryTimer = frames;
        if (frames < MP_SEND_RETRY_FRAMES) {
            return;
        }
        RewindMpSendHandle(sender, sender->base.packetIndex - 1);
        return;
    }
    sender->retryTimer = 0U;
}
