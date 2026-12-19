/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawThemeTitle ov005_021f5970_usa_DrawSceneText
#define gMessageBank target_021a2760
#define NNSi_G2dGetTextDirection target_02037360
#define NNSi_G2dTextCanvasDrawString target_0208b5ac
#define QueueCanvasToVram target_01ff87cc
#define GetMessageString target_0200c3cc
#define FindTextLine target_021de820
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/center.h"
struct Direction {
    signed char x, y;
};
extern "C" {
extern u8 gMessageBank[];
extern CenterWork *gCenterWork;
Direction NNSi_G2dGetTextDirection(const void *);
void NNSi_G2dTextCanvasDrawString(SceneTextCanvas *, int x, int y, int color, const char *, int, Direction);
void QueueCanvasToVram(void *, int, int);
const char *GetMessageString(u8 *, int), *FindTextLine(char *, int length, int line);
}

/* Draws the chosen theme's text (the third line of its text file) over the
 * theme shelf, or "???" (0x0700ae) when there is none. */
extern "C" void DrawThemeTitle(CenterScene *scene) {
    const char *text = GetMessageString(gMessageBank, CENTER_MESSAGE(0xAE));
    CenterWork *work = gCenterWork;
    if (work->store.themeCount) {
        int theme = work->store.theme;
        text = FindTextLine(work->store.themeTexts[theme], CENTER_THEME_TEXT, 2);
    }
    CENTER_CANVAS_METHODS(&scene->text28C78.charCanvas)->clear(&scene->text28C78.charCanvas, 2);

    if (text)
        NNSi_G2dTextCanvasDrawString(&scene->text28C78.textCanvas, 0, 3, 1, text, 0,
                                     NNSi_G2dGetTextDirection(scene->text28C78.textCanvas.font));
    QueueCanvasToVram(&scene->text28C78, 20, 0x7800);
    gBgLayers[0].visible = 1;
}
