/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTextColorWidthTag main_0200bd84_usa_hybrid
#define NNSi_G2dFontGetTextWidth target_0208a1cc
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned short u16;
typedef unsigned char u8;

/* Byte `field` of the tag (TEXT_TAG_GROUP etc.), from info->text, which
 * is at the length byte. */
#define TAG(field) tag[(field) - TEXT_TAG_LENGTH]

int NNSi_G2dFontGetTextWidth(void *font, int spacing, const u8 *text);

/* Tag callback of the text drawing: moves past the tag; a colour tag
 * (group TEXT_GROUP_COLOR, ARG0 0) sets the drawing colour from colour
 * code ARG2 (0-6 give colours 1, 13, 5, 8, 9, 11, 3); a group 2 tag stores
 * its 16-bit argument in the caller's TextTagState as the mode, clears
 * `flag`, stores ARG2 as `value` for modes 0-2, and stores the width of
 * the rest of the text. */
void HandleTextColorWidthTag(int c, TextTagInfo *info) {
    u16 mode;
    const u8 *tag;
    u8 code;
    u8 group;
    TextTagState *state;

    if (c != TEXT_TAG) {
        return;
    }
    tag = info->text;
    info->text = (tag + TAG(TEXT_TAG_LENGTH)) - 1;
    group = TAG(TEXT_TAG_GROUP);
    switch (group) {
    case TEXT_GROUP_MARKER:
        return;
    case TEXT_GROUP_COLOR:
        if (TAG(TEXT_TAG_ARG0) != 0) {
            return;
        }
        code = TAG(TEXT_TAG_ARG2);
        switch (code) {
        case 0:
            info->color = 1;
            return;
        case 1:
            info->color = 13;
            return;
        case 2:
            info->color = 5;
            return;
        case 3:
            info->color = 8;
            return;
        case 4:
            info->color = 9;
            return;
        case 5:
            info->color = 11;
            return;
        case 6:
            info->color = 3;
            return;
        }
        break;
    case 2:
        state = info->param;
        if (state == 0) {
            return;
        }
        mode = TAG(TEXT_TAG_ARG0) | (TAG(TEXT_TAG_ARG1) << 8);
        state->mode = mode;
        state->flag = 0;
        /* An empty branch for the other modes; the positive test
         * compiles differently. */
        if ((mode != 0) && (mode != 1) && (mode != 2)) {

        } else {
            state->value = (int) TAG(TEXT_TAG_ARG2);
        }
        state->width = NNSi_G2dFontGetTextWidth(info->font, info->horizontalSpacing, info->text);
        return;
    }
}
