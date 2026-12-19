/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCenteredTextPanel ov004_021de738_usa_DrawCenteredTextPanel
#define GetTextMaxLineWidth target_0200b738
#define CountTextLines target_0200b788
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define FillTilemapSequence target_02009770
#define gBgLayers target_021a0ad0
#define GetBackgroundLayerIndex target_02009c9c
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dTextCanvasInit target_0203734c
#define gFont target_021a0a38
#define NNSi_G2dFontGetTextWidth target_0208a1cc
#define NNSi_G2dFontGetTextHeight target_0208a158
#define DrawOrientedTaggedText target_0200bf04
#define HandleTextColorModeTag target_0200b8a0
/* NAMES END */
#include "generated/overlay4_label_canvas.h"
extern "C" {
int GetTextMaxLineWidth(void *, int, const char *), CountTextLines(void *, int, const char *);
void QueueCanvasToVramDmaCopy(u8 *, int, int, int, int);
}

struct PanelOptions {
    int palette;
    int fill;
    int charSpacing;
    int lineSpacing;
    int slot;
    u8 tagged;
};

extern "C" void DrawCenteredTextPanel(u8 *scene, int bank, int tile, const char *text, int left,
                                      int top, int width, int volatile height,
                                      PanelOptions volatile options) {
    CharCanvas chars;
    TextCanvas canvas;
    FillTilemapSequence(gBgLayers + 20 * GetBackgroundLayerIndex(bank), left, top,
                        tile | (options.palette << 12), width, height);
    NNS_G2dCharCanvasInitForBG(&chars, *(u8 **)(scene + 4 + options.slot * 40), width, height, 4);
    NNS_G2dTextCanvasInit(&canvas, &chars, gFont, options.charSpacing, options.lineSpacing);
    chars.methods->clear(&chars, options.fill);
    int x, y;
    if (options.tagged) {
        x = (width * 8 - GetTextMaxLineWidth(canvas.font, canvas.horizontalSpacing, text)) / 2;
        int lines = CountTextLines(canvas.font, canvas.horizontalSpacing, text);
        y = (height * 8 - (lines * 12 + (lines - 1) * options.lineSpacing)) / 2;
    } else {
        x = (width * 8 - NNSi_G2dFontGetTextWidth(canvas.font, canvas.horizontalSpacing, text)) / 2;
        y = (height * 8 - NNSi_G2dFontGetTextHeight(canvas.font, canvas.verticalSpacing, text)) /
                2 +
            1;
    }
    DrawOrientedTaggedText(&canvas, x, y, 1, text, HandleTextColorModeTag, 0);
    QueueCanvasToVramDmaCopy(scene + options.slot * 40, bank, 0, tile * 32, width * height * 32);
}