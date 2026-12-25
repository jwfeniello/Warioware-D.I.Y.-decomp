#include "wwdiy/menu_ui.h"
#include "wwdiy/widget.h"
typedef unsigned char u8;
typedef unsigned short u16;

#define TEXT_GROUP_COMMAND 1
/* Offsets from the length byte, where info->text points. */
#define TAG(field) tag[(field) - TEXT_TAG_LENGTH]
#define ARGUMENTS 4                    /* a command's arguments follow its 16-bit kind */

#pragma always_inline on
/* An unaligned little-endian halfword. */
static inline int ReadU16(const u8 *data) {
    u16 value = data[0];
    value |= data[1] << 8;
    return value;
}

/* The tag callback of the message window and the tutorial balloon: moves the
 * text past the tag and decodes it. Group 1 is a command: its kind (enum
 * BalloonTag) and up to four arguments go to the MenuMessageCommand the
 * caller gave, with `more` set for the kinds that take no time, so that
 * reading goes on in the same frame. TEXT_GROUP_COLOR sets the text colour:
 * 8 to 12 for colour codes 0 to 4. */
extern "C" void ParseMessage(u16 c, TextTagInfo *info) {
    if (c != TEXT_TAG)
        return;
    const u8 *tag = info->text;
    info->text = tag + TAG(TEXT_TAG_LENGTH) - 1;
    switch (TAG(TEXT_TAG_GROUP)) {
    case TEXT_GROUP_COLOR:
        if (TAG(TEXT_TAG_ARG0) == 0) {
            switch (TAG(TEXT_TAG_ARG2)) {
            case 0: info->color = 8; break;
            case 1: info->color = 9; break;
            case 2: info->color = 10; break;
            case 3: info->color = 11; break;
            case 4: info->color = 12; break;
            }
        }
        break;
    case TEXT_GROUP_COMMAND: {
        MenuMessageCommand *command = (MenuMessageCommand *)info->param;
        if (command == 0)
            return;
        u16 kind = TAG(TEXT_TAG_ARG0) | (TAG(TEXT_TAG_ARG1) << 8);
        command->kind = kind;
        command->more = 0;
        switch (kind) {
        case BALLOON_TAG_DELAY:
            command->value = (u16)ReadU16(&tag[ARGUMENTS]);
            break;
        case BALLOON_TAG_BOTH_SPEAKERS:
        case BALLOON_TAG_LEFT_SPEAKER:
        case BALLOON_TAG_RIGHT_SPEAKER:
        case BALLOON_TAG_BALLOON:
            command->value = tag[ARGUMENTS];
            break;
        case BALLOON_TAG_SPEED:
        case BALLOON_TAG_SPEAKER:
        case 14:
            command->value = tag[ARGUMENTS];
            command->more = 1;
            break;
        case BALLOON_TAG_CENTER:
            command->more = 1;
            break;
        case BALLOON_TAG_SHOW_PANEL:
            command->value = tag[ARGUMENTS];
            command->more = 1;
            break;
        case BALLOON_TAG_MOVE_PANEL:
        case BALLOON_TAG_MOVE_LEFT:
        case BALLOON_TAG_MOVE_RIGHT:
        case BALLOON_TAG_MOVE_BALLOON: {
            u16 x = ReadU16(&tag[ARGUMENTS]);
            u16 y = ReadU16(&tag[ARGUMENTS + 2]);
            u16 frames = ReadU16(&tag[ARGUMENTS + 4]);
            command->value = x;
            command->arguments[0] = y;
            command->arguments[1] = frames;
            break;
        }
        case 16:
        case BALLOON_TAG_POINTER:
            command->value = tag[ARGUMENTS];
            command->more = 1;
            break;
        case BALLOON_TAG_CALLBACK: {
            u8 object = tag[ARGUMENTS];
            u8 animation = tag[ARGUMENTS + 1];
            u8 effect = tag[ARGUMENTS + 2];
            command->value = object;
            command->arguments[0] = animation;
            command->arguments[1] = effect;
            command->more = 1;
            break;
        }
        case BALLOON_TAG_CALLBACK_2: {
            u8 object = tag[ARGUMENTS];
            u16 x = ReadU16(&tag[ARGUMENTS + 1]);
            u16 y = ReadU16(&tag[ARGUMENTS + 3]);
            u16 frames = ReadU16(&tag[ARGUMENTS + 5]);
            command->value = object;
            command->arguments[0] = x;
            command->arguments[1] = y;
            command->arguments[2] = frames;
            command->more = 1;
            break;
        }
        case BALLOON_TAG_CALLBACK_3: {
            u8 picture = tag[ARGUMENTS];
            u8 palette = tag[ARGUMENTS + 1];
            command->value = picture;
            command->arguments[0] = palette;
            command->more = 1;
            break;
        }
        case BALLOON_TAG_SOUND:
            command->value = (u16)ReadU16(&tag[ARGUMENTS]);
            command->more = 1;
            break;
        case BALLOON_TAG_FLAG:
            command->value = tag[ARGUMENTS];
            command->more = 1;
            break;
        }
        break;
    }
    case TEXT_GROUP_MARKER:
        break;
    }
}
