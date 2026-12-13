/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawJobPartPreview ov015_021e1088_usa_Function
#define FillTilemapRange target_02008e20
#define GetSelectedJobPart target_021e1a48
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define IsGamePartPainted target_02030b08
#define GetSpriteTileOffsetForEngine target_020168f8
#define DrawTileGraphicToLayers target_020169b0
#define DrawTiledWindow target_0200910c
#define DrawScaledObjectFrame target_0202ce24
#define CopyBackgroundArea target_021e16e8
#define gSaveWriteRecord target_021cb850
/* NAMES END */
#include "wwdiy/job_editor.h"
typedef unsigned char u8;
typedef signed short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" {
void FillTilemapRange(BgLayer *layer, int value);
JobPart *GetSelectedJobPart(JobEditor *editor);
void InitCanvasSurface(CanvasSurface *canvas, int widthTiles, int heightTiles);
void FillCanvas(CanvasSurface *canvas, int color);
int IsGamePartPainted(u32 game, u32 part);
void GetSpriteTileOffsetForEngine(CanvasSurface **view);
void DrawTileGraphicToLayers(CanvasSurface **view, int x, int y, int c, int d, int e, int f);
void DrawTiledWindow(BgLayer *layer, int x, int y, int w, int h, u8 *tiles);
void DrawScaledObjectFrame(u32 game, CanvasSurface *canvas, s32 object, s32 animation, s32 frame,
                           int x, int y, int width, int height, int step);
void CopyBackgroundArea(JobEditor *editor, u32 game, CanvasSurface *canvas, int x, int y,
                                 int width, int height, int step);

/* GraphicsAppState.game: the game being worked on, read as a word. */
extern u32 gSaveWriteRecord;
extern u32 gJobSelectedPart;
}

/* The preview fills the 256 x 192 sub screen; the part is centred, in
 * tiles. */
#define SCREEN_WIDTH 0x100
#define SCREEN_HEIGHT 0xc0
#define CENTRE_X(part) (((SCREEN_WIDTH - (part)->width) / 2) / 8)
#define CENTRE_Y(part) (((SCREEN_HEIGHT - (part)->height) / 2) / 8)
/* Fill value of the preview layer (meaning of 0x5080 unknown). */
#define PREVIEW_FILL 0x5080

#define SHOW_PREVIEW()                                                        \
    GetSpriteTileOffsetForEngine(&editor->partCanvasView);                    \
    DrawTileGraphicToLayers(&editor->partCanvasView, CENTRE_X(part),          \
                    CENTRE_Y(part), 0, 1, 0, 0)

/* Draws the chosen part, centred on sub BG0 at full size: for a painted
 * part its frame (or background area) inside a border (partFrame); an
 * unpainted part shows as an empty canvas without border. */
extern "C" void DrawJobPartPreview(JobEditor *editor)
{
    BgLayer *layer = &gSubBg0;
    JobPart *part;
    FillTilemapRange(layer, 0);
    FillTilemapRange(layer, PREVIEW_FILL);
    part = GetSelectedJobPart(editor);
    InitCanvasSurface(&editor->partCanvas, part->width / 8, part->height / 8);
    FillCanvas(&editor->partCanvas, 0);
    u32 *game = &gSaveWriteRecord;
    int unpainted = IsGamePartPainted(*game, gJobSelectedPart) == 0;
    if (unpainted) {
        SHOW_PREVIEW();
        return;
    }
    {
        int x = CENTRE_X(part);
        int y = CENTRE_Y(part);
        DrawTiledWindow(layer, x - 1, y - 1, part->width / 8 + 2,
                        part->height / 8 + 2, editor->partFrame);
    }
    if (part->object >= 0)
        DrawScaledObjectFrame(*game, &editor->partCanvas, part->object, part->animation, part->frame,
                        part->x, part->y, part->width, part->height, 1);
    else
        CopyBackgroundArea(editor, *game, &editor->partCanvas, part->x, part->y,
                        part->width, part->height, 1);
    SHOW_PREVIEW();
}
