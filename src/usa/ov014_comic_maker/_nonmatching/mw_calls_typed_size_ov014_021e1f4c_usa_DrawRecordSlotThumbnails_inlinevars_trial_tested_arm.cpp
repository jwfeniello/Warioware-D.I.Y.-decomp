/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawComicPanelThumbnails ov014_021e1f4c_usa_DrawRecordSlotThumbnails_v11
#define SetEntryAnimation target_02011960
#define SetCanvasPixel target_01ff89bc
#define IsComicPanelLocked target_021e25fc
#define GetComicPanel target_02032274
#define gSaveWriteRecord target_021cb850
#define IsComicPanelUsed target_021e2330
#define GetSpriteTileNumber target_0200aa84
#define FillCanvas target_01ff8398
#define DrawScaledTileMask target_01ff8f88
#define QueueCanvasToVram target_01ff87cc
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/comic_home.h"

/* The sprites as byte offsets from the scene; indexing the arrays compiles
 * differently. */
#define SPRITE_AT(home, offset, i)                                                                 \
    ((MenuSprite *)((u8 *)(home) + (offset) + (i) * (int)sizeof(MenuSprite)))
#define PANEL_SPRITE(home, i) SPRITE_AT(home, 0x3E04, i)
#define IMPORT_SPRITE(home, i) SPRITE_AT(home, 0x4F84, i)
#define IMPORT_SPRITE_FLAGS(home, i)                                                               \
    (((u8 *)(home) + 0x4F84 + (i) * (int)sizeof(MenuSprite))[0x20]) /* MenuSprite.flags */
COMIC_HOME_FIELD(ComicHome, panelSprites, 0x3E04);
COMIC_HOME_FIELD(ComicHome, importSprites, 0x4F84);

extern "C" {
extern u8 *gSaveWriteRecord; /* the comic being edited (ComicData) */
int IsComicPanelLocked(ComicHome *, int panel), IsComicPanelUsed(ComicHome *, u8 *comic, int panel),
    GetSpriteTileNumber(u8 *image);
u8 *GetComicPanel(u8 *comic, int panel);
void SetEntryAnimation(MenuSprite *, int state, int), FillCanvas(CanvasSurface *, int color),
    DrawScaledTileMask(CanvasSurface *, u8 *bitmap, int clear, int ink, int step),
    SetCanvasPixel(CanvasSurface *, int x, int y, int color),
    QueueCanvasToVram(CanvasSurface *, int target, int offset);
}

/* States of a panel's sprite (SetEntryAnimation). */
#define PANEL_DRAWN 0
#define PANEL_EMPTY 1
#define PANEL_LOCKED 2

/* A thumbnail: the 192 x 128 panel at a quarter of its size, 48 x 32
 * pixels, in the middle of a 64 x 64 sprite, with a one-pixel frame. */
#define THUMB_SIZE 64
#define THUMB_LEFT 8
#define THUMB_RIGHT 56
#define THUMB_TOP 16
#define THUMB_BOTTOM 48
#define THUMB_STEP 4
#define COLOR_PAPER 14
#define COLOR_INK 1
#define THUMB_TARGET (GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ)

/* Draws the four panels' sprites of the panel tab and of the import picker:
 * a drawn panel as its thumbnail, an unused one as empty or, under an edit
 * lock, as locked without input. An unused panel can't be chosen in the
 * import picker either. */
extern "C" void DrawComicPanelThumbnails(ComicHome *home) {
    for (int i = 0; i < COMIC_HOME_PANELS; i++) {
        MenuSprite *sprite = PANEL_SPRITE(home, i);
        sprite->flags &= ~SCENE_CONTROL_LOCKED;
        if (IsComicPanelLocked(home, i)) {
            SetEntryAnimation(sprite, PANEL_LOCKED, 0);
            sprite->flags |= SCENE_CONTROL_LOCKED;
        } else {
            SetEntryAnimation(sprite, PANEL_EMPTY, 0);
            MenuSprite *importSprite = IMPORT_SPRITE(home, i);
            SetEntryAnimation(importSprite, PANEL_EMPTY, 0);
            importSprite->flags |= SCENE_CONTROL_LOCKED;
        }
        u8 **comic = &gSaveWriteRecord;
        if (GetComicPanel(*comic, i)) {
            if (IsComicPanelUsed(home, *comic, i)) {
                MenuSprite *drawn = PANEL_SPRITE(home, i);
                SetEntryAnimation(drawn, PANEL_DRAWN, 0);
                drawn->flags &= ~SCENE_CONTROL_LOCKED;
                SetEntryAnimation(IMPORT_SPRITE(home, i), PANEL_DRAWN, 0);
                IMPORT_SPRITE_FLAGS(home, i) &= ~SCENE_CONTROL_LOCKED;
                SetEntryAnimation(drawn, PANEL_DRAWN, 0);
                CanvasSurface *thumbnail = &home->thumbnails[i];
                FillCanvas(thumbnail, 0);
                home->thumbnails[i].clipLeft = THUMB_LEFT;
                home->thumbnails[i].clipRight = THUMB_RIGHT;
                home->thumbnails[i].clipTop = THUMB_TOP;
                home->thumbnails[i].clipBottom = THUMB_BOTTOM;
                DrawScaledTileMask(thumbnail, GetComicPanel(*comic, i), COLOR_PAPER, COLOR_INK,
                                   THUMB_STEP);
                home->thumbnails[i].clipLeft = 0;
                home->thumbnails[i].clipRight = THUMB_SIZE;
                home->thumbnails[i].clipTop = 0;
                home->thumbnails[i].clipBottom = THUMB_SIZE;
                for (int x = THUMB_LEFT - 1; x <= THUMB_RIGHT; x++) {
                    SetCanvasPixel(thumbnail, x, THUMB_TOP - 1, COLOR_INK);
                    SetCanvasPixel(thumbnail, x, THUMB_BOTTOM, COLOR_INK);
                }
                for (int y = THUMB_TOP - 1; y <= THUMB_BOTTOM; y++) {
                    SetCanvasPixel(thumbnail, THUMB_LEFT - 1, y, COLOR_INK);
                    SetCanvasPixel(thumbnail, THUMB_RIGHT, y, COLOR_INK);
                }
                QueueCanvasToVram(thumbnail, THUMB_TARGET, GetSpriteTileNumber(sprite->image) << 7);
            } else
                SetEntryAnimation(sprite, IsComicPanelLocked(home, i) ? PANEL_LOCKED : PANEL_EMPTY,
                                  0);
        }
    }
}
