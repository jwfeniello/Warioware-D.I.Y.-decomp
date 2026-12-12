/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshScenePaletteWidgets ov016_021e3684_usa_RefreshScenePaletteWidgets
#define SetControlVisibility target_0200ea20
#define MoveSpriteToObjectPos target_0200f144
#define SeekControlAnimationToEnd target_0200e360
#define SetEntryAnimation target_02011960
#define ActivateButtonAndPlaySound target_02037bd4
#define GetPaletteWidgetState_021e38b8 target_021e38b8
#define GetPaletteWidgetState target_021e3890
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  unsigned char low : 3, shown : 1, high : 4;
};
struct Attr {
  unsigned short low : 12, palette : 4;
};
extern "C" {
void SetControlVisibility(u8 *, int), MoveSpriteToObjectPos(u8 *, u8 *, int, int),
    SeekControlAnimationToEnd(u8 *), SetEntryAnimation(u8 *, int, int),
    ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int);
unsigned short GetPaletteWidgetState_021e38b8(u8 *);
int GetPaletteWidgetState(u8 *);
extern int target_021a2c90;
}

extern "C" void RefreshScenePaletteWidgets(u8 *s,
                                                              int selection) {
  *(int *)(s + 0xc6d0) = selection;
  if (selection >= 0 && selection < 8) {
    bool shown = ((Flags *)(s + 0x32a0))->shown != 0;
    SetControlVisibility(s + 0x3280, 1);
    MoveSpriteToObjectPos(s + 0x3280, s + 0x2700 + *(int *)(s + 0xc6d0) * 0x170, 8,
                    4);
    if (!shown)
      SeekControlAnimationToEnd(s + 0x3280);
    unsigned short palette = GetPaletteWidgetState_021e38b8(s);
    int same = *(int *)(s + 0xc6c8) == *(int *)(s + 0xc6d0);
    for (int i = 0; i < 8; i++) {
      u8 *widget = s + 0x4400 + i * 0x170;
      SetEntryAnimation(widget, target_021a2c90, same);
      ((Attr *)(widget + 0x164))->palette = palette;
    }
    int label = GetPaletteWidgetState(s);
    ActivateButtonAndPlaySound(s, s + 0x61d8, target_021a2c90, label, 0);
    ((Attr *)(s + 0x633c))->palette = palette;
  } else
    SetControlVisibility(s + 0x3280, 0);
}
