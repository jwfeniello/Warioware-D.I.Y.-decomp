/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRankingNames ov002_021e8d14_usa_call_args
#define gFont target_021a0a38
#define GetRankingEntry target_021eb42c
#define QueueCanvasToVram target_01ff87cc
#define NNS_G2dTextCanvasInit target_0203734c
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define DrawRankingLine target_021e8dd8
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern u8 gFont[];
extern s32 gShopShelfPage;
extern s32 gShopEntryTab;
ShopRankEntry *GetRankingEntry(void *, s32, s32, s32);
void QueueCanvasToVram(CanvasSurface *, s32, s32);
void NNS_G2dTextCanvasInit(SceneTextCanvas *, SceneCharCanvas *, void *, s32, s32);
void NNS_G2dCharCanvasInitForBG(SceneCharCanvas *, void *, s32, s32, s32);
void DrawRankingLine(ShopScene *, SceneTextCanvas *, ShopRankEntry *, int);

#define RANKING_NAMES_WIDTH 23           /* tiles (image2688 is 23 x 17) */
#define RANKING_NAMES_HEIGHT 17

/* Draws the names of the 10 ranks of the sales ranking (gShopShelfPage,
 * gShopEntryTab) into image2688: clears it as a 23 x 17-character canvas
 * (colour mode 4) with gFont, draws each rank with func_ov002_021e8dd8 and
 * queues the image for VRAM target 23. */
void DrawRankingNames(ShopScene *scene) {
    s32 colorMode;
    SceneCharCanvas canvas;
    SceneTextCanvas text;
    s32 rank;

    colorMode = 4;
    NNS_G2dCharCanvasInitForBG(&canvas, scene->image2688.pixels, RANKING_NAMES_WIDTH, RANKING_NAMES_HEIGHT, colorMode);
    colorMode = 0;
    NNS_G2dTextCanvasInit(&text, &canvas, gFont, 0, colorMode);
    ((const MenuCharCanvasMethods *) canvas.methods)->clear(&canvas, 0);
    rank = 0;
    do {
        DrawRankingLine(scene, &text, GetRankingEntry(scene, gShopShelfPage, gShopEntryTab, rank), rank);
        rank += 1;
    } while (rank < SHOP_RANKS);
    QueueCanvasToVram(&scene->image2688, 0x17, 0x20);
}
