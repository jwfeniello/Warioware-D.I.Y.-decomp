/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupHelpTextLayer main_02016fe4_usa_operand_order
#define GetBackgroundMapAddress target_02009d54
#define gHelpTextTopRow target_020c08e8
#define gHelpTextTopRowGuard target_021a2b30
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dMapScrToCharText target_0208b14c
#define MIi_CpuClearFast target_02095568
#define GetGraphicsTileBase target_02008ac0
#define GetBackgroundLayerIndex target_02009c9c
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/scene.h"

/* NNSG2dCharCanvas's methods (SceneCharCanvas.methods). */
typedef struct CharCanvasMethods {
    void (*drawGlyph)(void);
    void (*clear)(SceneCharCanvas *canvas, int color);
} CharCanvasMethods;

void NNS_G2dCharCanvasInitForBG(SceneCharCanvas *canvas, void *characters, int width,
                                int height, int colorMode);
void NNS_G2dMapScrToCharText(void *screen, int width, int height, int left, int top,
                             int screenWidth, int firstCharacter, int palette);
void MIi_CpuClearFast(unsigned int value, void *destination, int size);
int GetGraphicsTileBase(unsigned int target);
int GetBackgroundLayerIndex(unsigned int target);
void *GetBackgroundMapAddress(unsigned int target);

/* A function-local static of the retail code, with its guard bit: the
 * first call's `topRow` is kept for every later call. */
extern int gHelpTextTopRow;
extern int gHelpTextTopRowGuard;

/* The BG map: 64 x 32 tiles of 2 bytes. */
#define HELP_MAP_WIDTH 64
#define HELP_MAP_BYTES 0x1000
#define CHAR_COLORMODE_16 4          /* NNS_G2D_CHARA_COLORMODE_16 */
#define HELP_TEXT_PALETTE 13

/* Sets up a help text line on the BG `target`: hides the BG's tilemap
 * copy (BgLayer.visible = 0), makes a 64 x heightTiles character canvas
 * at character `firstTile` of the BG, clears the BG's map and maps the
 * canvas's characters into it at row `topRow` (palette 13), sets up the
 * text canvas with `font` (2 pixels between characters), clears the
 * canvas to colour 1, and starts with no scroll and the pen at x 256
 * (the right edge of the screen). */
void SetupHelpTextLayer(SceneHelpText *help, unsigned int target, int firstTile,
                               const void *font, int heightTiles, int topRow) {
    const void *helpFont;
    SceneCharCanvas *canvas;

    help->target = target;
    help->font = font;
    /* gBgLayers[index].visible = 0: indexing the array puts the field
     * offset into the address constant instead of the store. */
    ((BgLayer *)(GetBackgroundLayerIndex(help->target) * sizeof(BgLayer) + (int)gBgLayers))
        ->visible = 0;
    help->heightTiles = heightTiles;
    if (!(gHelpTextTopRowGuard & 1)) {
        gHelpTextTopRow = topRow;
        gHelpTextTopRowGuard |= 1;
    }
    NNS_G2dCharCanvasInitForBG(&help->charCanvas,
                               (void *)(GetGraphicsTileBase(help->target) + (firstTile << 5)),
                               HELP_MAP_WIDTH, help->heightTiles, CHAR_COLORMODE_16);
    MIi_CpuClearFast(0, GetBackgroundMapAddress(help->target), HELP_MAP_BYTES);
    NNS_G2dMapScrToCharText(GetBackgroundMapAddress(help->target), HELP_MAP_WIDTH,
                            help->heightTiles, 0, gHelpTextTopRow, HELP_MAP_WIDTH, firstTile,
                            HELP_TEXT_PALETTE);
    helpFont = help->font;
    canvas = &help->charCanvas;
    help->textCanvas.canvas = canvas;
    help->textCanvas.font = helpFont;
    help->textCanvas.horizontalSpacing = 2;
    help->textCanvas.verticalSpacing = 0;
    ((const CharCanvasMethods *)help->charCanvas.methods)->clear(canvas, 1);
    help->scroll = 0;
    help->penX = 0x100;
}
