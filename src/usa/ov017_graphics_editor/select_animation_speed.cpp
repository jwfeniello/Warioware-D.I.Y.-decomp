typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern void *gSaveWriteRecord; /* the microgame being edited */
extern int gGraphicsEditObject, gGraphicsEditAnimation; /* object and animation being edited */
int GetObjectArtRate(void *, int, int); /* animation speed */
void SetObjectArtRate(void *, int, int, int), PlaySoundEffect(GraphicsSound *, int),
    StopSoundPlayer(GraphicsSound *, int), PlaySoundOnce(GraphicsSound *, int),
    ShowButtonHint(GraphicsEditor *, GraphicsWidget *, int),
    MoveDisplayObjectTo(GraphicsWidget *, int, int, int, int), UpdateGraphicsMenuObjects(GraphicsEditor *, int),
    ResetAnimationTimer(GraphicsEditor *), SetAnimationSpeedIcon(GraphicsEditor *);
}

/* Press handler of the speed buttons (speedWidgets[0]-[4]): unless the
 * button's speed is already set, plays sound 5 and restarts the button's
 * sound on toolSound, stores the speed (the button id) in the animation
 * (SetObjectArtRate, read back by GetObjectArtRate), slides
 * the cursor onto the button and updates the menu objects, the animation
 * timer and the speed icon. */
extern "C" void SelectAnimationSpeed(GraphicsEditor *editor,
                                                             GraphicsWidget *choice) {
  void **gameSlot = &gSaveWriteRecord;
  unsigned speed = choice->id;
  int current = GetObjectArtRate(*gameSlot, gGraphicsEditObject, gGraphicsEditAnimation);
  if (current == speed)
    return;
  const GraphicsWidgetInfo *info = choice->info;
  PlaySoundEffect(&editor->soundEffects, 5);
  StopSoundPlayer(&editor->toolSound, 0);
  PlaySoundOnce(&editor->toolSound, info->pressSound);
  ShowButtonHint(editor, choice, 0);
  SetObjectArtRate(*gameSlot, gGraphicsEditObject, gGraphicsEditAnimation, choice->id);
  GraphicsWidget *selected = &editor->speedWidgets[choice->id];
  MoveDisplayObjectTo(&editor->speedWidgets[SPEED_CURSOR], selected->x,
                  selected->y, 8, 4);
  UpdateGraphicsMenuObjects(editor, 0);
  ResetAnimationTimer(editor);
  SetAnimationSpeedIcon(editor);
}
