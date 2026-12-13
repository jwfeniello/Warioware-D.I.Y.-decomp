/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectAnimationSpeed ov017_021ed8f8_usa_SelectObjectAnimationMode
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
#define GetObjectArtRate target_020310a4
#define SetObjectAnimationByte target_02031070
#define gSaveWriteRecord target_021cb850
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define PlaySoundOnce target_02005bbc
#define SetWidgetTextFromTable target_02037c78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define UpdateGraphicsMenuObjects target_021f3ae8
#define ResetAnimationTimer target_021f4238
#define SetAnimationSpeedIcon target_021f4334
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern void *gSaveWriteRecord; /* the microgame being edited */
extern int gGraphicsEditObject, gGraphicsEditAnimation; /* object and animation being edited */
int GetObjectArtRate(void *, int, int); /* animation speed */
void SetObjectAnimationByte(void *, int, int, int), PlaySoundEffect(GraphicsSound *, int),
    StopSoundHandle_02005be0(GraphicsSound *, int), PlaySoundOnce(GraphicsSound *, int),
    SetWidgetTextFromTable(GraphicsEditor *, GraphicsWidget *, int),
    MoveWidgetToAbsolutePositionAlt(GraphicsWidget *, int, int, int, int), UpdateGraphicsMenuObjects(GraphicsEditor *, int),
    ResetAnimationTimer(GraphicsEditor *), SetAnimationSpeedIcon(GraphicsEditor *);
}

/* Press handler of the speed buttons (speedWidgets[0]-[4]): unless the
 * button's speed is already set, plays sound 5 and restarts the button's
 * sound on toolSound, stores the speed (the button id) in the animation
 * (SetObjectAnimationByte, read back by GetObjectArtRate), slides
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
  StopSoundHandle_02005be0(&editor->toolSound, 0);
  PlaySoundOnce(&editor->toolSound, info->pressSound);
  SetWidgetTextFromTable(editor, choice, 0);
  SetObjectAnimationByte(*gameSlot, gGraphicsEditObject, gGraphicsEditAnimation, choice->id);
  GraphicsWidget *selected = &editor->speedWidgets[choice->id];
  MoveWidgetToAbsolutePositionAlt(&editor->speedWidgets[SPEED_CURSOR], selected->x,
                  selected->y, 8, 4);
  UpdateGraphicsMenuObjects(editor, 0);
  ResetAnimationTimer(editor);
  SetAnimationSpeedIcon(editor);
}
