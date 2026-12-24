typedef unsigned char u8;
#include "wwdiy/comic_home.h"
#include "wwdiy/save_access.h"

extern "C" {
int IsComicPanelLocked(ComicHome *, int panel), IsComicPanelUsed(ComicHome *, u8 *comic, int panel),
    GetSpriteTileNumber(u8 *image);
u8 *GetComicPanel(u8 *comic, int panel);
void SetEntryAnimation(MenuSprite *, int state, int), FillCanvas(CanvasSurface *, int color),
    DrawScaledTileMask(CanvasSurface *, u8 *bitmap, int clear, int ink, int step),
    SetCanvasPixel(CanvasSurface *, int x, int y, int color),
    QueueCanvasToVram(CanvasSurface *, int target, int offset);
}

/* The comic being edited (ComicData). */
#define EDITED_COMIC ((u8 *)gSaveManager.writeRecord)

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

/* MenuSprite.flags with bit 7 (SCENE_CONTROL_LOCKED) as a bit field. */
struct SpriteFlags {
    u8 low : 7, locked : 1;
};

#pragma always_inline on
static inline void SetLocked(MenuSprite *sprite, int locked) {
    ((SpriteFlags *)&sprite->flags)->locked = locked;
}
static inline void SetClip(CanvasSurface *surface, int left, int right, int top, int bottom) {
    surface->clipLeft = left;
    surface->clipRight = right;
    surface->clipTop = top;
    surface->clipBottom = bottom;
}

/* Draws the four panels' sprites of the panel tab and of the import picker:
 * a drawn panel as its thumbnail, an unused one as empty or, under an edit
 * lock, as locked without input. An unused panel can't be chosen in the
 * import picker either. */
extern "C" void DrawComicPanelThumbnails(ComicHome *home) {
    for (int i = 0; i < COMIC_HOME_PANELS; i++) {
        /* used at the end only: using it everywhere changes its register */
        MenuSprite *sprite = &home->panelSprites[i];
        SetLocked(&home->panelSprites[i], 0);
        if (IsComicPanelLocked(home, i)) {
            SetEntryAnimation(&home->panelSprites[i], PANEL_LOCKED, 0);
            SetLocked(&home->panelSprites[i], 1);
        } else {
            SetEntryAnimation(&home->panelSprites[i], PANEL_EMPTY, 0);
            SetEntryAnimation(&home->importSprites[i], PANEL_EMPTY, 0);
            SetLocked(&home->importSprites[i], 1);
        }
        if (GetComicPanel(EDITED_COMIC, i)) {
            if (IsComicPanelUsed(home, EDITED_COMIC, i)) {
                SetEntryAnimation(&home->panelSprites[i], PANEL_DRAWN, 0);
                SetLocked(&home->panelSprites[i], 0);
                SetEntryAnimation(&home->importSprites[i], PANEL_DRAWN, 0);
                SetLocked(&home->importSprites[i], 0);
                SetEntryAnimation(&home->panelSprites[i], PANEL_DRAWN, 0);

                FillCanvas(&home->thumbnails[i], 0);
                SetClip(&home->thumbnails[i], THUMB_LEFT, THUMB_RIGHT, THUMB_TOP, THUMB_BOTTOM);
                DrawScaledTileMask(&home->thumbnails[i], GetComicPanel(EDITED_COMIC, i), COLOR_PAPER,
                                   COLOR_INK, THUMB_STEP);
                SetClip(&home->thumbnails[i], 0, THUMB_SIZE, 0, THUMB_SIZE);
                for (int x = THUMB_LEFT - 1; x <= THUMB_RIGHT; x++) {
                    SetCanvasPixel(&home->thumbnails[i], x, THUMB_TOP - 1, COLOR_INK);
                    SetCanvasPixel(&home->thumbnails[i], x, THUMB_BOTTOM, COLOR_INK);
                }
                for (int y = THUMB_TOP - 1; y <= THUMB_BOTTOM; y++) {
                    SetCanvasPixel(&home->thumbnails[i], THUMB_LEFT - 1, y, COLOR_INK);
                    SetCanvasPixel(&home->thumbnails[i], THUMB_RIGHT, y, COLOR_INK);
                }
                QueueCanvasToVram(&home->thumbnails[i], THUMB_TARGET,
                                  GetSpriteTileNumber(sprite->image) << 7);
            } else {
                SetEntryAnimation(sprite, IsComicPanelLocked(home, i) ? PANEL_LOCKED : PANEL_EMPTY,
                                  0);
            }
        }
    }
}
