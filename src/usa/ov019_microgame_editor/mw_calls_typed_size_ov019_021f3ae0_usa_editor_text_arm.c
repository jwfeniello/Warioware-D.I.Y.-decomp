/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetRuleDescriptionMessage ov019_021f3ae0_usa_editor_text
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ClampUnsigned_021e389c target_021e389c
#define gEditorSpaceText target_0220f360
#define ReadRuleBits target_0202d690
#define ReadSignedRuleBits target_0202d6f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
#include "wwdiy/microgame.h"
#define NULL 0

const char *GetMessageString(void *bank, s32 id);
extern u8 gMessageBank[];
/* The string " " (bytes 20 00), shown for kinds with no description. */
extern const char gEditorSpaceText[];
s32 ReadRuleBits(const SavedCondition *, s32 start, s32 width);
s32 ReadSignedRuleBits(const SavedCondition *, s32 start, s32 width);
u32 ClampUnsigned_021e389c(u32 value, u32 low, u32 high);

/* Condition fields read here (bit start, width), by kind. */
#define CONDITION_KIND 0, 4
#define CONDITION_MODE 4, 2         /* touch and contact */
#define CONDITION_MODE8 4, 8        /* time, animation, outcome */
#define TIME_BEAT 0xC, 8            /* compared with TIME_BEAT_SPECIAL */
#define TIME_BEAT_SPECIAL 0x41
#define CONTACT_TARGET 0x32, 2       /* probably 0 another object, 1 an area */
#define SWITCH_OBJECT 0xC, 4
#define SWITCH_TEST 0x10, 8
/* Field reads with the bit and width given by one of the macros above.
 * The port build counts call arguments in the source text, where such a
 * call shows two; through these wrappers it is not miscounted. */
#define READ_FIELD(bits, field) ReadRuleBits(bits, field)
#define READ_SIGNED_FIELD(bits, field) ReadSignedRuleBits(bits, field)
/* An unused value of the kind field: shown as " ". */
#define CONDITION_KIND_BLANK 7

/* Returns the description text of a rule condition, chosen by its kind and
 * the fields that kind uses: the message 0x14xxxx for the case, plus
 * `variant` for most cases (callers pass 0 or a kind). The time condition
 * has fixed messages when its beat field is 0x41. Returns " " for a switch
 * condition without a valid object or test and for kind 7, and NULL for
 * CONDITION_NONE. The fields are clamped to their ranges first; the
 * meaning of each message is not known. */
const char *GetRuleDescriptionMessage(void *menu, const SavedCondition *condition, s32 variant) {
    s32 object;

    switch (ClampUnsigned_021e389c(READ_FIELD(condition, CONDITION_KIND), 0, 7)) {
    case CONDITION_TOUCH:
        switch (ClampUnsigned_021e389c(READ_FIELD(condition, CONDITION_MODE), 0, 2)) {
        case 0:
            return GetMessageString(gMessageBank, variant + 0x14019B);
        case 1:
            return GetMessageString(gMessageBank, variant + 0x14019D);
        default:
            return GetMessageString(gMessageBank, variant + 0x14019F);
        }
        break;
    case CONDITION_TIME:
        switch (ClampUnsigned_021e389c(READ_FIELD(condition, CONDITION_MODE8), 0, 2)) {
        case 0:
            if (READ_SIGNED_FIELD(condition, TIME_BEAT) != TIME_BEAT_SPECIAL) {
                return GetMessageString(gMessageBank, variant + 0x140192);
            }
            return GetMessageString(gMessageBank, 0x140197);
        case 1:
            if (READ_SIGNED_FIELD(condition, TIME_BEAT) != TIME_BEAT_SPECIAL) {
                return GetMessageString(gMessageBank, variant + 0x140194);
            }
            return GetMessageString(gMessageBank, 0x140198);
        default:
            return GetMessageString(gMessageBank, 0x140196);
        }
        break;
    case CONDITION_CONTACT:
        switch (ClampUnsigned_021e389c(READ_FIELD(condition, CONDITION_MODE), 0, 2)) {
        case 0:
            switch (ClampUnsigned_021e389c(READ_FIELD(condition, CONTACT_TARGET), 0, 2)) {
            case 0:
                return GetMessageString(gMessageBank, variant + 0x140158);
            case 1:
                return GetMessageString(gMessageBank, variant + 0x14015A);
            default:
                return GetMessageString(gMessageBank, variant + 0x140158);
            }
            break;
        case 1:
            switch (ClampUnsigned_021e389c(READ_FIELD(condition, CONTACT_TARGET), 0, 2)) {
            case 0:
                return GetMessageString(gMessageBank, variant + 0x14015C);
            case 1:
                return GetMessageString(gMessageBank, variant + 0x14015E);
            default:
                return GetMessageString(gMessageBank, variant + 0x14015C);
            }
            break;
        default:
            return GetMessageString(gMessageBank, variant + 0x140160);
        }
        break;
    case CONDITION_SWITCH:
        object = (s32) ClampUnsigned_021e389c(READ_FIELD(condition, SWITCH_OBJECT), 0, 0xF);
        if ((object >= 0) && (object < 0xF)) {
            switch (ClampUnsigned_021e389c(READ_FIELD(condition, SWITCH_TEST), 0, 4)) {
            case 0:
                return GetMessageString(gMessageBank, variant + 0x140182);
            case 1:
                return GetMessageString(gMessageBank, variant + 0x140184);
            case 2:
                return GetMessageString(gMessageBank, variant + 0x140186);
            case 3:
                return GetMessageString(gMessageBank, variant + 0x140188);
            default:
                return gEditorSpaceText;
            }
        } else {
            return gEditorSpaceText;
        }
        break;
    case CONDITION_ANIMATION:
        switch (ClampUnsigned_021e389c(READ_FIELD(condition, CONDITION_MODE8), 0, 2)) {
        case 0:
            return GetMessageString(gMessageBank, variant + 0x140151);
        case 1:
            return GetMessageString(gMessageBank, variant + 0x140154);
        default:
            return GetMessageString(gMessageBank, variant + 0x140153);
        }
        break;
    case CONDITION_OUTCOME:
        switch (ClampUnsigned_021e389c(READ_FIELD(condition, CONDITION_MODE8), 0, 6)) {
        case 0:
            return GetMessageString(gMessageBank, variant + 0x140167);
        case 1:
            return GetMessageString(gMessageBank, variant + 0x140169);
        case 2:
            return GetMessageString(gMessageBank, variant + 0x14016B);
        case 3:
            return GetMessageString(gMessageBank, variant + 0x14016D);
        case 4:
            return GetMessageString(gMessageBank, variant + 0x14016F);
        case 5:
            return GetMessageString(gMessageBank, variant + 0x140171);
        default:
            return GetMessageString(gMessageBank, 0x140173);
        }
        break;
    case CONDITION_KIND_BLANK:
        return gEditorSpaceText;
    default: case CONDITION_NONE:
        return NULL;
    }
}
