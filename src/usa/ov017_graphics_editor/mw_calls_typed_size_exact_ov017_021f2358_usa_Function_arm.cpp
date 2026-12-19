/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadStampSheetAndRenderIcons ov017_021f2358_usa_Function
#define InitCanvasSurface target_01ff82f0
#define GetCanvasPixel target_01ff8a38
#define SetControlVisibility target_0200ea20
#define gGraphicsEditTarget target_021a2c94
#define SetRomDirectory target_0200136c
#define ReleaseImageBuffer target_01ff8364
#define LoadCanvasCharFileWithFormat target_01ff8540
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define CopyClampedBufferRange target_01ff8488
#define SetCanvasPixel target_01ff89bc
#define QueueCanvasToVram target_01ff87cc
#define GetSpriteTileNumber target_0200aa84
#define str_Menu_GTG_ov017 target_022052c4
#define LoadStampSheetAndRenderIcons_data_02202c44 target_02202c44
/* NAMES END */
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/graphics_editor.h"

extern "C" {
void SetRomDirectory(void *p);
void ReleaseImageBuffer(GraphicsSurface *surface);
void LoadCanvasCharFileWithFormat(GraphicsSurface *surface, u32 file, int a, int b);
void ConstructImageBuffer(GraphicsSurface *surface);
void DestructImageBuffer(GraphicsSurface *surface);
void InitCanvasSurface(GraphicsSurface *surface, int widthTiles, int heightTiles);
void CopyClampedBufferRange(GraphicsSurface *surface, int a, u8 *data, int offset, int size);
int GetCanvasPixel(GraphicsSurface *surface, int x, int y);
void SetCanvasPixel(GraphicsSurface *surface, int x, int y, int value);
void QueueCanvasToVram(GraphicsSurface *surface, int vramTarget, int offset);
void SetControlVisibility(void *control, int visible);
int GetSpriteTileNumber(u8 *sprite);

extern int gGraphicsEditTarget; /* enum GraphicsEditTarget */
extern u8 str_Menu_GTG_ov017[];
extern u8 LoadStampSheetAndRenderIcons_data_02202c44[]; /* stamp icon sheet files: [record slot][category] */
}

#define STAMPS_PER_PAGE 11
#define ICON_SIZE 16
/* VRAM target 0x38: main and sub engine sprite tiles. */
#define BOTH_SPRITE_VRAM (GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ)
#define BUTTON_PAGE_PREVIOUS 19 /* buttons[19] and [20]: probably the page arrows */
#define BUTTON_PAGE_NEXT 20

#pragma always_inline on
/* Whether a panel of a comic is edited (the name is from before that was
 * known). */
static inline int IsRecordSlot() { return gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL || gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL_PART; }
#define RECORD_SLOT IsRecordSlot()
/* The own stamps (64x64 piece edits) are the last category: 4 for record
 * slots, 3 otherwise. */
#define OWN_STAMP_CATEGORY (4 - (RECORD_SLOT ? 0 : 1))
#define CATEGORY (editor->stampCategoryGroup.selected)
#define PAGE (editor->stampPage)

/* Draws the 11 stamp icons of the shown page (pixel 0 becomes transparent
 * 14), shows the page item buttons and sends the icons to their sprite
 * tiles. The retail code has the loop twice, once per icon source. */
#define DRAW_ICONS(ICON_PIXEL)                                                \
    for (i = 0; i < STAMPS_PER_PAGE; i++) {                                   \
        GraphicsSurface *icon = &editor->pageItemIcons[i];                    \
        InitCanvasSurface(icon, 2, 2);                                        \
        for (y = 0; y < ICON_SIZE; y++) {                                     \
            for (x = 0; x < ICON_SIZE; x++) {                                 \
                int v = ICON_PIXEL;                                           \
                if (v == 0)                                                   \
                    v = 0xe;                                                  \
                SetCanvasPixel(icon, x, y, v);                                \
            }                                                                 \
        }                                                                     \
        button = &editor->pageItemButtons[i];                                 \
        SetControlVisibility(button, 1);                                      \
        QueueCanvasToVram(icon, BOTH_SPRITE_VRAM, GetSpriteTileNumber(button->widget.image) << 7); \
    }

/* Loads the icon sheet of the chosen stamp category into images2524[1]
 * and draws the icons of stampPage on the page item buttons. For the own
 * stamps the icons are the stamps of stampData scaled down by 4. The page
 * arrows (buttons[19], [20]) are on when the sheet has 2 or more pages
 * (8 px rows, so heightTiles >= 4); on a record slot pageItemButtons[5] is
 * shown only outside category 3. */
extern "C" void LoadStampSheetAndRenderIcons(GraphicsEditor *editor)
{
    int x, y, i;
    GraphicsButton *button;

    SetRomDirectory(str_Menu_GTG_ov017);
    ReleaseImageBuffer(&editor->images2524[1]);
    {
        int category = CATEGORY;
        LoadCanvasCharFileWithFormat(&editor->images2524[1], ((u32 (*)[5])LoadStampSheetAndRenderIcons_data_02202c44)[RECORD_SLOT][category], 0, 0);
    }
    if (CATEGORY == OWN_STAMP_CATEGORY) {
        GraphicsSurface ownStamps;
        ConstructImageBuffer(&ownStamps);
        InitCanvasSurface(&ownStamps, 8, 0xb0);
        CopyClampedBufferRange(&ownStamps, 0, (u8 *)editor->stampData + 4, 0, 0xb000);
        DRAW_ICONS(GetCanvasPixel(&ownStamps, x << 2, ((PAGE * STAMPS_PER_PAGE + i) << 6) + (y << 2)));
        DestructImageBuffer(&ownStamps);
    } else {
        /* Declared again: without these the registers differ. */
        int x, y, i; GraphicsButton *button;
        DRAW_ICONS(GetCanvasPixel(&editor->images2524[1], x + (i << 4), y + (PAGE << 4)));
    }
    editor->buttons[BUTTON_PAGE_PREVIOUS].active = editor->images2524[1].heightTiles >= 4;
    editor->buttons[BUTTON_PAGE_NEXT].active = editor->images2524[1].heightTiles >= 4;
    if (RECORD_SLOT)
        SetControlVisibility(&editor->pageItemButtons[5], CATEGORY != 3);
}
