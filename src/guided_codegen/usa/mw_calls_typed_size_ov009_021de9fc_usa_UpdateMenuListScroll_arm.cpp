/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMenuListScroll ov009_021de9fc_usa_UpdateMenuListScroll
#define gScreens target_020c94f4
#define StartInterpolationReversed target_0200c558
#define UpdateMenuListScrollAnimation target_021e02ec
#define PositionMenuScrollBar target_021e01c4
#define RefreshMenuListEntrySprites target_021e0bc0
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_021e1b80[];
void PlaySoundEffect(u8 *, int);
}
extern "C" {
extern u8 gScreens[];
int StartInterpolationReversed(int, int, int, int, int);
void UpdateMenuListScrollAnimation(u8 *), PositionMenuScrollBar(u8 *), RefreshMenuListEntrySprites(u8 *);
}
struct MenuView {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void update(int);
};

extern "C" void UpdateMenuListScroll(u8 *s) {
  if ((*(int *)(s + 0x11270))) {
    --(*(int *)(s + 0x11270));
    (*(int *)(s + 0x11264)) =
        StartInterpolationReversed(8 - (*(int *)(s + 0x11270)), 0, 8,
                        (*(int *)(s + 0x1126c)), (*(int *)(s + 0x11268)));
  }
  if ((*(int *)(s + 0x11244)) >= 3) {
    *(int *)(gScreens + 0x1e0) = -(*(int *)(s + 0x112a4));
    *(short *)(s + 0xe61e) = (*(int *)(s + 0x112a4));
    *(int *)(gScreens + 0xc0) = (*(int *)(s + 0x11264)) % 152;
    *(short *)(s + 0x3e46) = (-(*(int *)(s + 0x11264))) % 171;
    *(short *)(s + 0xcede) = -(*(int *)(s + 0x11264));
  }
  UpdateMenuListScrollAnimation(s);
  PositionMenuScrollBar(s);
  RefreshMenuListEntrySprites(s);
  int offset = (*(int **)s)[-3];
  ((MenuView *)(s + 56))->update(*(int *)(s + offset + 28));
}
