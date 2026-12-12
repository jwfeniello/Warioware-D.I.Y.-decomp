/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplyLayerScrollAndInvokeCallback main_02040c88_usa_callback_event
#define ApplyLayerScrollAndClip target_02040d04
/* NAMES END */
typedef unsigned char u8;
struct Receiver {};
typedef void (Receiver::*Callback)(void *);
extern "C" Callback target_020bfc00;
extern "C" void ApplyLayerScrollAndClip(void *, void *);

extern "C" void ApplyLayerScrollAndInvokeCallback(u8 *self, u8 *other)
{
    ApplyLayerScrollAndClip(self, other);
    if (other) {
        *(Callback *)(other + 0x5c) = target_020bfc00;
        *(Callback *)(other + 0xb4) = target_020bfc00;
    }
    Receiver *obj;
    if (*(Callback *)(self + 0x2b4) && (obj = *(Receiver **)(self + 0x2b0)) != 0) {
        (obj->*(*(Callback *)(self + 0x2b4)))(self);
    }
}
