/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadChallengeDate ov005_021efdc0_usa_ReadTransferDateField
#define FindTextLine target_021de820
#define GetUtf8SequenceLength target_020011ec
#define ParseDateText target_021de888
/* NAMES END */
#include "wwdiy/center.h"
extern "C" {
const char *FindTextLine(const char *text, int length, int line);
int GetUtf8SequenceLength(const char *);
void ParseDateText(int *year, int *month, int *day, const char *text);
}
/* The first comma in a challenge's text, 0 without one. */
static inline const char *findComma(const char *p) {
    if (!p)
        return 0;
    const char *end = p + CENTER_THEME_TEXT;
    for (;;) {
        if (p >= end || !*p)
            break;
        if (*p == ',')
            return p;
        p += GetUtf8SequenceLength(p);
    }
    return 0;
}

/* Reads one of the four dates at the head of a design challenge's text: two
 * lines of two dates each, separated by a comma. Date 0 is the first day
 * for entries and 1 the last one; 2 and 3 are on the second line (the store
 * shows 2 as the day of the results, probably). */
extern "C" void ReadChallengeDate(CenterScene *scene, int field, int *year, int *month,
                                      int *day, const char *text) {
    int line = 0, second = 0;
    switch (field) {
    case 0:
        break;
    case 1:
        second = 1;
        break;
    case 2:
        line = 1;
        break;
    case 3:
        second = line = 1;
        break;
    }
    text = FindTextLine(text, CENTER_THEME_TEXT, line);
    if (second) {
        text = findComma(text);
        if (text)
            ++text;
    }
    ParseDateText(year, month, day, text);
}
