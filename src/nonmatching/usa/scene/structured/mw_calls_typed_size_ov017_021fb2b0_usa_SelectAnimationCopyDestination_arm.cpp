/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectAnimationCopyDestination ov017_021fb2b0_usa_SelectAnimationCopyDestination
#define GetObjectAnimationByte16 target_02031458
#define GetObjectAnimationByte target_02030fec
#define MoveSpriteToObjectPos target_0200f144
#define ShowAnimationCopyDestPrompt target_021fdba8
#define RenderResizedAnimationFrames target_021fdd2c
#define ShowObjectAnimationFrames target_021ff4e0
#define DrawFrameEditorObjectName target_021fe188
#define SetFrameEditorPanelCallback target_021ff044
#define UpdateCounterDisplay target_021ff0c4
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
struct Widget {
  u8 pad[356];
  unsigned short low : 12, palette : 4;
  u8 rest[10];
};
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2ba4, target_021a2c64;
int GetObjectAnimationByte16(u8 *, int, int);
u8 GetObjectAnimationByte(u8 *, int);
void MoveSpriteToObjectPos(u8 *, Widget *, int, int), ShowAnimationCopyDestPrompt(u8 *),
    RenderResizedAnimationFrames(u8 *, int, int, int), ShowObjectAnimationFrames(u8 *, int),
    DrawFrameEditorObjectName(u8 *), SetFrameEditorPanelCallback(u8 *, int, int, int),
    UpdateCounterDisplay(u8 *, int, int, int, int), SetControlVisibility(u8 *, int);
}

extern "C" void SelectAnimationCopyDestination(u8 *s) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  int i = 0;
  s[88] &= ~128;
  (*(int *)(s + 0xfbc4)) = *(int *)(s + 0xfbd0);
  for (; i < 4; i++) {
    if (GetObjectAnimationByte16(*owner, target_021a2ba4, i)) {
      for (int j = 0; j < 4; j++)
        ((Widget *)(s + 0x3688))[j + i * 4].palette = 2;
      ((Widget *)(s + 0x3688))[i + 24].palette = 2;
      ((Widget *)(s + 0x3688))[i + 20].palette = 2;
    }
  }
  for (int j = 0; j < 4; j++)
    ((Widget *)(s + 0x3688))[j + (*(int *)(s + 0xfbc4)) * 4].palette = 1;
  ((Widget *)(s + 0x3688))[(*(int *)(s + 0xfbc4)) + 24].palette = 1;
  ((Widget *)(s + 0x3688))[(*(int *)(s + 0xfbc4)) + 20].palette = 1;
  *(int *)(s + 0xfbd0) = 0;
  while (*(int *)(s + 0xfbd0) < 4) {
    if (!GetObjectAnimationByte16(*owner, target_021a2ba4, *(int *)(s + 0xfbd0)))
      break;
    ++(*(int *)(s + 0xfbd0));
  }
  MoveSpriteToObjectPos(s + 0x65f8,
                  &((Widget *)(s + 0x3688))[*(int *)(s + 0xfbd0) + 20], 8, 4);
  ShowAnimationCopyDestPrompt(s);
  int size = GetObjectAnimationByte(*owner, target_021a2c64);
  *(int *)(s + 0xfbd4) = target_021a2c64;
  RenderResizedAnimationFrames(s, size, 0, 0);
  ShowObjectAnimationFrames(s, size);
  DrawFrameEditorObjectName(s);
  SetFrameEditorPanelCallback(s, 0, 1, 1);
  UpdateCounterDisplay(s, 0, 1, 1, 0);
  SetControlVisibility(s + 0x2ba0, 0);
  s[0x2bcc] &= ~1;
}