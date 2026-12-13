/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawAnimationSlotObjectName ov019_021f1740_usa_related_routine
#define IsObjectSlotUsed target_02030964
#define GetObjectName target_02030f94
#define gSaveWriteRecord target_021cb850
#define DrawSpriteText_020376c4 target_020376c4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

int IsObjectSlotUsed(u8 *game, int object);
/* Returns the object's name (ov017 passes it as a message argument); the
 * symbol name is misleading. */
const char *GetObjectName(u8 *game, int object);
extern u8 gSaveWriteRecord[];  /* CurrentGame: pointer to the game being edited */
void DrawSpriteText_020376c4(EditorControl *, const char *, int);

/* If the object picked for an argument (chosenObject) exists, draws its
 * name on objectInfoControls[4] (third argument 14). */
void DrawAnimationSlotObjectName(MicrogameEditor *editor)
{
  /* The address is kept in a register and read before each call. */
  u8 **game = (u8 **) gSaveWriteRecord;
  if (IsObjectSlotUsed(*game, editor->chosenObject) == 0)
  {
    return;
  }
  DrawSpriteText_020376c4(&editor->objectInfoControls[4], GetObjectName(*game, editor->chosenObject), 0xe);
}
