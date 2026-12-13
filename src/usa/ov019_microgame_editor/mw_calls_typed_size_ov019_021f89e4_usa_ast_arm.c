/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateChosenObjectMarker ov019_021f89e4_usa_ast
#define GetObjectSize target_02030fec
#define gSaveWriteRecord target_021cb850
#define SetControlVisibility target_0200ea20
#define IsObjectRuleSlotUsed target_02030a34
#define SetSpriteAnimationIndex target_0200aa2c
#define MoveControlToControl target_0200ef78
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern u32 IsObjectRuleSlotUsed(u32 game, u32 object, u32 rule);
extern u32 GetObjectSize(u32 game, u32 object);
extern u8 gSaveWriteRecord[];  /* CurrentGame: pointer to the game being edited */
extern void SetSpriteAnimationIndex(void *image, u32 index);
extern void SetControlVisibility(void *control, u32 visible);
extern void MoveControlToControl(void *control, void *target);

/* Sprite animations 0x4D + GetObjectSize are the object icons. */
#define OBJECT_ICON_ANIMATIONS 0x4d

/* When an object is picked for an argument (chosenObject) and its rule 0
 * slot is used, moves control7D68 onto that object's sprite in
 * stageDisplay, shows animation 0x4D + GetObjectSize(object) on
 * it and shows it; otherwise hides control7D68. */
void UpdateChosenObjectMarker(MicrogameEditor *editor)
{
  u32 object = editor->chosenObject;
  if (object != 0xffffffffu)
  {
    /* The address is kept in a register and read before each call;
     * reading gSaveWriteRecord directly loads the address twice. */
    u32 *game = (u32 *)gSaveWriteRecord;
    if (IsObjectRuleSlotUsed(*game, object, 0) != 0)
    {
      MoveControlToControl(&editor->control7D68, &editor->stageDisplay.sprites[editor->chosenObject]);
      SetSpriteAnimationIndex(editor->control7D68.image, ((s32) ((GetObjectSize(*game, editor->chosenObject) + OBJECT_ICON_ANIMATIONS) << 16)) >> 16);
      SetControlVisibility(&editor->control7D68, 1);
      return;
    }
  }
  SetControlVisibility(&editor->control7D68, 0);
}
