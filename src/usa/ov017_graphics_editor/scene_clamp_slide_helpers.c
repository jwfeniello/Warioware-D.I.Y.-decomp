typedef unsigned int u32;
typedef int s32;
typedef signed char s8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"

void DestroySceneWidgetResources();

void CallDestroySceneWidgetResources(void) {
    DestroySceneWidgetResources();
}

/* Clamps *value to [low, high]. */
void ClampInt_021e4664(s32 *value, s32 low, s32 high) {
    if (*value < low) {
        *value = low;
    }
    if (*value > high) {
        *value = high;
    }
}

/* Button press: activates the touched button and plays its sound. */
void PressGraphicsPlainButton(GraphicsEditor *editor, GraphicsWidget *button) {
    ShowButtonStateAndPlaySound(editor, button, 0, 1, 0);
}

/* Sets animation 0 on the first main control. */
void ResetSpriteAt8F28(GraphicsEditor *editor) {
    SetEntryAnimation(&editor->buttons[0], 0, 0);
}

/* Slides the panel at 0xE5A8 up by 32 pixels over 8 frames. */
void SlideOutListE5A8(GraphicsEditor *editor) {
    MoveDisplayObjectTo(&editor->slidePanel, 0, -0x20, 8, 4);
}

/* Slides the same panel back to y 0. */
void SlideInListE5A8(GraphicsEditor *editor) {
    MoveDisplayObjectTo(&editor->slidePanel, 0, 0, 8, 4);
}

/* Returns 1 for the edit targets 3-5, which edit a part of a background,
 * object or record slot with a size of their own. */
s32 IsGraphicsEditTargetPart(void) {
    if (gGraphicsEditTarget - GRAPHICS_EDIT_BACKGROUND_PART <= 2U) {
        return 1;
    }
    return 0;
}

/* Clamps the signed byte *value to [low, high]. */
void ClampS8_021e4680(s8 *value, s32 low, s32 high) {
    if (*value < low) {
        *value = (s8) low;
    }
    if (*value > high) {
        *value = (s8) high;
    }
}
