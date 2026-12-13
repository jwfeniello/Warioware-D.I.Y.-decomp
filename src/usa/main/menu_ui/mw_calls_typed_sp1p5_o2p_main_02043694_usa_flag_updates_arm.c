/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMessageWindow main_02043694_usa_flag_updates
#define LoadScreenTilemap target_02009380
#define InitCanvasSurface target_01ff82f0
#define ReleaseImageBuffer target_01ff8364
#define QueueCanvasToVram target_01ff87cc
#define LoadTwoResources target_0200136c
#define LoadCharacterGraphicsFile target_020088e0
#define ReleaseTileBuffer target_02008dec
#define NNS_G2dTextCanvasInit target_0203734c
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define gFont target_021a0a38
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

/* The window's files: a resource pair, the frame tilemap (normal and
 * wide) and the BG characters. */
extern s32 target_020c21b0;
extern s32 target_020c21bc;
extern s32 target_020c21d0;
extern s32 target_020c21e4;
void InitCanvasSurface(void *, s32, u32);
void ReleaseImageBuffer(void *);
void QueueCanvasToVram(void *, s32, s32);
void LoadTwoResources(s32 *);
void LoadCharacterGraphicsFile(s32, s32 *, s32, s32);
void ReleaseTileBuffer(void *);
void LoadScreenTilemap(void *, s32 *, s32, s32);
void NNS_G2dTextCanvasInit(SceneTextCanvas *, SceneCharCanvas *, void *, s32, s32);
void NNS_G2dCharCanvasInitForBG(SceneCharCanvas *, void *, s32, s32, s32);

/* Loads the message window: its frame tilemap (wide or not), the BG
 * characters on sub BG2, a canvas of 23 (or 30) x 3 tiles with its text
 * canvas in gFont, and sends the empty canvas to VRAM. Clears the delay
 * and the width and sets the window open. */
void LoadMessageWindow(MessageWindow *window) {
    s32 columns;

    ReleaseImageBuffer(&window->image);
    ReleaseTileBuffer(&window->tilemap);
    LoadTwoResources(&target_020c21b0);
    if (window->wide == 0) {
        LoadScreenTilemap(&window->tilemap, &target_020c21bc, 0, 0);
    } else {
        LoadScreenTilemap(&window->tilemap, &target_020c21d0, 0, 0);
    }
    window->delay = 0;
    window->width = 0;
    columns = MESSAGE_WINDOW_COLUMNS;
    /* stopped (bit 0) off, open (bit 1) on, as byte operations. */
    {window->flags &= ~1;window->flags = window->flags | 2;}
    if (window->wide != 0) {
        columns = MESSAGE_WINDOW_WIDE_COLUMNS;
    }
    InitCanvasSurface(&window->image, columns, MESSAGE_WINDOW_ROWS);
    LoadCharacterGraphicsFile(MESSAGE_WINDOW_TARGET, &target_020c21e4, 0, 0);
    NNS_G2dCharCanvasInitForBG(&window->charCanvas, window->image.pixels, columns, MESSAGE_WINDOW_ROWS, MENU_CHAR_COLORMODE_16);
    NNS_G2dTextCanvasInit(&window->textCanvas, &window->charCanvas, gFont, 0, 4);
    QueueCanvasToVram(&window->image, MESSAGE_WINDOW_TARGET, MESSAGE_WINDOW_VRAM);
}
