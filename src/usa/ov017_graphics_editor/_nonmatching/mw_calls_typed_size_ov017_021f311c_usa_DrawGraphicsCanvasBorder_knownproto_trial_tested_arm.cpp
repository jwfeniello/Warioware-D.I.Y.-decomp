/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowEditedImageOnSubScreen ov017_021f311c_usa_DrawGraphicsCanvasBorder_v0
#define MapTileLayerToBg target_020169b0
#define DrawTiledWindow target_0200910c
#define gGraphicsEditTarget target_021a2c94
#define gGraphicsEditFrame target_021a2c88
#define FillTilemapRange target_02008e20
#define gSubBg3 target_021a0b5c
#define LoadTileResourceAt target_02008fac
#define FillTileRect_02008ec0 target_02008ec0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/scene.h"

extern "C" {
extern BgLayer gSubBg3; /* the edited image is shown on it */
extern int gGraphicsEditTarget, gGraphicsEditFrame;
void FillTilemapRange(BgLayer *, unsigned short tile),
    /* (layer, x, y, palette, clear the tilemap first, flip x, flip y) */
    MapTileLayerToBg(GraphicsTileLayer *, int, int, int, int, int, int),
    LoadTileResourceAt(BgLayer *, int, GraphicsImageC *),
    DrawTiledWindow(BgLayer *, int x, int y, int width, int height, GraphicsImageC *frame),
    FillTileRect_02008ec0(BgLayer *, int x, int y, int width, int height, int tile);
}

/* GraphicsEditor.tilemaps: the screen behind an object shown on its
 * background, and the two window frames. */
#define TILEMAP_OBJECT_SCREEN 0
#define TILEMAP_CANVAS_FRAME 5
#define TILEMAP_BACKGROUND_FRAME 6
#define TILE_BLANK 0x1040 /* tile 0x40, palette 1 */
/* The 192 x 128 stage on the sub screen, in tiles, and the frame around it. */
#define STAGE_X 4
#define STAGE_Y 4
#define STAGE_FRAME_WIDTH 26
#define STAGE_FRAME_HEIGHT 18
#define PATTERN_SIZE 16 /* pixels; repeated 12 x 8 times on the stage */

/* Shows the edited image on the sub screen with a frame around it:
 * - a 16 x 16 pattern with the tiling button on: repeated over the stage;
 * - an object's frame: the game's background while backgroundShown is set,
 *   else sub BG3 is cleared (the object itself is a sprite);
 * - anything else: the current frame centred on the screen. For
 *   GRAPHICS_EDIT_OBJECT_PART the frame's inside is cleared to tile 0. */
extern "C" void ShowEditedImageOnSubScreen(GraphicsEditor *editor) {
    FillTilemapRange(&gSubBg0, TILE_BLANK);
    if (editor->subEdit || gGraphicsEditTarget != GRAPHICS_EDIT_OBJECT) {
        if (editor->subEdit && !editor->subEditLarge && editor->patternTiled) {
            for (int y = 0; y < 8; y++)
                for (int x = 0; x < 12; x++)
                    MapTileLayerToBg(&editor->subLayers[gGraphicsEditFrame],
                                     x * PATTERN_SIZE / 8 + STAGE_X, y * PATTERN_SIZE / 8 + STAGE_Y,
                                     0, (x == 0 && y == 0) ? 1 : 0, 0, 0);
            DrawTiledWindow(&gSubBg0, STAGE_X - 1, STAGE_Y - 1, STAGE_FRAME_WIDTH,
                            STAGE_FRAME_HEIGHT, &editor->tilemaps[TILEMAP_CANVAS_FRAME]);
        } else {
            int width = editor->canvasWidth, height = editor->canvasHeight;
            int x = (256 - width) / 8 / 2, y = (192 - height) / 8 / 2;
            int columns = width / 8 + 2, rows = height / 8 + 2;
            x--;
            y--;
            MapTileLayerToBg(&editor->subLayers[gGraphicsEditFrame], x + 1, y + 1, 0, 1, 0, 0);
            DrawTiledWindow(&gSubBg0, x, y, columns, rows, &editor->tilemaps[TILEMAP_CANVAS_FRAME]);
            if (gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT_PART)
                FillTileRect_02008ec0(&gSubBg0, x + 1, y + 1, columns - 2, rows - 2, 0);
        }
    } else {
        if (!editor->backgroundShown)
            FillTilemapRange(&gSubBg3, 0);
        else {
            MapTileLayerToBg(&editor->backgroundLayer, STAGE_X, STAGE_Y, 0, 1, 0, 0);
            LoadTileResourceAt(&gSubBg0, 0, &editor->tilemaps[TILEMAP_OBJECT_SCREEN]);
            DrawTiledWindow(&gSubBg0, STAGE_X - 1, STAGE_Y - 1, STAGE_FRAME_WIDTH,
                            STAGE_FRAME_HEIGHT, &editor->tilemaps[TILEMAP_BACKGROUND_FRAME]);
        }
    }
}
