/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferRowCallbacksAndPositions ov005_021febdc_usa_SetTransferRowCallbacksAndPositions
#define SetSpritePosition_021e3ba4 target_021e3ba4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Widget {
  u8 data[368];
};
extern "C" void SetSpritePosition_021e3ba4(u8 *, int, int);
struct Pair {
  Widget widgets[2];
};

extern "C" void SetTransferRowCallbacksAndPositions(
    u8 *s, MemberCallbackRecord item, MemberCallbackRecord row, u8 wide) {
  int center = wide ? 128 : 96;
  unsigned offset = center - 128;
  for (int i = 0; i < 5; i++) {
    *(MemberCallbackRecord *)(s + i * 368 + 0x9bb0) = row;
    *(short *)(s + i * 368 + 0x9b58) = (center);
    short y = *(short *)(s + i * 368 + 0x9b5a);
    *(short *)(s + i * 368 + 0xa288) = (offset + 77);
    *(short *)(s + i * 368 + 0xa28a) = y;
    for (int j = 0; j < 2; j++) {
      SetSpritePosition_021e3ba4(((Widget *)((Pair *)(s + 0xa9a4))[i].widgets)[j].data, 0,
                      y);
    }
  }
  for (int i = 0; i < 10; i++)
    *(MemberCallbackRecord *)(s + i * 368 + 0xe468) = item;
}
