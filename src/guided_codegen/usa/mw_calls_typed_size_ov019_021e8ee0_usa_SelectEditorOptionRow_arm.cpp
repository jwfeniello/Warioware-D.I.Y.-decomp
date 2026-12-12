/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEditorOptionRow ov019_021e8ee0_usa_SelectEditorOptionRow
#define IsEditorModeAvailable target_02206698
#define SetEditorControlByIndex target_02206510
#define MoveSpriteToObjectPos target_0200f144
#define ShowEditorActionChoiceHelp target_021ffb18
#define ResetEditorControls target_022061a0
#define LoadEditorObjectPreview target_021f944c
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  unsigned char low : 3, shown : 1, high : 4;
};
struct Point {
  int x, y;
};
extern "C" {
extern u8 target_0220b5e0[];
int IsEditorModeAvailable(u8 *, u8 *), SetEditorControlByIndex(u8 *, int, int, int);
void MoveSpriteToObjectPos(u8 *, u8 *, int, int), ShowEditorActionChoiceHelp(u8 *, int),
    ResetEditorControls(u8 *), LoadEditorObjectPreview(u8 *), SetControlVisibility(u8 *, int),
    PlaySoundEffect(u8 *, int), ResetEditorIdleTimer(u8 *);
}

extern "C" void SelectEditorOptionRow(u8 *s, u8 *w) {
  if (*(int *)(s + 0x2b730) == 67) {
    if (IsEditorModeAvailable(s, w))
      return;
  } else if (SetEditorControlByIndex(s, *(int *)(s + 0x2b768), *(int *)(s + 0x2b76c),
                             *(int *)(s + 0x2b808)))
    return;
  if (*(int *)(s + 0x2b810) == w[0xbc])
    return;
  *(int *)(s + 0x2b810) = w[0xbc];
  MoveSpriteToObjectPos(s + 0x17f00, w, 8, 4);
  int last = 0;
  for (int i = 0; i < 4; i++)
    if (((Flags *)(s + i * 0x170 + 0x17960))->shown)
      last = i + 1;
  ShowEditorActionChoiceHelp(s, last);
  switch (*(int *)(s + 0x2b730)) {
  case 37:
    ResetEditorControls(s);
    break;
  case 24:
  case 56:
  case 67: {
    LoadEditorObjectPreview(s);
    *(int *)(s + 0xf7f4) = 0;
    SetControlVisibility(s + 0xf7e8, 0);
    Point p = *(Point *)(target_0220b5e0 + 0x308);
    p.y -= 112;
    *(int *)(s + 0xf844) = p.x;
    *(int *)(s + 0xf848) = p.y;
    break;
  }
  }
  PlaySoundEffect(s + 0x29d8, 14);
  ResetEditorIdleTimer(s);
}
