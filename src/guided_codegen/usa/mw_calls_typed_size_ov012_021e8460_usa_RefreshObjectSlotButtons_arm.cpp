/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshObjectSlotButtons ov012_021e8460_usa_RefreshObjectSlotButtons
#define SetEntryAnimation target_02011960
#define gSaveManagerHigh target_021cad24
#define HasBackgroundPixels target_02030914
#define IsObjectSlotUsed target_02030964
#define IsObjectSlotEnabled target_021e9e64
#define IsObjectRuleSlotUsed target_02030a34
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManagerHigh[];
extern u8 *target_021cb850;
int HasBackgroundPixels(u8 *), IsObjectSlotUsed(u8 *, int),
    IsObjectSlotEnabled(u8 *, int), IsObjectRuleSlotUsed(u8 *, int, int);
void SetEntryAnimation(u8 *, int, int), SetControlVisibility(u8 *, int);
}

extern "C" void RefreshObjectSlotButtons(u8 *scene) {
  int i;
  u8 **owner = (u8 **)(gSaveManagerHigh + 0xb2c);
  SetEntryAnimation(scene + 0x9a54, !HasBackgroundPixels(*owner), 0);
  for (i = 0; i < 15; i++) {
    if (IsObjectSlotUsed(*owner, i)) {
      u8 *widget = scene + 0x9a54 + (i + 1) * 368;
      SetEntryAnimation(widget, 0, 0);
      widget[32] &= ~128;
    } else if (!IsObjectSlotEnabled(scene, i)) {
      u8 *widget = scene + 0x9a54 + (i + 1) * 368;
      SetEntryAnimation(widget, 1, 0);
      widget[32] &= ~128;
    } else {
      u8 *widget = scene + 0x9a54 + (i + 1) * 368;
      SetEntryAnimation(widget, 2, 0);
      widget[32] |= 128;
    }
    SetControlVisibility(scene + 0x9a54 + (i + 18) * 368,
                    IsObjectRuleSlotUsed(*owner, i, 0));
  }
}
