/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferRecordDigits_021f57c4 ov005_021f57c4_usa_UpdateTransferRecordDigits
#define ParseTransferDate target_021de888
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define SplitNumberIntoDigits target_021de7d4
/* NAMES END */
typedef unsigned char u8;

struct Widget {
    u8 base[200], animation[168];
};

typedef Widget DigitGrid[2][2][2];
extern "C" {
extern u8 *target_021a2b90;
void ParseTransferDate(void *, int *, int *, u8 *), SplitNumberIntoDigits(int *, int, int),
    SetSpriteAnimationIndex(void *, short), SetControlVisibility(void *, int);
}

struct Record {
    u8 header[10], first[11], second[155];
};

struct TransferScene {
    u8 prefix[0x1758c];
    DigitGrid widgets;
};

extern "C" void UpdateTransferRecordDigits_021f57c4(u8 *s) {
    int group, row, col, digit;
    Widget(*g)[2][2];
    Widget(*r)[2];
    Widget *w;
    if (*(int *)(target_021a2b90 + 0x1738)) {
        group = 0;
        do {
            int values[2], digits[2];
            if (group == 0)
                ParseTransferDate(
                    0, values + 1, values,
                    ((Record *)(target_021a2b90 + 0x1a64))[*(int *)(target_021a2b90 + 0xf94)]
                        .first);
            else
                ParseTransferDate(
                    0, values + 1, values,
                    ((Record *)(target_021a2b90 + 0x1a64))[*(int *)(target_021a2b90 + 0xf94)]
                        .second);
            g = &((TransferScene *)s)->widgets[group];
            row = 0;
            do {
                SplitNumberIntoDigits(digits, 2, values[row]);
                r = &(*g)[row];
                col = 0;
                do {
                    digit = digits[col];
                    w = &(*r)[col];
                    SetSpriteAnimationIndex(w->animation, digit + 34);
                    SetControlVisibility(w, col == 0 || digit > 0);
                    ++col;
                } while (col < 2);
                ++row;
            } while (row < 2);
            ++group;
        } while (group < 2);
        return;
    }
    {
        int group2, row2, col2;
        Widget(*g2)[2][2];
        Widget(*r2)[2];
        Widget *w2;
        group2 = 0;
        do {
            g2 = &((TransferScene *)s)->widgets[group2];
            row2 = 0;
            do {
                r2 = &(*g2)[row2];
                col2 = 0;
                do {
                    w2 = &(*r2)[col2];
                    SetSpriteAnimationIndex(w2->animation, 44);
                    SetControlVisibility(w2, col2 == 0);
                    ++col2;
                } while (col2 < 2);
                ++row2;
            } while (row2 < 2);
            ++group2;
        } while (group2 < 2);
    }
}
