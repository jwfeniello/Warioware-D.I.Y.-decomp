typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern u8 gSaveManagerHigh[];
extern s32 gEditLock;   /* EDIT_SESSION_LESSON while a lesson runs */
s32 IsLessonActionOpened();

/* The game being edited: the pointer at data_021cad24 + 0xB2C (CurrentGame).
 * The relocation names data_021cad24, so it is addressed from there. */
#define EDITED_GAME (*(u8 **)((u8 *)gSaveManagerHigh + 0xB2C))

/* Returns 1 in a lesson when IsLessonActionOpened holds for the rules of the
 * edited game. */
s32 IsEditorRuleConditionSet(void) {
    if ((gEditLock == EDIT_SESSION_LESSON) && (IsLessonActionOpened(EDITED_GAME + GAME_RULES) != 0)) {
        return 1;
    }
    return 0;
}
