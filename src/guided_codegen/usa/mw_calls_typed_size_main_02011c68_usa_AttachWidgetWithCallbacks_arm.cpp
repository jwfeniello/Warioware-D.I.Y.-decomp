/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AttachWidgetWithCallbacks main_02011c68_usa_AttachWidgetWithCallbacks
#define AttachChildToVector_02010eb0 target_02010eb0
/* NAMES END */
typedef unsigned char u8;
class Receiver;
typedef void (Receiver::*Callback)(void *);
extern "C" {
extern Callback target_020c050c[];
void AttachChildToVector_02010eb0(u8 *, u8 *);
}

extern "C" void AttachWidgetWithCallbacks(u8 *parent,
                                                            u8 *child, u8 first,
                                                            u8 second,
                                                            u8 third) {
  *(u8 **)(child + 0x58) = parent;
  if (first)
    *(Callback *)(child + 0x6c) = target_020c050c[1];
  if (second)
    *(Callback *)(child + 0x84) = target_020c050c[2];
  if (third)
    *(Callback *)(child + 0x64) = target_020c050c[5];
  AttachChildToVector_02010eb0(parent, child);
}
