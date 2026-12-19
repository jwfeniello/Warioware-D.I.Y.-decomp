/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawChallengeTheme ov005_021f031c_usa_DrawTransferRecordDates_v0
#define CopyWideDigit target_021deb70
#define ReadChallengeDate target_021efdc0
#define SplitNumberIntoDigits target_021de7d4
#define CopyWideSpace target_021debb4
#define DrawBoardText target_02201974
#define NNSi_G2dTextCanvasDrawString target_0208b5ac
#define NNSi_G2dGetTextDirection target_02037360
#define DrawChallengeTimeLeft target_021f0680
#define QueueCanvasToVram target_01ff87cc
#define FindTextLine target_021de820
/* NAMES END */
#include "wwdiy/center.h"
struct Direction {
    signed char x, y;
};
/* Fields of ReadChallengeDate */
enum { ENTRY_START = 0, ENTRY_END = 1, RESULT_DATE = 2 };
extern "C" {
void SplitNumberIntoDigits(unsigned *, unsigned count, unsigned number), CopyWideSpace(char *),
    CopyWideDigit(char *, unsigned digit),
    DrawBoardText(CenterScene *, const char *, int x, int y, int align, int color),
    NNSi_G2dTextCanvasDrawString(SceneTextCanvas *, int x, int y, int color, const char *,
                                 const char **rest, Direction),
    ReadChallengeDate(CenterScene *, int field, int *year, int *month, int *day, const char *),
    DrawChallengeTimeLeft(CenterScene *, const char *), QueueCanvasToVram(void *, int, int);
const char *FindTextLine(const char *, int, int);
Direction NNSi_G2dGetTextDirection(const void *);
}

/* Draws a design challenge's text: its three lines of theme and the dates.
 * `detailed` is the challenge's own page, which adds the theme's number, the
 * result's date and the time left; without it the text is the small sheet
 * about a past theme in the store. Digits are drawn as three-byte wide
 * characters (CopyWideDigit), leading zeros as spaces. */
extern "C" void DrawChallengeTheme(CenterScene *scene, int theme, const char *text, int detailed) {
    CENTER_CANVAS_METHODS(&scene->text28BD8.charCanvas)->clear(&scene->text28BD8.charCanvas, 0);
    if (detailed) {
        unsigned digits[2];
        char number[7];
        int leading = 1;
        SplitNumberIntoDigits(digits, 2, theme);
        int j = 0;
        do {
            unsigned digit = digits[1 - j];
            if (!digit && leading)
                CopyWideSpace(number + j * 3);
            else {
                CopyWideDigit(number + j * 3, digit);
                leading = 0;
            }
            ++j;
        } while (j < 2);
        number[6] = 0;
        DrawBoardText(scene, number, 73, 80, 0, 1);
    }
    if (text) {
        const char *line = FindTextLine(text, CENTER_THEME_TEXT, 2);
        const char *rest = 0;
        int dx = detailed ? 19 : 0;
        int dy = detailed ? 3 : 0;
        NNSi_G2dTextCanvasDrawString(&scene->text28BD8.textCanvas, 82 + dx, 75 + dy, 1, line, &rest,
                                     NNSi_G2dGetTextDirection(scene->text28BD8.textCanvas.font));
        {
            const char *p = rest;
            for (int i = 0; i < 2 && p; i++) {
                int extra = detailed ? 2 : 0;
                int y = i * 12 + 96;
                NNSi_G2dTextCanvasDrawString(&scene->text28BD8.textCanvas, 18, y + extra - 1, 1, p,
                                             &rest,
                                             NNSi_G2dGetTextDirection(scene->text28BD8.textCanvas.font));
                p = rest;
            }
        }
    }
    if (text) {
        /* Two dates, month and day, right to left. */
        int gap = detailed ? 35 : 30;
        int first = gap + (detailed ? 144 : 114);
        int fields[2];
        fields[0] = detailed ? ENTRY_END : ENTRY_START;
        fields[1] = detailed ? RESULT_DATE : ENTRY_END;
        int x = first, y = 131;
        for (int i = 0; i < 2; i++) {
            int parts[2]; /* day, month */
            ReadChallengeDate(scene, fields[i], 0, parts + 1, parts, text);
            for (int k = 0; k < 2; k++) {
                {
                    unsigned digits[2];
                    char number[7];
                    u8 leading = 1;
                    SplitNumberIntoDigits(digits, 2, parts[k]);
                    int j = 0;
                    do {
                        unsigned digit = digits[1 - j];
                        if (!digit && leading)
                            CopyWideSpace(number + j * 3);
                        else {
                            CopyWideDigit(number + j * 3, digit);
                            leading = 0;
                        }
                        ++j;
                    } while (j < 2);
                    number[6] = 0;
                    DrawBoardText(scene, number, x, y, 0, 1);
                }
                x -= gap;
            }
            if (detailed) {
                y = 147;
                x = gap + 168;
            } else
                x = first + 67;
        }
    }
    if (detailed && text)
        DrawChallengeTimeLeft(scene, text);
    else
        QueueCanvasToVram(&scene->text28BD8, 22, 32);
}
