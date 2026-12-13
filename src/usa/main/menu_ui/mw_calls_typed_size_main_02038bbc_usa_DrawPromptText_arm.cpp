/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawPromptText main_02038bbc_usa_DrawPromptText
#define NNSi_G2dGetTextDirection target_02037360
#define CopyCanvasToVram target_01ff8724
#define gFont target_021a0a38
#define NNS_G2dTextCanvasInit target_0203734c
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define G2_GetBG2CharPtr target_0209127c
#define NNS_G2dCharCanvasInitForBG target_0208b098
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
/* NNSi_G2dGetTextDirection's result, returned in a register. */
struct Direction {
  signed char x, y;
};
extern "C" {
extern u8 gFont[];
void NNS_G2dTextCanvasInit(SceneTextCanvas *, SceneCharCanvas *, void *, int, int);
Direction NNSi_G2dGetTextDirection(const void *);
void NNSi_G2dTextCanvasDrawText(SceneTextCanvas *, int, int, int, int, const char *,
                                Direction);
void CopyCanvasToVram(CanvasSurface *, int, int);
u8 *G2_GetBG2CharPtr();
void NNS_G2dCharCanvasInitForBG(SceneCharCanvas *, u8 *, int, int, int);
}

/* Main BG2 characters this draws into: 32 x 3 characters from byte 0x6600. */
#define PROMPT_TEXT_VRAM 0x6600
/* VRAM target of CopyCanvasToVram: main engine, BG, BG2 (canvas.h). */
#define PROMPT_TEXT_TARGET (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2)

/* Draws one line of text centred at x 128, y 13 in colour 1 over the
 * image `background`: the image goes to main BG2 characters at
 * PROMPT_TEXT_VRAM, then the text is drawn into them (a 32 x 3-character
 * canvas, 4 bits per pixel). `scene` is not used. */
extern "C" void DrawPromptText(SceneBase *scene, CanvasSurface *background,
                               const char *text) {
  SceneCharCanvas characters;
  SceneTextCanvas canvas;
  CopyCanvasToVram(background, PROMPT_TEXT_TARGET, PROMPT_TEXT_VRAM);
  NNS_G2dCharCanvasInitForBG(&characters, G2_GetBG2CharPtr() + PROMPT_TEXT_VRAM, 32, 3,
                             MENU_CHAR_COLORMODE_16);
  NNS_G2dTextCanvasInit(&canvas, &characters, gFont, 0, 1);
  NNSi_G2dTextCanvasDrawText(&canvas, 128, 13, 1, MENU_TEXT_CENTERED, text,
                             NNSi_G2dGetTextDirection(canvas.font));
}
