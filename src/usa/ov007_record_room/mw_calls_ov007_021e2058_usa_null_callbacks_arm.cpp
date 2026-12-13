/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearThreeCallbackSlots ov007_021e2058_usa_null_callbacks
/* NAMES END */
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();

/* The callback fields of a widget (RecordSprite in wwdiy/record_player.h)
 * as C++ pointers to members, so that 0 stores the empty callback. */
struct CallbackSlots {
    unsigned char reserved[0x5c];
    Callback step;                 /* 0x5C */
    unsigned char reserved64[0x10];
    Callback release;              /* 0x74 */
    Callback leave;                /* 0x7C */
};

/* Release (and slide-off) handler of the scroll bar's track: stops the
 * repeated page scrolling by clearing the widget's callbacks. */
extern "C" void ClearThreeCallbackSlots(void *, CallbackSlots *slots) {
    slots->release = 0;
    slots->leave = 0;
    slots->step = 0;
}
