/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTextColorModeTag main_0200b8a0_usa_lines
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned short u16;
typedef unsigned char u8;

/* Byte `field` of the tag (TEXT_TAG_GROUP etc.), from info->text, which
 * is at the length byte. */
#define TAG(field) tag[(field) - TEXT_TAG_LENGTH]

/* Tag callback of the text drawing: moves past the tag; a colour tag
 * (group TEXT_GROUP_COLOR, ARG0 0) sets the drawing colour from colour
 * code ARG2 (0-7 give colours 1, 2, 9-14); a group 1 tag stores its 16-bit
 * argument in the caller's TextTagState as the mode, with `flag` 1 for
 * mode 4 and 0 for modes 0, 1 and 18. Other tags are ignored. */
void HandleTextColorModeTag(int c, TextTagInfo *info) {
    u16 mode;
    u8 group;
    u8 code;
    const u8 *tag;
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
        default:
            break;
        case 0:
            info->color = 1;
            return;
        case 1:
            info->color = 2;
            return;
        case 2:
            info->color = 9;
            return;
        case 3:
            info->color = 10;
            return;
        case 4:
            info->color = 11;
            return;
        case 5:
            info->color = 12;
            return;
        case 6:
            info->color = 13;
            return;
        case 7:
            info->color = 14;
            return;
        }
        break;
    case 1:
        state = info->param;
        if (state == 0) {
            return;
        }
        mode = TAG(TEXT_TAG_ARG0) | (TAG(TEXT_TAG_ARG1) << 8);
        switch ((int) mode) {
        case 0:
        case 1:
        case 18:
            state->mode = mode;
            state->flag = 0;
            return;
        case 4:
            state->mode = mode;
            state->flag = 1;
            return;
        }
        break;
    }
}
