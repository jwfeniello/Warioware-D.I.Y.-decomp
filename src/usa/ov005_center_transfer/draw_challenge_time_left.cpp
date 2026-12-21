#include "wwdiy/center.h"
struct Positions {
    int x[3];
};
extern "C" {
extern const Positions gCenterTimeLeftX; /* {33, 84, 159} */
void MemClear(void *, int),
    GetChallengeTimeLeft(CenterScene *, int *days, int *hours, int *minutes, const char *),
    FormatNumberText(char *, unsigned size, unsigned number, unsigned digits, int, int),
    DrawBoardText(CenterScene *, const char *, int x, int y, int align, int color),
    QueueCanvasToVram(void *, int, int);
}

/* Draws the time left for entering the design challenge: days, hours and
 * minutes at their places on the sheet. */
extern "C" void
DrawChallengeTimeLeft(CenterScene *scene, const char *text) {
    CENTER_CANVAS_METHODS(&scene->text28BD8.charCanvas)
        ->clearArea(&scene->text28BD8.charCanvas, 0, 0, 56, 256, 16);
    if (text) {
        int values[3];
        MemClear(values, sizeof(values));
        GetChallengeTimeLeft(scene, values, values + 1, values + 2, text);
        Positions pos = gCenterTimeLeftX;
        for (int i = 0; i < 3; i++) {
            char number[7];
            FormatNumberText(number, sizeof(number), values[i], 2, 1, 0);
            DrawBoardText(scene, number, pos.x[i], 59, 0, 1);
        }
    }
    QueueCanvasToVram(&scene->text28BD8, 22, 32);
}
