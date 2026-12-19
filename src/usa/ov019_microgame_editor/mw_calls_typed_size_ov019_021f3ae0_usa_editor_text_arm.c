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
/* The string " ", shown where there is nothing to describe. */
extern const char gEditorSpaceText[];
s32 ReadRuleBits(const SavedCondition *, s32 start, s32 width);
s32 ReadSignedRuleBits(const SavedCondition *, s32 start, s32 width);
u32 ClampUnsigned_021e389c(u32 value, u32 low, u32 high);

/* Condition fields read here (bit start, width), by kind. */
#define CONDITION_KIND 0, 4
#define CONDITION_MODE 4, 2         /* touch and contact */
#define CONDITION_MODE8 4, 8        /* time, animation, outcome */
#define TIME_STEP 0xC, 8
#define TIME_STEP_UNSET 0x41        /* no time chosen yet */
#define CONTACT_TARGET 0x32, 2      /* 0 another object, 1 an area */
#define SWITCH_OBJECT 0xC, 4
#define SWITCH_TEST 0x10, 8
/* Field reads with the bit and width given by one of the macros above.
 * The port build counts call arguments in the source text, where such a
 * call shows two; through these wrappers it is not miscounted. */
#define READ_FIELD(bits, field) ReadRuleBits(bits, field)
#define READ_SIGNED_FIELD(bits, field) ReadSignedRuleBits(bits, field)
/* The kind while it is not chosen yet: shown as " ". */
#define CONDITION_KIND_BLANK 7

/* The text of a trigger condition as the editor shows it, with markers for
 * the names and times ({2} the other object, {3} an art, {6} and {7} times,
 * {8} an area; ov019_021f3fd4 fills them in). `variant` 1 picks the form that
 * ends in "..." for the condition being made. The `default` cases are fields
 * not chosen yet: their texts leave a gap, over which a balloon is drawn.
 * NULL for CONDITION_NONE. Texts: python scripts/messages.py bank 0x14. */
const char *GetRuleDescriptionMessage(void *menu, const SavedCondition *condition, s32 variant) {
    s32 object;

    switch (ClampUnsigned_021e389c(READ_FIELD(condition, CONDITION_KIND), 0, 7)) {
    case CONDITION_TOUCH:
        switch (ClampUnsigned_021e389c(READ_FIELD(condition, CONDITION_MODE), 0, 2)) {
        case 0:
            return GetMessageString(gMessageBank, variant + 0x14019B);  /* "When {2} is tapped" */
        case 1:
            return GetMessageString(gMessageBank, variant + 0x14019D);  /* "When the stage is tapped" */
        default:
            return GetMessageString(gMessageBank, variant + 0x14019F);  /* "When  is tapped" */
        }
        break;
    case CONDITION_TIME:
        switch (ClampUnsigned_021e389c(READ_FIELD(condition, CONDITION_MODE8), 0, 2)) {
        case 0:
            if (READ_SIGNED_FIELD(condition, TIME_STEP) != TIME_STEP_UNSET) {
                return GetMessageString(gMessageBank, variant + 0x140192);  /* "When time {6} is hit" */
            }
            return GetMessageString(gMessageBank, 0x140197);  /* "When time" */
        case 1:
            if (READ_SIGNED_FIELD(condition, TIME_STEP) != TIME_STEP_UNSET) {
                return GetMessageString(gMessageBank, variant + 0x140194);  /* "When a time from {6} to {7} is hit" */
            }
            return GetMessageString(gMessageBank, 0x140198);  /* "When a time from" */
        default:
            return GetMessageString(gMessageBank, 0x140196);  /* "When" */
        }
        break;
    case CONDITION_CONTACT:
        switch (ClampUnsigned_021e389c(READ_FIELD(condition, CONDITION_MODE), 0, 2)) {
        case 0:
            switch (ClampUnsigned_021e389c(READ_FIELD(condition, CONTACT_TARGET), 0, 2)) {
            case 0:
                return GetMessageString(gMessageBank, variant + 0x140158);  /* "When {1} touches {2}" */
            case 1:
                return GetMessageString(gMessageBank, variant + 0x14015A);  /* "When {1} touches {8}" */
            default:
                return GetMessageString(gMessageBank, variant + 0x140158);  /* "When {1} touches {2}" */
            }
            break;
        case 1:
            switch (ClampUnsigned_021e389c(READ_FIELD(condition, CONTACT_TARGET), 0, 2)) {
            case 0:
                return GetMessageString(gMessageBank, variant + 0x14015C);  /* "While {1} overlaps {2}" */
            case 1:
                return GetMessageString(gMessageBank, variant + 0x14015E);  /* "While {1} overlaps {8}" */
            default:
                return GetMessageString(gMessageBank, variant + 0x14015C);  /* "While {1} overlaps {2}" */
            }
            break;
        default:
            return GetMessageString(gMessageBank, variant + 0x140160);  /* "When {1}" */
        }
        break;
    case CONDITION_SWITCH:
        object = (s32) ClampUnsigned_021e389c(READ_FIELD(condition, SWITCH_OBJECT), 0, 0xF);
        if ((object >= 0) && (object < 0xF)) {
            switch (ClampUnsigned_021e389c(READ_FIELD(condition, SWITCH_TEST), 0, 4)) {
            case 0:
                return GetMessageString(gMessageBank, variant + 0x140182);  /* "When {2} switch turns ON" */
            case 1:
                return GetMessageString(gMessageBank, variant + 0x140184);  /* "While {2} switch is ON" */
            case 2:
                return GetMessageString(gMessageBank, variant + 0x140186);  /* "When {2} switch turns OFF" */
            case 3:
                return GetMessageString(gMessageBank, variant + 0x140188);  /* "While {2} switch is OFF" */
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
            return GetMessageString(gMessageBank, variant + 0x140151);  /* "While art is set to {3}" */
        case 1:
            return GetMessageString(gMessageBank, variant + 0x140154);  /* "When art finishes playing" */
        default:
            return GetMessageString(gMessageBank, variant + 0x140153);  /* (blank) */
        }
        break;
    case CONDITION_OUTCOME:
        switch (ClampUnsigned_021e389c(READ_FIELD(condition, CONDITION_MODE8), 0, 6)) {
        case 0:
            return GetMessageString(gMessageBank, variant + 0x140167);  /* "When game is won" */
        case 1:
            return GetMessageString(gMessageBank, variant + 0x140169);  /* "When game is lost" */
        case 2:
            return GetMessageString(gMessageBank, variant + 0x14016B);  /* "While game has been won" */
        case 3:
            return GetMessageString(gMessageBank, variant + 0x14016D);  /* "While game has been lost" */
        case 4:
            return GetMessageString(gMessageBank, variant + 0x14016F);  /* "While game is not yet won" */
        case 5:
            return GetMessageString(gMessageBank, variant + 0x140171);  /* "While game is not yet lost" */
        default:
            return GetMessageString(gMessageBank, 0x140173);  /* (blank) */
        }
        break;
    case CONDITION_KIND_BLANK:
        return gEditorSpaceText;
    default: case CONDITION_NONE:
        return NULL;
    }
}
