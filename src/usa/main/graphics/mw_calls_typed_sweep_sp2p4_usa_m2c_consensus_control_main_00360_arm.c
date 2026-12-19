/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleHelpTextColorTag main_0200b7d4_usa_m2c_consensus_control_sweep_sp2p4_default_last_19
/* NAMES END */
#include "wwdiy/widget.h"

/* info->text is already past TEXT_TAG, so the TEXT_TAG_* offsets count from
 * the byte before it. */
#define TAG_BYTE(tag, offset) ((tag)[(offset) - 1])

/* The tag callback of the scrolling help text (DrawNextHelpTextCharacter): a
 * colour tag sets the colour of the text after it, codes 0-7 to colours 1-8;
 * other tags do nothing. `character` is the character read; info->text is
 * moved past the tag. */
void HandleHelpTextColorTag(signed char character, TextTagInfo *info) {
    unsigned char group;
    unsigned char code;
    const unsigned char *tag;

    if (character != TEXT_TAG) {
        return;
    }
    tag = info->text;
    info->text = (tag + TAG_BYTE(tag, TEXT_TAG_LENGTH)) - 1;
    group = TAG_BYTE(tag, TEXT_TAG_GROUP);
    switch (group) {
    case TEXT_GROUP_MARKER:
        return;
    case TEXT_GROUP_COLOR:
        if (TAG_BYTE(tag, TEXT_TAG_ARG0) != 0) {
            return;
        }
        code = TAG_BYTE(tag, TEXT_TAG_ARG2);
        switch (code) {
        case 0:
            info->color = 1;
            return;
        case 1:
            info->color = 2;
            return;
        case 2:
            info->color = 3;
            return;
        case 3:
            info->color = 4;
            return;
        case 4:
            info->color = 5;
            return;
        case 5:
            info->color = 6;
            return;
        case 6:
            info->color = 7;
            return;
        case 7:
            info->color = 8;
            return;
        default:
            return;
        }
        break;
    }
}
