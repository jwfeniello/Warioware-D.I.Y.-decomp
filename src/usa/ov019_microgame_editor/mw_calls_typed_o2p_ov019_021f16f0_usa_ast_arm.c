/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSelectedObjectName_021f16f0 ov019_021f16f0_usa_ast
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

/* If the selected object exists, draws its name on topBarButtons[1]
 * (third argument 14). */
void DrawSelectedObjectName_021f16f0(MicrogameEditor *editor)
{
  /* The address is kept in a register and read before each call. */
  u8 **game = (u8 **) gSaveWriteRecord;
  if (IsObjectSlotUsed(*game, editor->object) == 0)
  {
    return;
  }
  DrawSpriteText_020376c4(&editor->topBarButtons[1], GetObjectName(*game, editor->object), 0xe);
}
