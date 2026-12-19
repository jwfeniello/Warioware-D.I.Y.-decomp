/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawCenteredTextPanel ov004_021de738_usa_DrawCenteredTextPanel
#define GetBackgroundLayerIndex target_02009c9c
#define FillTilemapSequence target_02009770
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dTextCanvasInit target_0203734c
#define HandleTextColorModeTag target_0200b8a0
#define DrawOrientedTaggedText target_0200bf04
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define GetTextMaxLineWidth target_0200b738
#define CountTextLines target_0200b788
#define NNSi_G2dFontGetTextWidth target_0208a1cc
#define NNSi_G2dFontGetTextHeight target_0208a158
#define gBgLayers target_021a0ad0
#define gFont target_021a0a38
/* NAMES END */
#include "wwdiy/company.h"
#include "generated/text_direction.h"

extern "C" {
int GetBackgroundLayerIndex(int target);
void FillTilemapSequence(BgLayer *, int x, int y, unsigned short tile, int width, int height),
    NNS_G2dCharCanvasInitForBG(CharCanvas *, u8 *, int width, int height, int colorBits),
    NNS_G2dTextCanvasInit(TextCanvas *, CharCanvas *, void *font, int charSpacing,
                          int lineSpacing),
    HandleTextColorModeTag(unsigned short, TagCallbackInfo *),
    DrawOrientedTaggedText(TextCanvas *, int x, int y, int color, const char *, TagCallback,
                           void *),
    QueueCanvasToVramDmaCopy(CanvasSurface *, int target, int from, int to, int bytes);
int GetTextMaxLineWidth(void *, int, const char *), CountTextLines(void *, int, const char *),
    NNSi_G2dFontGetTextWidth(void *, int, const char *),
    NNSi_G2dFontGetTextHeight(void *, int, const char *);
}

/* The last six arguments, passed on the stack. */
struct PanelOptions {
    int palette;
    int fill; /* the colour the panel is cleared to */
    int charSpacing;
    int lineSpacing;
    int panel; /* index into CompanyLabels.panels */
    u8 tagged; /* the text has tags: measure it without them */
};
#define LINE_HEIGHT 12
#define TILE_BYTES 32

/* Draws a text centred in a width x height-tile panel: maps the panel's
 * tiles (from `tile` on) at (left, top) of the BG `target`, draws the text
 * into panels[options.panel] and queues it for VRAM. */
extern "C" void DrawCenteredTextPanel(CompanyLabels *labels, int target, int tile,
                                      const char *text, int left, int top, int width,
                                      int volatile height, PanelOptions volatile options) {
    CharCanvas chars;
    TextCanvas canvas;
    FillTilemapSequence(&gBgLayers[GetBackgroundLayerIndex(target)], left, top,
                        tile | (options.palette << 12), width, height);
    NNS_G2dCharCanvasInitForBG(&chars, labels->panels[options.panel].pixels, width, height, 4);
    NNS_G2dTextCanvasInit(&canvas, &chars, gFont, options.charSpacing, options.lineSpacing);
    chars.methods->clear(&chars, options.fill);
    int x, y;
    if (options.tagged) {
        x = (width * 8 - GetTextMaxLineWidth(canvas.font, canvas.horizontalSpacing, text)) / 2;
        int lines = CountTextLines(canvas.font, canvas.horizontalSpacing, text);
        y = (height * 8 - (lines * LINE_HEIGHT + (lines - 1) * options.lineSpacing)) / 2;
    } else {
        x = (width * 8 - NNSi_G2dFontGetTextWidth(canvas.font, canvas.horizontalSpacing, text)) / 2;
        y = (height * 8 - NNSi_G2dFontGetTextHeight(canvas.font, canvas.verticalSpacing, text)) /
                2 +
            1;
    }
    DrawOrientedTaggedText(&canvas, x, y, 1, text, HandleTextColorModeTag, 0);
    QueueCanvasToVramDmaCopy(&labels->panels[options.panel], target, 0, tile * TILE_BYTES,
                             width * height * TILE_BYTES);
}
