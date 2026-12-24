#include "wwdiy/center.h"
#include "wwdiy/center_exchange.h"

/* NNSiG2dTextDirection, returned and passed by value. */
struct Direction {
    signed char x, y;
};

/* The page's routines as the member functions of the scene that they are; its
 * control base (at 0x38) is what the callbacks are called on. */
struct CenterBase {
    unsigned char data[0x38];
};
struct CenterControl {
    int entry;
};
struct CenterSteps : CenterBase, CenterControl {
    void PressBioBack();
};
typedef void (CenterSteps::*PageStep)();

extern "C" {
extern CenterWork *gCenterWork;
extern u8 gMessageBank[];
void SetSignalShown(CenterScene *, int, int);
void *GetMessageString(void *, int id);
void ShowHint(CenterScene *, void *text, int);
void HideFooterButtons(CenterScene *);
void SetFooterButton(CenterScene *, int button, int enabled, int atOnce);
void SetBoardScreen(CenterScene *, int);
void DC_FlushRange(void *, unsigned long);
void GX_BeginLoadOBJExtPltt(void);
void GX_LoadOBJExtPltt(void *, unsigned long to, unsigned long size);
void GX_EndLoadOBJExtPltt(void);
void CopyToVram(int target, void *from, int to, int size);
void ClearVramBytes(int target, int to, int size);
Direction NNSi_G2dGetTextDirection(const void *font);
void NNSi_G2dTextCanvasDrawString(void *, int x, int y, int color, const char *text, const char **rest, Direction);
void QueueCanvasToVram(void *, int, int);
void HideStoreSprites(CenterScene *);
void HideSelectionMarks(CenterScene *);
void SetControlVisibility(void *, int);
}

/* CodeWarrior keeps the member-pointer literals of a source file in one table
 * (gCenterSteps); this page's is entry 173. The array stands for the other
 * functions' literals. */
#pragma always_inline on
static int sOtherLiterals1[173][2] = {1};
static int (*OtherLiterals1())[2] { return sOtherLiterals1; }
static inline PageStep PressBioBackStep() { return &CenterSteps::PressBioBack; }
#define PAGE_STEP(field) (*(PageStep *)&(field))

/* MenuSprite.attributes as bit fields. */
struct SpriteTileBits {
    unsigned short tile : 10, high : 6;
};
static inline void SetSpriteTile(MenuSprite *sprite, int tile) {
    ((SpriteTileBits *)&sprite->attributes)->tile = tile;
}

/* The bio as it is downloaded. */
#define BIO_SIZE 0x11F4
#define BIO_PALETTE 0xE00
#define BIO_TEXT 0x1000
#define BIO_TEXT_SIZE (BIO_SIZE - BIO_TEXT)
#define BIO_LINES 9
#define BIO_LINES_BESIDE 3 /* the lines beside the portrait */
#define PORTRAIT_ROWS 8
#define PORTRAIT_ROW_SIZE (7 * 64)
#define VRAM_ROW_SIZE (8 * 64)
#define PORTRAIT_VRAM 0x13000
#define PORTRAIT_TARGET 0x18
#define NAME_TILES 5
#define NAME_FIRST_TILE 0x1C5

/* Page function: the Big Name Bio ("This is information on the person who
 * made this game. Neat, huh?", 0x070023). The first 0x11F4 bytes of
 * transferBuffer are the bio: the portrait, 8 rows of 7 tiles of 8 bits a
 * pixel, its palette at 0xE00 and the text at 0x1000, nine lines: three
 * beside the portrait and six below it. */
extern "C" void ShowBioPage(CenterScene *scene, int show, int first, int prepare) {
    if (prepare != 0)
        return;
    bool entering = show && first;
    if (show) {
        SetSignalShown(scene, 1, 1);
        ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x23)), 0);
        HideFooterButtons(scene);
        PAGE_STEP(scene->footerCallbacks[CENTER_BUTTON_STORE_BACK]) = PressBioBackStep();
        SetFooterButton(scene, CENTER_BUTTON_STORE_BACK, 1, 0);
        SetFooterButton(scene, CENTER_BUTTON_STORE_BACK, 1, 1);
        SetBoardScreen(scene, CENTER_LAYOUT_STORE_N2);
    }
    if (entering) {
        int row;
        int to;
        u8 *portrait = scene->transferBuffer;
        const char *text = (const char *)scene->transferBuffer + BIO_TEXT;
        for (int i = 0; i < 6; i++)
            ((char *)text)[BIO_TEXT_SIZE - 1 - i] = 0;
        DC_FlushRange(portrait, BIO_SIZE);
        GX_BeginLoadOBJExtPltt();
        GX_LoadOBJExtPltt(portrait + BIO_PALETTE, 0, 0x200);
        GX_EndLoadOBJExtPltt();
        for (row = 0; row < PORTRAIT_ROWS; row++) {
            to = PORTRAIT_VRAM + row * VRAM_ROW_SIZE;
            CopyToVram(PORTRAIT_TARGET, portrait, to, PORTRAIT_ROW_SIZE);
            ClearVramBytes(PORTRAIT_TARGET, to + PORTRAIT_ROW_SIZE, VRAM_ROW_SIZE - PORTRAIT_ROW_SIZE);
            portrait += PORTRAIT_ROW_SIZE;
        }

        CENTER_CANVAS_METHODS(&scene->text28BD8.charCanvas)->clear(&scene->text28BD8.charCanvas, 0);
        const char *rest = 0;
        int x = 92;
        int y = 35;
        for (int line = 0; line < BIO_LINES && text != 0; line++, y += 11) {
            if (line == BIO_LINES_BESIDE)
                x = 32;
            NNSi_G2dTextCanvasDrawString(&scene->text28BD8.textCanvas, x, y, 1, text, &rest,
                                         NNSi_G2dGetTextDirection(scene->text28BD8.textCanvas.font));
            text = rest;
        }
        QueueCanvasToVram(&scene->text28BD8, 0x16, 0x20);
        /* the maker's name, as in the shelf's rows (DrawStoreRows) */
        SetSpriteTile(&scene->bioText, (gCenterWork->store.item + 1) * NAME_TILES + NAME_FIRST_TILE);
        gScreens[SCREEN_MAIN].bgScroll[2][1] = -32;
        gScreens[SCREEN_MAIN].bgScroll[3][1] = 0;
    }
    if (show) {
        HideStoreSprites(scene);
        HideSelectionMarks(scene);
        SetControlVisibility(&scene->bioList, 1);
    }
}
