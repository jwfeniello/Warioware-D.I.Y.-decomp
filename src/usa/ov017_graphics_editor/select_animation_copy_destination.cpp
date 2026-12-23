#include "wwdiy/save_access.h"
typedef unsigned char u8;
struct Widget {
  u8 pad[356];
  unsigned short low : 12, palette : 4;
  u8 rest[10];
};
extern "C" {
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
  s[88] &= ~128;
  (*(int *)(s + 0xfbc4)) = *(int *)(s + 0xfbd0);
  for (int i = 0; i < 4; i++) {
    if (GetObjectArtFrameCount(gSaveManager.EditedGameSlot(), gGraphicsSelectorObject, i)) {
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
    if (!GetObjectArtFrameCount(gSaveManager.EditedGameSlot(), gGraphicsSelectorObject, *(int *)(s + 0xfbd0)))
      break;
    ++(*(int *)(s + 0xfbd0));
  }
  MoveDisplayObjectToObject(s + 0x65f8,
                  &((Widget *)(s + 0x3688))[*(int *)(s + 0xfbd0) + 20], 8, 4);
  ShowAnimationCopyDestPrompt(s);
  int size = GetObjectSize(gSaveManager.EditedGameSlot(), gGraphicsMenuObject);
  *(int *)(s + 0xfbd4) = gGraphicsMenuObject;
  RenderResizedAnimationFrames(s, size, 0, 0);
  SetUpAnimationPlayer(s, size);
  DrawAnimationNameLabel(s);
  SetFrameEditorPanelCallback(s, 0, 1, 1);
  UpdateAnimationCostDisplay(s, 0, 1, 1, 0);
  SetControlVisibility(s + 0x2ba0, 0);
  s[0x2bcc] &= ~1;
}