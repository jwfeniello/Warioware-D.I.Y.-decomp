/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectFirstAvailableCreationSlot_021e4774 ov012_021e4774_usa_SelectFirstAvailableCreationSlot
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define MoveControlToControl target_0200ef78
#define ShowCreationObjectPreviewPrompt target_021e45a8
#define SeekControlAnimationToEnd target_0200e360
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  u8 low : 3, focus : 1, middle : 3, disabled : 1;
};
struct Widget {
  u8 bytes[368];
};
extern "C" {
extern int target_021a2c98;
void SetControlVisibility(u8 *, int), MoveControlToControl(u8 *, u8 *),
    SetAnimationActive(u8 *, int), ShowCreationObjectPreviewPrompt(u8 *), SeekControlAnimationToEnd(u8 *);
}

extern "C" void SelectFirstAvailableCreationSlot_021e4774(u8 *s) {
  SetControlVisibility(s + 0x5e0c, 0);
  for (int i = 0; i < 15; ++i) {
    u8 *slot = ((Widget *)(s + 0x487c))[i].bytes;
    if (!((Flags *)(slot + 32))->disabled) {
      SetControlVisibility(s + 0x5e0c, 1);
      s[0x5ec8] = i;
      MoveControlToControl(s + 0x5e0c, slot);
      target_021a2c98 = i;
      SetAnimationActive(s + 0xcca4, 0);
      break;
    }
  }
  SetControlVisibility(s + 0x60ec, ((Flags *)(s + 0x5e2c))->focus != 0);
  SetAnimationActive(s + 0xd05c, 0);
  ShowCreationObjectPreviewPrompt(s);
  SeekControlAnimationToEnd(s + 0xc84);
}
