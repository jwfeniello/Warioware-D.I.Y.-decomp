#include "wwdiy/menu_ui.h"
#include "wwdiy/save.h"

extern "C" {
/* Really the text colour for a case colour: 1 (dark) or 14 (light). */
int GetCaseTextColor(int color);
void SetEntryAnimation(MenuSprite *, int state, int offset);
}

/* CreationCase.sprites234: the characters of the package number, such as
 * G-WARI-0016-001. */
enum PackageNumberSprite {
    PACKAGE_KIND_LETTER = 0,
    PACKAGE_DASH_1 = 1,
    PACKAGE_CODE_FIRST = 2,        /* four letters */
    PACKAGE_CODE_LAST = 5,
    PACKAGE_DASH_2 = 6,
    PACKAGE_NUMBER_FIRST = 7,      /* four digits */
    PACKAGE_NUMBER_LAST = 10,
    PACKAGE_DASH_3 = 11,
    PACKAGE_COPIES_FIRST = 12,     /* three digits */
    PACKAGE_COPIES_LAST = 14
};
#define PACKAGE_MAX_COPIES 999
#define HEADER(bytes) ((CreationHeader *)(bytes))

#pragma always_inline on
static inline unsigned char *CodeOf(CreationHeader *header) { return header->code; }
/* The divisor for the first digit of a number shown by sprites first to last. */
static inline int PowerOfTen(int first, int last) {
    int power = 1;
    for (int i = first; i < last; i++)
        power *= 10;
    return power;
}

/* Shows a creation's package number on its case with the sprites the scene
 * gave it (null ones are skipped): the kind's letter (g, r or m), the
 * header's four-letter code, the shipping number plus 1 and how often it
 * was passed on. State 1 of each sprite is the dark version, for the case
 * colours that take dark text. */
extern "C" void DrawPackageNumber(CreationCase *box, int color, int kindLetter,
                                  unsigned char *header) {
    if (!box->sprites234[PACKAGE_KIND_LETTER])
        return;
    int dark = GetCaseTextColor(color) == 1;
    SetEntryAnimation(box->sprites234[PACKAGE_KIND_LETTER], dark, kindLetter - 'a');
    unsigned char *code = CodeOf(HEADER(header));
    if (code) {
        for (int i = PACKAGE_CODE_FIRST; i <= PACKAGE_CODE_LAST; i++) {
            int letterIndex = i - PACKAGE_CODE_FIRST;
            MenuSprite *sprite = box->sprites234[i];
            if (sprite) {
                int letter = code[letterIndex];
                if (letter)
                    SetEntryAnimation(sprite, dark, letter - 'a');
                else
                    SetEntryAnimation(sprite, dark, 0);
            }
        }
    }
    {
        unsigned number = HEADER(header)->number;
        int divisor = 1;
        for (int i = PACKAGE_NUMBER_FIRST; i < PACKAGE_NUMBER_LAST; i++)
            divisor *= 10;
        for (int i = PACKAGE_NUMBER_FIRST; i <= PACKAGE_NUMBER_LAST; i++) {
            MenuSprite *sprite = box->sprites234[i];
            if (sprite)
                SetEntryAnimation(sprite, dark, (number + 1) / divisor % 10);
            divisor /= 10;
        }
    }
    {
        int i;
        unsigned short copies = HEADER(header)->copies;
        if (copies > PACKAGE_MAX_COPIES)
            copies = PACKAGE_MAX_COPIES;
        int shown = copies;
        int divisor = PowerOfTen(PACKAGE_COPIES_FIRST, PACKAGE_COPIES_LAST);
        for (i = PACKAGE_COPIES_FIRST; i <= PACKAGE_COPIES_LAST; i++) {
            MenuSprite *sprite = box->sprites234[i];
            if (sprite)
                SetEntryAnimation(sprite, dark, shown / divisor % 10);
            divisor /= 10;
        }
    }
    if (box->sprites234[PACKAGE_DASH_1])
        SetEntryAnimation(box->sprites234[PACKAGE_DASH_1], dark, 0);
    if (box->sprites234[PACKAGE_DASH_2])
        SetEntryAnimation(box->sprites234[PACKAGE_DASH_2], dark, 0);
    if (box->sprites234[PACKAGE_DASH_3])
        SetEntryAnimation(box->sprites234[PACKAGE_DASH_3], dark, 0);
}
