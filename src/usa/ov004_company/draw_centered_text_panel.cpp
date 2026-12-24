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

#define LINE_HEIGHT 12
#define TILE_BYTES 32

#pragma always_inline on
/* Clears a panel of width x height tiles and draws a text into its middle.
 * Without `tagged` the text is measured as it is; with it, its tags are left
 * out (lines of LINE_HEIGHT plus the spacing between them). */
static inline void DrawTextCentered(CanvasSurface *panel, unsigned width, unsigned height,
                                    const char *text, int fill, int charSpacing, int lineSpacing,
                                    u8 tagged) {
    TextCanvas canvas;
    CharCanvas chars;
    NNS_G2dCharCanvasInitForBG(&chars, panel->pixels, width, height, 4);
    NNS_G2dTextCanvasInit(&canvas, &chars, gFont, charSpacing, lineSpacing);
    chars.methods->clear(&chars, fill);
    int x, y;
    if (tagged) {
        x = ((int)width * 8 - GetTextMaxLineWidth(canvas.font, canvas.horizontalSpacing, text)) / 2;
        int lines = CountTextLines(canvas.font, canvas.horizontalSpacing, text);
        y = ((int)height * 8 - (lines * LINE_HEIGHT + (lines - 1) * lineSpacing)) / 2;
    } else {
        x = ((int)width * 8 -
             NNSi_G2dFontGetTextWidth(canvas.font, canvas.horizontalSpacing, text)) / 2;
        y = ((int)height * 8 -
             NNSi_G2dFontGetTextHeight(canvas.font, canvas.verticalSpacing, text)) / 2 + 1;
    }
    DrawOrientedTaggedText(&canvas, x, y, 1, text, HandleTextColorModeTag, 0);
}

/* Draws a text centred in a width x height-tile panel: maps the panel's
 * tiles (from `tile` on) at (left, top) of the BG `target`, draws the text
 * into panels[panel] on a `fill` background and queues it for VRAM. */
extern "C" void DrawCenteredTextPanel(CompanyLabels *labels, int target, int tile,
                                      const char *text, int left, int top, int width, int height,
                                      int palette, int fill, int charSpacing, int lineSpacing,
                                      int panel, u8 tagged) {
    FillTilemapSequence(&gBgLayers[GetBackgroundLayerIndex(target)], left, top,
                        tile | (palette << 12), width, height);
    DrawTextCentered(&labels->panels[panel], width, height, text, fill, charSpacing, lineSpacing,
                     tagged);
    QueueCanvasToVramDmaCopy(&labels->panels[panel], target, 0, tile * TILE_BYTES,
                             width * height * TILE_BYTES);
}
