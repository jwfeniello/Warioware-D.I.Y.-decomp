#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_0219f010[];

extern u8 target_021e5540[];
void target_02005bb0(u8 *, int);
void target_02012198(u8 *, int, int, int, int);
}

extern "C" {
extern u8 target_021ecd00[], target_020ca010[], target_021cad24[];
void target_021e2acc(u8 *, int), target_02005f8c(void *, int);
}
struct Stats {
  unsigned a[3];
  unsigned short b, uses;
};
struct Save {
  u8 pad[0xea6c];
  Stats stats;
};

extern "C" void ov012_021e1bdc_usa_ResetSceneControlsAndCountUses(u8 *editor,
                                                                  u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  target_02012198(editor + 0x1e414, 2, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(target_021ecd00 + 0x2c0);
    callback.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(editor + 0x1e4c8) = callback;
  }
  target_021e2acc(editor, 0);
  target_02005f8c(target_020ca010, 16);
  Stats *p = (Stats *)(*(u8 **)(target_021cad24 + 0xb2c) + 0xea6c);
  if (p->uses < 800)
    p->uses++;
}
