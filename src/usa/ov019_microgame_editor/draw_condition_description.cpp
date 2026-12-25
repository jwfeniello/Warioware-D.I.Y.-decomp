typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/microgame_engine.h"
#include "wwdiy/save_access.h"

/* A text string buffer (InitTextStringBuffer): text is the built string. */
struct TextArgs {
    u32 head;
    u8 *text;
    u32 rest[0x11];
};

extern "C" void MemClear(void *buf, s32 size);
extern "C" u8 *GetMessageString(void *obj, s32 id);
extern "C" void InitTextStringBuffer(TextArgs *args);
extern "C" void FreeTextStringBuffer(TextArgs *args);
extern "C" void SetMessageArg(TextArgs *args, s32 index, const void *value);
extern "C" void ExpandTextMarkers(TextArgs *args, void *text);
extern "C" u8 *GetRuleDescriptionMessage(void *self, void *data, u8 kind);
extern "C" s32 ReadRuleBits(void *data, s32 offset, s32 bits);
extern "C" s32 ReadSignedRuleBits(void *data, s32 offset, s32 bits);
extern "C" s32 ClampRuleValue(s32 value, s32 min, s32 max);
extern "C" void *GetObjectName(void *table, u32 index);
extern "C" void *GetObjectArtName(void *table, u32 a, s32 b);
extern "C" s32 GetEditorTimelineScale(void *self);
extern "C" void sprintf(void *buf, const void *fmt, ...);
extern "C" void CopyTextUntilMarker(void *dst, void *src, s32 mode);
extern "C" s32 MeasureTextLine(void *font, s32 a, u8 *text, s32 b);
extern "C" s32 DrawTaggedTextOptionallyCentered(void *a, s32 b, s32 c, s32 d, u8 *text, void *cb, s32 e, s32 f);
extern "C" void HandleTextColorTag(void);
extern "C" void DrawRegionPreviewIcon(void *self, s32 a, s32 b, s32 c, s32 d, void *e, s32 f, s32 g);
extern "C" void ShowDescriptionBalloon(void *self, s32 x, s32 y, s32 kind);

extern "C" u8 gMessageBank[];
extern "C" u8 gSaveManagerHigh[];
extern "C" u8 DrawConditionDescription_data_0220f364[];  /* "%d-%d" */
extern "C" u8 DrawConditionDescription_data_0220f36c[];  /* "%s" */
extern "C" u8 target_021a0a50[];

/* The game being edited and the object picked in it. */
#define EDITED_GAME (*(void **)(gSaveManagerHigh + 0xb2c))
#define EDITED_OBJECT(scene) (*(u32 *)((u8 *)(scene) + 0x2b768))

/* `width` bits at `bit` of the condition, at most `most`. */
#define FIELD(bit, width, most) ClampRuleValue(ReadRuleBits(condition, bit, width), 0, most)
#define TIME_FIELD(bit) ReadSignedRuleBits(condition, bit, 8)
#define SIGNED_FIELD(bit) ((s16)ReadSignedRuleBits(condition, bit, 10))
#define MSG(id) GetMessageString(gMessageBank, id)
/* Argument {i} of the text. */
#define SET_ARG(i, v) SetMessageArg(&args, i, v)
/* The width of the text up to its marker `n`, where the argument goes. */
#define WIDTH(buf, src, n) \
    (CopyTextUntilMarker(buf, src, n), ExpandTextMarkers(&args, buf), \
     MeasureTextLine(target_021a0a50, 0, args.text, 0))

/* ---- The saved bit fields of a condition (8 bytes), by kind -----------
 * The kind is bits 0-3 (RULE_KIND_BIT), the lesson state bits 52-53
 * (RULE_CONDITION_LOCK_BIT); SWITCH_CONDITION_* and CONTACT_CONDITION_SHAPE_*
 * are in wwdiy/microgame.h. A field one above its last value means "not
 * chosen yet", as the editor sets it while the trigger is being made. */
#define CONDITION_MODE_BIT 4        /* 2 bits (tap, contact) or 8 (the others) */
#define TIME_START_BIT 12           /* signed 8 bits: the step */
#define TIME_END_BIT 20
#define TIME_NOT_SET 0x41
#define CONTACT_OBJECT_BIT 6
#define CONTACT_LEFT_BIT 10         /* signed 10 bits each */
#define CONTACT_TOP_BIT 20
#define CONTACT_RIGHT_BIT 30
#define CONTACT_BOTTOM_BIT 40
#define CONDITION_ART_BIT 12
#define NO_OBJECT 0xf

/* Writes a time as "bar-beat", counting from 1-1 with four steps a bar, or
 * "end" from the end of the game on. */
#define FormatTime(scene, condition, bit, buf) \
    do { \
        s32 v_ = ReadSignedRuleBits(condition, bit, 8); \
        if (v_ < GetEditorTimelineScale(scene)) { \
            s32 a_ = ReadSignedRuleBits(condition, bit, 8); \
            s32 b_ = ReadSignedRuleBits(condition, bit, 8); \
            sprintf(buf, DrawConditionDescription_data_0220f364, b_ / 4 + 1, a_ % 4 + 1); \
        } else { \
            u8 *s_ = GetMessageString(gMessageBank, 0x1401a7);  /* "end" */ \
            sprintf(buf, DrawConditionDescription_data_0220f36c, s_); \
        } \
    } while (0)

#pragma always_inline on
/* A description balloon goes over the gap at marker {number} of the text. */
static inline void AskAtMarker(bool &balloon, int &marker, int number) {
    balloon = true;
    marker = number;
}

/* Draws one trigger condition of a rule as a sentence, "While the ball
 * switch is ON", on `canvas` at (x, y) in `color`, or only measures it when
 * `draw` is 0. Returns the lines it takes: 2, 0 for an empty slot.
 * GetRuleDescriptionMessage picks the sentence; this fills in its arguments:
 * {0} `ending`, {1} `subject`, {2} an object, {3} an art, {6} and {7} the
 * times, {8} an area. `color` also picks the variant of the message.
 *
 * An area is shown as a small map of the stage on `icons`. While the trigger
 * is being made, the part that is not chosen yet is a gap with a description
 * balloon (kind 1), and a trigger with nothing chosen gets one over the
 * whole line (kind 2). A condition that a lesson disabled is shown as the
 * mark the player has to fill in (0x1401ab). */
extern "C" s32 DrawConditionDescription(void *scene, s32 draw, void *condition, void *canvas,
                                           void *icons, s32 x, s32 y, u8 color, void *ending, void *subject)
{
    u8 startTime[0x80];
    u8 endTime[0x80];
    TextArgs args;
    u8 areaText[0x40];
    u8 *text;
    u8 *gap;
    u8 *iconGap;

    MemClear(startTime, 0x80);
    MemClear(endTime, 0x80);
    gap = MSG(0x1401a8);      /* spaces */
    iconGap = MSG(0x1401a9);  /* room for a map */
    InitTextStringBuffer(&args);
    SET_ARG(0, ending);
    SET_ARG(1, subject);
    text = GetRuleDescriptionMessage(scene, condition, color);
    int custom = FIELD(RULE_CONDITION_LOCK_BIT, RULE_LOCK_WIDTH, 2) == RULE_LOCK_DISABLED;
    if (custom)
        text = MSG(color + 0x1401ab);

    switch (FIELD(RULE_KIND_BIT, 4, 7)) {
    case CONDITION_TOUCH:
        switch (FIELD(CONDITION_MODE_BIT, 2, 2)) {
        case 0:
            SET_ARG(2, GetObjectName(EDITED_GAME, EDITED_OBJECT(scene)));
            break;
        case 1:
            break;
        default:
            SET_ARG(0, gap);
            break;
        }
        break;
    case CONDITION_TIME:
        switch (FIELD(CONDITION_MODE_BIT, 8, 2)) {
        case 0:
            if (TIME_FIELD(TIME_START_BIT) != TIME_NOT_SET) {
                FormatTime(scene, condition, TIME_START_BIT, startTime);
                SET_ARG(6, startTime);
            } else {
                SET_ARG(0, gap);
            }
            break;
        case 1:
            if (TIME_FIELD(TIME_START_BIT) != TIME_NOT_SET) {
                FormatTime(scene, condition, TIME_START_BIT, startTime);
                FormatTime(scene, condition, TIME_END_BIT, endTime);
                SET_ARG(6, startTime);
                SET_ARG(7, endTime);
            } else {
                SET_ARG(0, gap);
                ExpandTextMarkers(&args, text);
            }
            break;
        default:
            SET_ARG(6, gap);
            break;
        }
        break;
    case CONDITION_CONTACT:
        SET_ARG(1, GetObjectName(gSaveManager.EditedGame(), EDITED_OBJECT(scene)));
        switch (FIELD(CONDITION_MODE_BIT, 2, 2)) {
        case 0:
        case 1:
            switch (FIELD(CONTACT_CONDITION_SHAPE_BIT, 2, 2)) {
            case 0:
                if (FIELD(CONTACT_OBJECT_BIT, 4, 0xe) != NO_OBJECT) {
                    int object = FIELD(CONTACT_OBJECT_BIT, 4, 0xe);
                    SET_ARG(2, GetObjectName(gSaveManager.EditedGame(), object));
                }
                break;
            case 1:
                SET_ARG(8, iconGap);
                break;
            default:
                SET_ARG(2, gap);
                break;
            }
            break;
        default:
            SET_ARG(2, gap);
            break;
        }
        break;
    case CONDITION_SWITCH: {
        int chosen = FIELD(SWITCH_CONDITION_OBJECT_BIT, 4, NO_OBJECT);
        if (chosen >= 0 && chosen < NO_OBJECT) {
            int object = FIELD(SWITCH_CONDITION_OBJECT_BIT, 4, NO_OBJECT);
            SET_ARG(2, GetObjectName(EDITED_GAME, object));
        }
        break;
    }
    case CONDITION_ANIMATION:
        switch (FIELD(CONDITION_MODE_BIT, 8, 2)) {
        case 0:
            if ((u32)FIELD(CONDITION_ART_BIT, 8, 4) < 4) {
                int art = FIELD(CONDITION_ART_BIT, 8, 3);
                SET_ARG(3, GetObjectArtName(EDITED_GAME, EDITED_OBJECT(scene), art));
            } else {
                SET_ARG(3, gap);
            }
            break;
        case 1:
            break;
        default:
            SET_ARG(3, gap);
            break;
        }
        break;
    case CONDITION_OUTCOME:
        break;
    }

    if (draw != 0 && text != 0) {
        ExpandTextMarkers(&args, text);
        int base = DrawTaggedTextOptionallyCentered(canvas, x, y, 2, args.text, (void *)HandleTextColorTag, 0, color);
        bool gapBalloon = false;
        bool lineBalloon = false;
        int marker = 0;
        if (!custom) {
            switch (FIELD(RULE_KIND_BIT, 4, 7)) {
            case CONDITION_TOUCH:
                if (draw != 0 && text != 0) {
                    switch (FIELD(CONDITION_MODE_BIT, 2, 2)) {
                    case 0:
                    case 1:
                        break;
                    default:
                        AskAtMarker(gapBalloon, marker, marker);
                        break;
                    }
                }
                break;
            case CONDITION_TIME:
                switch (FIELD(CONDITION_MODE_BIT, 8, 2)) {
                case 0:
                case 1:
                    if (TIME_FIELD(TIME_START_BIT) == TIME_NOT_SET) {
                        AskAtMarker(gapBalloon, marker, 0);
                    }
                    break;
                default:
                    AskAtMarker(gapBalloon, marker, 6);
                    break;
                }
                break;
            case CONDITION_CONTACT:
                switch (FIELD(CONDITION_MODE_BIT, 2, 2)) {
                case 0:
                case 1:
                    switch (FIELD(CONTACT_CONDITION_SHAPE_BIT, 2, 2)) {
                    case 0:
                        break;
                    case 1: {
                        s16 bottom = SIGNED_FIELD(CONTACT_BOTTOM_BIT);
                        s16 right = SIGNED_FIELD(CONTACT_RIGHT_BIT);
                        s16 top = SIGNED_FIELD(CONTACT_TOP_BIT);
                        s16 left = SIGNED_FIELD(CONTACT_LEFT_BIT);
                        DrawRegionPreviewIcon(scene, left, top, right, bottom, icons, base + WIDTH(areaText, text, 8), y - 2);
                        break;
                    }
                    default:
                        AskAtMarker(gapBalloon, marker, 2);
                        break;
                    }
                    break;
                default:
                    AskAtMarker(gapBalloon, marker, 2);
                    break;
                }
                break;
            case CONDITION_SWITCH:
                if (FIELD(SWITCH_CONDITION_OBJECT_BIT, 4, NO_OBJECT) == NO_OBJECT) {
                    lineBalloon = true;
                } else if (FIELD(SWITCH_CONDITION_TEST_BIT, 8, 4) == 4) {
                    lineBalloon = true;
                }
                break;
            case CONDITION_ANIMATION:
                if (FIELD(CONDITION_MODE_BIT, 8, 2) == 2) {
                    lineBalloon = true;
                } else if (FIELD(CONDITION_MODE_BIT, 8, 2) == 0) {
                    if (FIELD(CONDITION_ART_BIT, 8, 4) == 4) {
                        AskAtMarker(gapBalloon, marker, 3);
                    }
                }
                break;
            case CONDITION_OUTCOME:
                if (FIELD(CONDITION_MODE_BIT, 8, 6) == 6) {
                    lineBalloon = true;
                }
                break;
            case CONDITION_BLANK:
                lineBalloon = true;
                break;
            }
        }
        if (gapBalloon) {
            int width = WIDTH(startTime, text, marker);
            ShowDescriptionBalloon(scene, (s16)(width + (base + 16)), (s16)(y + 53), 1);
        }
        if (lineBalloon) {
            ShowDescriptionBalloon(scene, (s16)(x + 16), (s16)(y + 53), 2);
        }
    }

    int lines = FIELD(RULE_KIND_BIT, 4, 6) == 0 ? 0 : 2;
    FreeTextStringBuffer(&args);
    return lines;
}
