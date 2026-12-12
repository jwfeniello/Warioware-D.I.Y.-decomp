/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSlotCountDigits ov012_021e95a0_usa_UpdateSlotCountDigits
#define SetEntryAnimation target_02011960
#define SetWidgetPosition target_0200e560
#define _s32_div_f target_020b3f68
#define SetControlVisibility target_0200ea20
#define gSaveManagerHigh target_021cad24
#define CountArtBlocks target_02031200
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManagerHigh[];
int CountArtBlocks(u8 *, int, int);
long long _s32_div_f(int, int);
void SetEntryAnimation(u8 *, int, int), SetControlVisibility(u8 *, int),
    SetWidgetPosition(u8 *, short, short);
}

extern "C" void UpdateSlotCountDigits(u8 *scene, int slot) {
  u8 active = (scene + slot)[0x1e828];
  short shift = active == 0 ? 0 : 4;
  SetWidgetPosition(scene + 0x64a4 + (slot + 4) * 368, shift, shift);
  SetWidgetPosition(scene + 0x64a4 + (slot + 8) * 368, shift, shift);
  SetWidgetPosition(scene + 0x64a4 + (slot + 16) * 368, shift, shift);
  SetWidgetPosition(scene + 0x64a4 + (slot + 20) * 368, shift, shift);
  SetWidgetPosition(scene + 0x64a4 + (slot + 24) * 368, shift, shift);
  SetEntryAnimation(scene + 0x64a4 + (slot + 0) * 368, 0, active);
  SetEntryAnimation(scene + 0x64a4 + (slot + 12) * 368, 0, active);
  SetEntryAnimation(scene + 0x64a4 + (slot + 12) * 368, 0, active);
  int count =
      CountArtBlocks(*(u8 **)(gSaveManagerHigh + 0xb2c), scene[0x5ec8], slot);
  if (count >= 10) {
    int offset = active ? 0 : 10;
    int digit = (int)_s32_div_f(count, 10);
    SetEntryAnimation(scene + 0x64a4 + (slot + 20) * 368, 0, digit + offset);
    SetControlVisibility(scene + 0x64a4 + (slot + 20) * 368, 1);
  } else
    SetControlVisibility(scene + 0x64a4 + (slot + 20) * 368, 0);
  int offset = active ? 0 : 10;
  int digit = (int)(_s32_div_f(count, 10) >> 32);
  SetEntryAnimation(scene + 0x64a4 + (slot + 24) * 368, 0, digit + offset);
}
