#include "generated/overlay19_label_canvas.h"
#include "wwdiy/microgame_editor.h"
extern "C" const EditorButtonLayout gArtPlaybackButtonLayout[]; /* layout of artPlaybackButtons */

/* Main-screen BG 3 (wwdiy/canvas.h flags), at tile byte 32. */
#define LABELS_VRAM (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3)
#define COLOR_DIM 10 /* probably grey */
#define MSG_PLAYBACK_STYLES 0x1400a3 /* "Hold", "Play once", "Loop" (enum AnimationPlayback) */

/* Draws the labels of the three animation styles of the art playback
 * question ("Hold", "Play once", "Loop"; artPlaybackButtons[0]-[2]), dimmed,
 * into a cleared 28 x 20 tile canvas, centred at each button's layout
 * position moved by (-16, -37), and copies it to main-screen BG 3. */
extern "C" void DrawArtPlaybackLabels() {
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
        const char *text = GetMessageString(gMessageBank, MSG_PLAYBACK_STYLES + 0);
        DrawCenteredTaggedText(&canvas, gArtPlaybackButtonLayout[0].x - 16,
                               gArtPlaybackButtonLayout[0].y - 37, color, text, SkipTextTagCallback,
                               0);
    }
    {
        int color = COLOR_DIM;
        const char *text = GetMessageString(gMessageBank, MSG_PLAYBACK_STYLES + 1);
        DrawCenteredTaggedText(&canvas, gArtPlaybackButtonLayout[1].x - 16,
                               gArtPlaybackButtonLayout[1].y - 37, color, text, SkipTextTagCallback,
                               0);
    }
    {
        int color = COLOR_DIM;
        const char *text = GetMessageString(gMessageBank, MSG_PLAYBACK_STYLES + 2);
        DrawCenteredTaggedText(&canvas, gArtPlaybackButtonLayout[2].x - 16,
                               gArtPlaybackButtonLayout[2].y - 37, color, text, SkipTextTagCallback,
                               0);
    }
    CopyCanvasToVram(&surface, LABELS_VRAM, 32);
    FreeTextStringBuffer(&message);
    DestructImageBuffer(&surface);
}
