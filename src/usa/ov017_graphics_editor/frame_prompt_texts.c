typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void DrawPromptText(GraphicsObjectMenu *, GraphicsSurface *, u8 *);
void MapTitleTextToMainBg2(GraphicsObjectMenu *);
u8 *GetMessageString(u8 *, s32);
extern u8 gMessageBank[];

/* Object screen prompts. Each draws one message of bank 0x10 into
 * promptImage, activates the control at 0xC84 and clears the top screen
 * tilemap. */

/* Message 0x10000A. */
void ShowFrameCopyPrompt(GraphicsObjectMenu *menu) {
    DrawPromptText(menu, &menu->promptImage, GetMessageString(gMessageBank, 0x10000A));
    GRAPHICS_SET_ACTIVE(menu->controlC84, 1);
    MapTitleTextToMainBg2(menu);
}

/* Message 0x10000D. */
void ShowFrameResizePromptMsg0D(GraphicsObjectMenu *menu) {
    DrawPromptText(menu, &menu->promptImage, GetMessageString(gMessageBank, 0x10000D));
    GRAPHICS_SET_ACTIVE(menu->controlC84, 1);
    MapTitleTextToMainBg2(menu);
}

/* Message 0x100011. */
void ShowFrameResizePromptMsg11(GraphicsObjectMenu *menu) {
    DrawPromptText(menu, &menu->promptImage, GetMessageString(gMessageBank, 0x100011));
    GRAPHICS_SET_ACTIVE(menu->controlC84, 1);
    MapTitleTextToMainBg2(menu);
}

/* Message 0x10000B. */
void ShowAnimationSourcePrompt(GraphicsObjectMenu *menu) {
    DrawPromptText(menu, &menu->promptImage, GetMessageString(gMessageBank, 0x10000B));
    GRAPHICS_SET_ACTIVE(menu->controlC84, 1);
    MapTitleTextToMainBg2(menu);
}

/* Message 0x10000C. */
void ShowAnimationCopyDestPrompt(GraphicsObjectMenu *menu) {
    DrawPromptText(menu, &menu->promptImage, GetMessageString(gMessageBank, 0x10000C));
    GRAPHICS_SET_ACTIVE(menu->controlC84, 1);
    MapTitleTextToMainBg2(menu);
}

/* Message 0x100010. */
void ShowFramePromptText_021fdbf4(GraphicsObjectMenu *menu) {
    DrawPromptText(menu, &menu->promptImage, GetMessageString(gMessageBank, 0x100010));
    GRAPHICS_SET_ACTIVE(menu->controlC84, 1);
    MapTitleTextToMainBg2(menu);
}

/* Message 0x10000E when `which` is set, else 0x10000F. */
void ShowFramePromptText_021fdc40(GraphicsObjectMenu *menu, s32 which) {
    s32 message;

    if (which != 0) {
        message = 0x10000E;
    } else {
        message = 0x10000F;
    }
    DrawPromptText(menu, &menu->promptImage, GetMessageString(gMessageBank, message));
    GRAPHICS_SET_ACTIVE(menu->controlC84, 1);
    MapTitleTextToMainBg2(menu);
}
