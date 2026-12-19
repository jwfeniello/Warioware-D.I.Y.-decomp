/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMenuLabels_021f6f14 ov019_021f6f14_usa_DrawMenuLabels_v0
#define gArtPlaybackButtonLayout target_0220ce70
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define DrawCenteredTaggedText target_0200bea0
#define SkipTextControlCode target_0200ba60
#define ConstructImageBuffer target_01ff81c4
#define InitTextStringBuffer target_0200c034
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dTextCanvasInit target_0203734c
#define CopyCanvasToVram target_01ff8724
#define FreeTextStringBuffer target_0200c05c
#define DestructImageBuffer target_01ff81fc
/* NAMES END */
#include "generated/overlay19_label_canvas.h"
#include "wwdiy/microgame_editor.h"
extern "C" const EditorButtonLayout gArtPlaybackButtonLayout[]; /* layout of artPlaybackButtons */

/* Main-screen BG 3 (wwdiy/canvas.h flags), at tile byte 32. */
#define LABELS_VRAM (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3)
#define COLOR_DIM 10 /* probably grey */

/* Draws the labels of the first three artPlaybackButtons buttons (messages
 * 0x1400a3-0x1400a5, color 10) into a cleared 28 x 20 tile canvas, centred
 * at each button's layout position moved by (-16, -37), and copies it to
 * main-screen BG 3. */
extern "C" void DrawMenuLabels_021f6f14() {
    LabelMessage message;
    LabelSurface surface;
    CharCanvas chars;
    TextCanvas canvas;
    ConstructImageBuffer(&surface);
    InitTextStringBuffer(&message);
    InitCanvasSurface(&surface, 28, 20);
    FillCanvas(&surface, 0);
    NNS_G2dCharCanvasInitForBG(&chars, surface.pixels, 28, 20, 4);
    NNS_G2dTextCanvasInit(&canvas, &chars, target_021a0a50, 0, 6);
    {
        int color = COLOR_DIM;
        const char *text = GetMessageString(gMessageBank, 0x1400a3 + 0);
        DrawCenteredTaggedText(&canvas, gArtPlaybackButtonLayout[0].x - 16,
                               gArtPlaybackButtonLayout[0].y - 37, color, text, SkipTextControlCode,
                               0);
    }
    {
        int color = COLOR_DIM;
        const char *text = GetMessageString(gMessageBank, 0x1400a3 + 1);
        DrawCenteredTaggedText(&canvas, gArtPlaybackButtonLayout[1].x - 16,
                               gArtPlaybackButtonLayout[1].y - 37, color, text, SkipTextControlCode,
                               0);
    }
    {
        int color = COLOR_DIM;
        const char *text = GetMessageString(gMessageBank, 0x1400a3 + 2);
        DrawCenteredTaggedText(&canvas, gArtPlaybackButtonLayout[2].x - 16,
                               gArtPlaybackButtonLayout[2].y - 37, color, text, SkipTextControlCode,
                               0);
    }
    CopyCanvasToVram(&surface, LABELS_VRAM, 32);
    FreeTextStringBuffer(&message);
    DestructImageBuffer(&surface);
}
