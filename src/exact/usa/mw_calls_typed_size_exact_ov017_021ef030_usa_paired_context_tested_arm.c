/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshGraphicsCanvasControls ov017_021ef030_usa_paired_context_v0
#define SetControlVisibility target_0200ea20
#define gGraphicsEditTarget target_021a2c94
#define IsGraphicsEditTargetPart target_021e3080
#define _s32_div_f target_020b3f68
#define gGraphicsColorPage target_021a2bb4
#define SetSpriteAnimationIndex target_0200aa2c
#define CloseControlIfOpen target_0200e4a4
#define SetEntryAnimation target_02011960
#define PlaceColorMark target_021f35e0
#define UpdateGraphicsMenuObjects target_021f3ae8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

#define BUTTON_COLOR_PAGE 5     /* buttons[5]: probably the next colour page */
#define TOOL_BUTTON_COUNT 10

extern s32 gGraphicsEditTarget; /* enum GraphicsEditTarget */
extern u32 gGraphicsColorPage; /* colour page */
s32 IsGraphicsEditTargetPart(GraphicsEditor *);
s32 _s32_div_f(s32, s32);
void SetSpriteAnimationIndex(void *, s16);
void CloseControlIfOpen(void *);
void SetControlVisibility(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void PlaceColorMark(GraphicsEditor *);
void UpdateGraphicsMenuObjects(GraphicsEditor *, s32);

/* Common control refresh of the paint screen (ShowGraphicsMainModeControls
 * and the other mode functions start with it). Shows every tool and main
 * button; shows each scroll arrow (buttons[28]-[31]) only when the shown
 * image is larger than the view on that axis and the scroll is not at that
 * edge, and places the arrows around the view. Shows buttons[1] unless the
 * editor panel is open, the frame panel for an object, toolCursors[0] for
 * object frames and [1] for object parts. Then sets the active bits of the
 * tool controls: the groups and lists of tools 3, 6 and 7 off, the main
 * buttons off except [1], [19]-[23] and [25]. buttons[5] (the next colour
 * page, probably) is shown only outside piece edits while the colour page
 * is at or after the last one. */
void RefreshGraphicsCanvasControls(GraphicsEditor *editor) {
    s32 imageHeight, imageWidth, minScrollY, minScrollX, viewWidth, viewHeight, scale, scrollsY, scrollsX;
    s32 i;

    viewHeight = editor->viewMaxHeight;
    scale = editor->zoomScale;
    imageHeight = editor->imageHeight;
    /* Scroll at which the view touches the top (left) edge of the image. */
    minScrollY = ((s32)(editor->canvasHeight - imageHeight) + _s32_div_f(viewHeight << 12, scale)) / 2;
    viewWidth = editor->viewMaxWidth;
    imageWidth = editor->imageWidth;
    minScrollX = ((s32)(editor->canvasWidth - imageWidth) + _s32_div_f(viewWidth << 12, scale)) / 2;
    scrollsY = viewHeight < (imageHeight * scale) / 4096;
    scrollsX = viewWidth < (imageWidth * scale) / 4096;
    for (i = 0; i < TOOL_BUTTON_COUNT; i++) {
        SetControlVisibility(&editor->toolButtons[i], 1);
    }
    for (i = 0; i < MAIN_BUTTON_COUNT; i++) {
        SetControlVisibility(&editor->buttons[i], 1);
    }
    SetControlVisibility(&editor->buttons[BUTTON_SCROLL_UP], scrollsY && editor->scrollY != minScrollY);
    SetControlVisibility(&editor->buttons[BUTTON_SCROLL_DOWN],
                         scrollsY && editor->scrollY != (s32)editor->canvasHeight - minScrollY);
    SetControlVisibility(&editor->buttons[BUTTON_SCROLL_RIGHT],
                         scrollsX && editor->scrollX != (s32)editor->canvasWidth - minScrollX);
    SetControlVisibility(&editor->buttons[BUTTON_SCROLL_LEFT], scrollsX && editor->scrollX != minScrollX);
    editor->buttons[BUTTON_SCROLL_UP].x = editor->viewX + 0x80;
    editor->buttons[BUTTON_SCROLL_UP].y = 0x62 - editor->viewMaxHeight / 2 + editor->viewY;
    editor->buttons[BUTTON_SCROLL_DOWN].x = editor->viewX + 0x80;
    editor->buttons[BUTTON_SCROLL_DOWN].y = editor->viewMaxHeight / 2 + 0x5E + editor->viewY;
    editor->buttons[BUTTON_SCROLL_LEFT].x = 0x82 - editor->viewMaxWidth / 2 + editor->viewX;
    editor->buttons[BUTTON_SCROLL_LEFT].y = editor->viewY + 0x60;
    editor->buttons[BUTTON_SCROLL_RIGHT].x = editor->viewMaxWidth / 2 + 0x7E + editor->viewX;
    editor->buttons[BUTTON_SCROLL_RIGHT].y = editor->viewY + 0x60;
    SetControlVisibility(&editor->buttons[BUTTON_PANEL], editor->editorPanelOpen == 0);
    if (editor->flag1CDCF != 0) {
        if (editor->touchSeen == 0) {
            CloseControlIfOpen(&editor->buttons[BUTTON_PANEL]);
        }
        SetEntryAnimation(&editor->buttons[BUTTON_PANEL], 1, 0);
    }
    SetControlVisibility(&editor->frameList, gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT);
    PlaceColorMark(editor);
    SetControlVisibility(&editor->toolCursors[0],
                         gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT || gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT_PART);
    SetControlVisibility(&editor->toolCursors[1], gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT_PART);
    editor->toolGroup.active = 1;
    editor->toolButtons[6].widget.active = 1;
    editor->toolButtons[3].widget.active = 1;
    editor->toolButtons[7].widget.active = 1;
    editor->shapeGroup.active = 0;
    editor->stampCategoryGroup.active = 0;
    editor->textOptionGroup.active = 0;
    editor->selectionOptionGroup.active = 0;
    editor->tool9OptionGroup.active = 0;
    editor->colorGroup.active = 1;
    editor->colorMark.active = 1;
    editor->pageItemGroup.active = 0;
    editor->pageItemMark.active = 0;
    /* Through the active byte: the bitfield store in this loop compiles
     * to another addressing. */
    for (i = 0; i < MAIN_BUTTON_COUNT; i++) {
        GRAPHICS_WIDGET_ACTIVE_BYTE(&editor->buttons[i]) &= ~1;
    }
    if (editor->flag1CDCF == 0 || editor->touchSeen != 0) {
        editor->buttons[BUTTON_PANEL].active = 1;
    }
    editor->buttons[21].active = 1;
    editor->buttons[19].active = 1;
    editor->buttons[20].active = 1;
    GRAPHICS_SET_ACTIVE(&editor->buttons[22], IsGraphicsEditTargetPart(editor) == 0);
    GRAPHICS_SET_ACTIVE(&editor->buttons[23], IsGraphicsEditTargetPart(editor));
    editor->buttons[25].active = 1;
    if (editor->subEdit == 0 &&
        gGraphicsColorPage >= (editor->images2524[0].heightTiles >> 1) -
                               ((gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL ||
                                 gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL_PART) ? 1 : 2)) {
        SetControlVisibility(&editor->buttons[BUTTON_COLOR_PAGE], 1);
        SetSpriteAnimationIndex(editor->buttons[BUTTON_COLOR_PAGE].image, 0x5F);
        editor->buttons[BUTTON_COLOR_PAGE].touchDisabled = 0;
        editor->buttons[BUTTON_COLOR_PAGE].active = 1;
    } else {
        editor->buttons[BUTTON_COLOR_PAGE].active = 0;
    }
    SetControlVisibility(&editor->toolPanel[7], 0);
    SetControlVisibility(&editor->toolPanel[6], 0);
    UpdateGraphicsMenuObjects(editor, 0);
}
