/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectAnimationCopyDestination ov017_021fb2b0_usa_SelectAnimationCopyDestination
#define gGraphicsSelectorObject target_021a2ba4
#define gGraphicsMenuObject target_021a2c64
#define GetObjectArtFrameCount target_02031458
#define gSaveManagerHigh target_021cad24
#define GetObjectSize target_02030fec
#define MoveDisplayObjectToObject target_0200f144
#define ShowAnimationCopyDestPrompt target_021fdba8
#define RenderResizedAnimationFrames target_021fdd2c
#define SetUpAnimationPlayer target_021ff4e0
#define DrawAnimationNameLabel target_021fe188
#define SetFrameEditorPanelCallback target_021ff044
#define UpdateAnimationCostDisplay target_021ff0c4
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
struct Widget {
  u8 pad[356];
  unsigned short low : 12, palette : 4;
  u8 rest[10];
};
extern "C" {
extern u8 gSaveManagerHigh[];
extern int gGraphicsSelectorObject, gGraphicsMenuObject;
int GetObjectArtFrameCount(u8 *, int, int);
u8 GetObjectSize(u8 *, int);
void MoveDisplayObjectToObject(u8 *, Widget *, int, int), ShowAnimationCopyDestPrompt(u8 *),
    RenderResizedAnimationFrames(u8 *, int, int, int), SetUpAnimationPlayer(u8 *, int),
    DrawAnimationNameLabel(u8 *), SetFrameEditorPanelCallback(u8 *, int, int, int),
    UpdateAnimationCostDisplay(u8 *, int, int, int, int), SetControlVisibility(u8 *, int);
}

/* After "copy" was pressed: asks for the place of the copy. The animation
 * becomes the source and the others are greyed; the cursor goes to the
 * first empty one, and the cost of the copy is shown. */
extern "C" void SelectAnimationCopyDestination(u8 *s) {
  u8 **owner = (u8 **)(gSaveManagerHigh + 0xb2c);
  int i = 0;
  s[88] &= ~128;
  (*(int *)(s + 0xfbc4)) = *(int *)(s + 0xfbd0);
  for (; i < 4; i++) {
    if (GetObjectArtFrameCount(*owner, gGraphicsSelectorObject, i)) {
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
    if (!GetObjectArtFrameCount(*owner, gGraphicsSelectorObject, *(int *)(s + 0xfbd0)))
      break;
    ++(*(int *)(s + 0xfbd0));
  }
  MoveDisplayObjectToObject(s + 0x65f8,
                  &((Widget *)(s + 0x3688))[*(int *)(s + 0xfbd0) + 20], 8, 4);
  ShowAnimationCopyDestPrompt(s);
  int size = GetObjectSize(*owner, gGraphicsMenuObject);
  *(int *)(s + 0xfbd4) = gGraphicsMenuObject;
  RenderResizedAnimationFrames(s, size, 0, 0);
  SetUpAnimationPlayer(s, size);
  DrawAnimationNameLabel(s);
  SetFrameEditorPanelCallback(s, 0, 1, 1);
  UpdateAnimationCostDisplay(s, 0, 1, 1, 0);
  SetControlVisibility(s + 0x2ba0, 0);
  s[0x2bcc] &= ~1;
}