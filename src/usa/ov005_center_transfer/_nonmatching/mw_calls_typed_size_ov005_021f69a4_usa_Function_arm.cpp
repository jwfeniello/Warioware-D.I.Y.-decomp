/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowBioPage ov005_021f69a4_usa_Function
#define SetFooterButton target_0220185c
#define gMessageBank target_021a2760
#define SetSignalShown target_02201bec
#define GetMessageString target_0200c3cc
#define ShowHint target_021fc71c
#define HideFooterButtons target_0220193c
#define SetBoardScreen target_021fa784
#define DC_FlushRange target_02093e28
#define InitMainExtPaletteAddress target_0209205c
#define GX_LoadOBJExtPltt target_020920a4
#define GX_EndLoadOBJExtPltt target_02092110
#define CopyToVram target_020086d8
#define ClearVramBytes target_020084d0
#define NNSi_G2dGetTextDirection target_02037360
#define NNSi_G2dTextCanvasDrawString target_0208b5ac
#define QueueCanvasToVram target_01ff87cc
#define HideStoreSprites target_021f46a4
#define HideSelectionMarks target_02202574
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/center.h"
#include "wwdiy/center_exchange.h"
struct Two { u8 a; u8 b; };

extern "C" CenterWork *gCenterWork;
extern "C" u8 gMessageBank[];
extern "C" SceneCallback gCenterSteps[];

extern "C" void SetSignalShown(CenterScene *, int, int);
extern "C" void *GetMessageString(void *, unsigned int id);
extern "C" void ShowHint(CenterScene *, void *text, int);
extern "C" void HideFooterButtons(CenterScene *);
extern "C" void SetFooterButton(CenterScene *, int button, int enabled, int atOnce);
extern "C" void SetBoardScreen(CenterScene *, int);
extern "C" void DC_FlushRange(void *, unsigned int);
extern "C" void InitMainExtPaletteAddress(void);
extern "C" void GX_LoadOBJExtPltt(void *, unsigned int, unsigned int);
extern "C" void GX_EndLoadOBJExtPltt(void);
extern "C" void CopyToVram(int target, void *from, unsigned int to, unsigned int size);
extern "C" void ClearVramBytes(int target, unsigned int to, unsigned int size);
extern "C" unsigned int NNSi_G2dGetTextDirection(const void *);
extern "C" void NNSi_G2dTextCanvasDrawString(void *, int x, int y, int color, void *text, void **rest, Two);
extern "C" void QueueCanvasToVram(void *, int, int);
extern "C" void HideStoreSprites(CenterScene *);
extern "C" void HideSelectionMarks(CenterScene *);
extern "C" void SetControlVisibility(void *, int);

/* Page function: the Big Name Bio ("This is information on the person who
 * made this game. Neat, huh?", 0x070023). The first 0x11F4 bytes of
 * transferBuffer are the bio: the portrait, 8 rows of 7 tiles of 8 bits a
 * pixel, its palette at 0xE00 and the text at 0x1000, nine lines: three
 * beside the portrait and six below it. */
extern "C" void ShowBioPage(CenterScene *scene, int show, int first, int prepare)
{
    int entering;
    if (prepare != 0)
        return;
    entering = 0;
    if (show != 0 && first != 0)
        entering = 1;
    if (show != 0) {
        SetSignalShown(scene, 1, 1);
        ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x23)), 0);
        HideFooterButtons(scene);
        scene->footerCallbacks[CENTER_BUTTON_STORE_BACK].function = gCenterSteps[CENTER_STEP_PRESS_BIO_BACK].function;
        scene->footerCallbacks[CENTER_BUTTON_STORE_BACK].adjust = gCenterSteps[CENTER_STEP_PRESS_BIO_BACK].adjust;
        SetFooterButton(scene, CENTER_BUTTON_STORE_BACK, 1, 0);
        SetFooterButton(scene, CENTER_BUTTON_STORE_BACK, 1, 1);
        SetBoardScreen(scene, CENTER_LAYOUT_STORE_N2);
    }
    if (entering) {
        u8 *portrait = scene->transferBuffer;
        u8 *text = portrait + 0x1000;
        void *rest;
        int i, x, y;
        for (i = 0; i < 6; i++)
            text[0x1f3 - i] = 0;
        DC_FlushRange(portrait, 0x11f4);
        InitMainExtPaletteAddress();
        GX_LoadOBJExtPltt(portrait + 0xe00, 0, 0x200);
        GX_EndLoadOBJExtPltt();
        for (i = 0; i < 8; i++) {
            unsigned int to = (i << 9) + 0x13000;
            CopyToVram(0x18, portrait, to, 0x1c0);
            ClearVramBytes(0x18, to + 0x1c0, 0x40);
            portrait += 0x1c0;
        }
        CENTER_CANVAS_METHODS(&scene->text28BD8.charCanvas)->clear(&scene->text28BD8.charCanvas, 0);
        rest = 0;
        x = 0x5c;
        y = 0x23;
        for (i = 0; i < 9 && text != 0; i++) {
            unsigned int direction;
            Two directionBytes;
            if (i == 3)
                x = 0x20;
            direction = NNSi_G2dGetTextDirection(scene->text28BD8.textCanvas.font);
            directionBytes.a = (u8)direction;
            directionBytes.b = (u8)(direction >> 8);
            NNSi_G2dTextCanvasDrawString(&scene->text28BD8.textCanvas, x, y, 1, text, &rest, directionBytes);
            text = (u8 *)rest;
            y += 0xb;
        }
        QueueCanvasToVram(&scene->text28BD8, 0x16, 0x20);
        {
            /* the maker's name, as in the shelf's rows (DrawStoreRows) */
            u16 attributes = scene->bioText.attributes;
            unsigned int tile = (gCenterWork->store.item + 1) * 5 + 0x1c5;
            scene->bioText.attributes = (attributes & 0xfc00) | (tile & 0x3ff);
        }
        gScreens[SCREEN_MAIN].bgScroll[2][1] = -0x20;
        gScreens[SCREEN_MAIN].bgScroll[3][1] = 0;
    }
    if (show != 0) {
        HideStoreSprites(scene);
        HideSelectionMarks(scene);
        SetControlVisibility(&scene->bioList, 1);
    }
}
