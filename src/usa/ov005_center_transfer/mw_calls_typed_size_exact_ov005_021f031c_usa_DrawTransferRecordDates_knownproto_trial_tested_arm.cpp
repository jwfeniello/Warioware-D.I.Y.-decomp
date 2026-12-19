/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTransferRecordDates ov005_021f031c_usa_DrawTransferRecordDates_v0
#define SplitNumberIntoDigits target_021de7d4
#define CopyNumberSeparatorString target_021debb4
#define CopyTransferThreeCharCode target_021deb70
#define DrawSceneText_02201974 target_02201974
#define NNSi_G2dTextCanvasDrawString target_0208b5ac
#define NNSi_G2dGetTextDirection target_02037360
#define ReadTransferDateField target_021efdc0
#define DrawTransferTimeRemaining target_021f0680
#define QueueCanvasToVram target_01ff87cc
#define FindTransferTextLine target_021de820
/* NAMES END */
typedef unsigned char u8;

struct Direction {
    signed char x, y;
};

#include "generated/prompt_char_canvas.h"
extern "C" {
void SplitNumberIntoDigits(unsigned *, unsigned, unsigned), CopyNumberSeparatorString(char *),
    CopyTransferThreeCharCode(char *, unsigned),
    DrawSceneText_02201974(u8 *, const char *, int, int, int, int),
    NNSi_G2dTextCanvasDrawString(TextCanvas *, int, int, int, const char *, const char **,
                                 Direction),
    ReadTransferDateField(u8 *, int, int *, int *, int *, const char *),
    DrawTransferTimeRemaining(u8 *, const char *), QueueCanvasToVram(u8 *, int, int);
const char *FindTransferTextLine(const char *, int, int);
Direction NNSi_G2dGetTextDirection(void *);
}

extern "C" void DrawTransferRecordDates(u8 *s, int index, const char *entry, int detailed) {
    (*(CanvasMethods **)(s + 0x28c14))->clear((CharCanvas *)(s + 0x28c00), 0);
    if (detailed) {
        unsigned digits[2];
        char text[7];
        int leading = 1;
        SplitNumberIntoDigits(digits, 2, index);
        int j = 0;
        do {
            unsigned digit = digits[1 - j];
            if (!digit && leading)
                CopyNumberSeparatorString(text + j * 3);
            else {
                CopyTransferThreeCharCode(text + j * 3, digit);
                leading = 0;
            }
            ++j;
        } while (j < 2);
        text[6] = 0;
        DrawSceneText_02201974(s, text, 73, 80, 0, 1);
    }
    if (entry) {
        const char *line = FindTransferTextLine(entry, 221, 2);
        const char *rest = 0;
        int dx = detailed ? 19 : 0;
        int dy = detailed ? 3 : 0;
        NNSi_G2dTextCanvasDrawString((TextCanvas *)(s + 0x28c18), 82 + dx, 75 + dy, 1, line, &rest,
                                     NNSi_G2dGetTextDirection(*(void **)(s + 0x28c1c)));
        {
            const char *p = rest;
            for (int i = 0; i < 2 && p; i++) {
                int extra = detailed ? 2 : 0;
                int y = i * 12 + 96;
                NNSi_G2dTextCanvasDrawString((TextCanvas *)(s + 0x28c18), 18, y + extra - 1, 1, p,
                                             &rest,
                                             NNSi_G2dGetTextDirection(*(void **)(s + 0x28c1c)));
                p = rest;
            }
        }
    }
    if (entry) {
        int gap = detailed ? 35 : 30;
        int first = gap + (detailed ? 144 : 114);
        int fields[2];
        fields[0] = detailed ? 1 : 0;
        fields[1] = detailed ? 2 : 1;
        int x = first, y = 131;
        for (int i = 0; i < 2; i++) {
            int parts[2];
            ReadTransferDateField(s, fields[i], 0, parts + 1, parts, entry);
            for (int k = 0; k < 2; k++) {
                {
                    unsigned digits[2];
                    char text[7];
                    u8 leading = 1;
                    SplitNumberIntoDigits(digits, 2, parts[k]);
                    int j = 0;
                    do {
                        unsigned digit = digits[1 - j];
                        if (!digit && leading)
                            CopyNumberSeparatorString(text + j * 3);
                        else {
                            CopyTransferThreeCharCode(text + j * 3, digit);
                            leading = 0;
                        }
                        ++j;
                    } while (j < 2);
                    text[6] = 0;
                    DrawSceneText_02201974(s, text, x, y, 0, 1);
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
    if (detailed && entry)
        DrawTransferTimeRemaining(s, entry);
    else
        QueueCanvasToVram(s + 0x28bd8, 22, 32);
}
