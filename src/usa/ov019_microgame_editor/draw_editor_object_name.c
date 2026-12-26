typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/decls/main_game_systems.h"

/* Returns the object's name (ov017 passes it as a message argument); the
 * symbol name is misleading. */
const char *GetObjectName(u8 *game, int object);
extern u8 gSaveWriteRecord[];  /* CurrentGame: pointer to the game being edited */
void DrawColoredSpriteText(EditorControl *, const char *, int);

/* If the selected object exists, draws its name on topBarButtons[1]
 * (third argument 14). */
void DrawEditorObjectName(MicrogameEditor *editor)
{
  /* The address is kept in a register and read before each call. */
  u8 **game = (u8 **) gSaveWriteRecord;
  if (IsObjectSlotUsed(*game, editor->object) == 0)
  {
    return;
  }
  DrawColoredSpriteText(&editor->topBarButtons[1], GetObjectName(*game, editor->object), 0xe);
}
