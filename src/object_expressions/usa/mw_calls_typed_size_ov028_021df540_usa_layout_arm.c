/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawComicPanel ov028_021df540_usa_layout
#define FillTilemapRange target_02008e20
#define GetComicPanel target_02032274
#define GetSpriteTileOffsetForEngine target_020168f8_a2
#define DrawTileGraphicToLayers target_020169b0_a7
#define FillCanvas target_01ff8398
#define DrawScaledTileMask target_01ff8f88
#define DrawTiledWindow target_0200910c
#define SetEntryAnimation target_02011960
#define InitPreviewDescriptor target_02016854
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/comic_player.h"

int GetComicPanel(unsigned char *comic, int panel);
void  GetSpriteTileOffsetForEngine(void *, int);
void  DrawTileGraphicToLayers(void *, int, int, int, unsigned char, int, int);
void FillCanvas(CanvasSurface *, int);
void DrawScaledTileMask(CanvasSurface *, int, int, int, int);
void FillTilemapRange(BgLayer *, unsigned short);
void DrawTiledWindow(BgLayer *, unsigned, unsigned, int, int, void *);
void SetEntryAnimation(void *, int, int);
void InitPreviewDescriptor(void *, CanvasSurface *, int, short);

/* Draws the current panel (page 1-4; the title page draws nothing): clears
 * main BG3 and BG0, shows the page number, clears the canvas and draws the
 * panel image into it scaled, puts the canvas on main BG3 through the
 * preview descriptor and draws its frame on main BG0. */
void DrawComicPanel(ComicPlayer *scene) {
    int panelImage;
    CanvasSurface *canvas;

    if (scene->page >= 1) {
        FillTilemapRange(&gMainBg3, 0U);
        FillTilemapRange(gBgLayers, 0U);
        SetEntryAnimation(&scene->pageNumber, 0, scene->page - 1);
        FillCanvas(&scene->canvas, 0);
        panelImage = GetComicPanel(scene->comic, scene->page - 1);
        DrawScaledTileMask(&scene->canvas, panelImage, 0xE, 1, 1);
        InitPreviewDescriptor(&scene->preview, &scene->canvas, 0x17, 2);
        canvas = &scene->canvas;
        scene->preview.canvas = canvas;
        GetSpriteTileOffsetForEngine(&scene->preview, (int) canvas);
        DrawTileGraphicToLayers(&scene->preview, 4, 4, 0, 1, 0, 0);
        DrawTiledWindow(gBgLayers, 3U, 3U, 0x1A, 0x12, scene->frameTilemap);
    }
}
