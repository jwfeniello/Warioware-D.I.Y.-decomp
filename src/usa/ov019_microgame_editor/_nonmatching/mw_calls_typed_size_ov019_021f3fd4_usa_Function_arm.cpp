/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawConditionDescription ov019_021f3fd4_usa_Function
#define ReadRuleBits target_0202d690
#define ClampRuleValue target_021e389c
#define SetMessageArg target_0200c250
#define ReadSignedRuleBits target_0202d6f8
#define GetMessageString target_0200c3cc
#define ExpandTextMarkers target_0200c084
#define GetObjectName target_02030f94
#define gMessageBank target_021a2760
#define InitTextStringBuffer target_0200c034
#define MemClear target_020b68d0
#define GetRuleDescriptionMessage target_021f3ae0
#define sprintf target_020ab084
#define CopyTextUntilMarker target_0200b574
#define MeasureTextLine target_0200b678
#define ShowDescriptionBalloon target_021f8fe4
#define gSaveWriteRecord target_021cb850
#define FreeTextStringBuffer target_0200c05c
#define GetObjectArtName target_02031018
#define GetEditorTimelineScale target_02206258
#define DrawTaggedTextOptionallyCentered target_0200bfd4
#define HandleTextColorTag target_0200b9d8
#define DrawRegionPreviewIcon target_02205fc4
#define gSaveManagerHigh target_021cad24
#define DrawConditionDescription_data_0220f364 target_0220f364
#define DrawConditionDescription_data_0220f36c target_0220f36c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
#include "wwdiy/microgame_engine.h"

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
extern "C" void SetMessageArg(TextArgs *args, s32 index, void *value);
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
extern "C" void *gSaveWriteRecord;
extern "C" u8 DrawConditionDescription_data_0220f364[];  /* "%d-%d" */
extern "C" u8 DrawConditionDescription_data_0220f36c[];  /* "%s" */
extern "C" u8 target_021a0a50[];

/* The game being edited and the object picked in it. */
#define EDITED_GAME (*(void **)(gSaveManagerHigh + 0xb2c))
#define EDITED_OBJECT(scene) (*(u32 *)((u8 *)(scene) + 0x2b768))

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
    TextArgs args;
    u8 areaText[0x40];
    u8 endTime[0x80];
    u8 startTime[0x80];
    u8 *text;
    u8 *gap;
    u8 *iconGap;
    s32 custom;
    s32 value;

    MemClear(startTime, 0x80);
    MemClear(endTime, 0x80);
    gap = GetMessageString(gMessageBank, 0x1401a8);  /* spaces */
    iconGap = GetMessageString(gMessageBank, 0x1401a9);  /* room for a map */
    InitTextStringBuffer(&args);
    SetMessageArg(&args, 0, ending);
    SetMessageArg(&args, 1, subject);
    text = GetRuleDescriptionMessage(scene, condition, color);
    custom = ClampRuleValue(ReadRuleBits(condition, RULE_CONDITION_LOCK_BIT, RULE_LOCK_WIDTH), 0, 2) == RULE_LOCK_DISABLED;
    if (custom) {
        text = GetMessageString(gMessageBank, color + 0x1401ab);
    }

    switch (ClampRuleValue(ReadRuleBits(condition, RULE_KIND_BIT, 4), 0, 7)) {
    case CONDITION_TOUCH:
        value = ClampRuleValue(ReadRuleBits(condition, CONDITION_MODE_BIT, 2), 0, 2);
        if (value == 0) {
            SetMessageArg(&args, 2, GetObjectName(EDITED_GAME, EDITED_OBJECT(scene)));
        } else if (value != 1) {
            SetMessageArg(&args, 0, gap);
        }
        break;
    case CONDITION_TIME:
        value = ClampRuleValue(ReadRuleBits(condition, CONDITION_MODE_BIT, 8), 0, 2);
        if (value == 0) {
            if (ReadSignedRuleBits(condition, TIME_START_BIT, 8) == TIME_NOT_SET) {
                SetMessageArg(&args, 0, gap);
            } else {
                FormatTime(scene, condition, TIME_START_BIT, startTime);
                SetMessageArg(&args, 6, startTime);
            }
        } else if (value == 1) {
            if (ReadSignedRuleBits(condition, TIME_START_BIT, 8) == TIME_NOT_SET) {
                SetMessageArg(&args, 0, gap);
                ExpandTextMarkers(&args, text);
            } else {
                FormatTime(scene, condition, TIME_START_BIT, startTime);
                FormatTime(scene, condition, TIME_END_BIT, endTime);
                SetMessageArg(&args, 6, startTime);
                SetMessageArg(&args, 7, endTime);
            }
        } else {
            SetMessageArg(&args, 6, gap);
        }
        break;
    case CONDITION_CONTACT:
        SetMessageArg(&args, 1, GetObjectName(gSaveWriteRecord, EDITED_OBJECT(scene)));
        value = ClampRuleValue(ReadRuleBits(condition, CONDITION_MODE_BIT, 2), 0, 2);
        if (value == 0 || value == 1) {
            value = ClampRuleValue(ReadRuleBits(condition, CONTACT_CONDITION_SHAPE_BIT, 2), 0, 2);
            if (value == 0) {
                if (ClampRuleValue(ReadRuleBits(condition, CONTACT_OBJECT_BIT, 4), 0, 0xe) != NO_OBJECT) {
                    value = ClampRuleValue(ReadRuleBits(condition, CONTACT_OBJECT_BIT, 4), 0, 0xe);
                    SetMessageArg(&args, 2, GetObjectName(gSaveWriteRecord, value));
                }
            } else if (value == 1) {
                SetMessageArg(&args, 8, iconGap);
            } else {
                SetMessageArg(&args, 2, gap);
            }
        } else {
            SetMessageArg(&args, 2, gap);
        }
        break;
    case CONDITION_SWITCH:
        value = ClampRuleValue(ReadRuleBits(condition, SWITCH_CONDITION_OBJECT_BIT, 4), 0, NO_OBJECT);
        if (value >= 0 && value < NO_OBJECT) {
            value = ClampRuleValue(ReadRuleBits(condition, SWITCH_CONDITION_OBJECT_BIT, 4), 0, NO_OBJECT);
            SetMessageArg(&args, 2, GetObjectName(EDITED_GAME, value));
        }
        break;
    case CONDITION_ANIMATION:
        value = ClampRuleValue(ReadRuleBits(condition, CONDITION_MODE_BIT, 8), 0, 2);
        if (value == 0) {
            if ((u32)ClampRuleValue(ReadRuleBits(condition, CONDITION_ART_BIT, 8), 0, 4) < 4) {
                value = ClampRuleValue(ReadRuleBits(condition, CONDITION_ART_BIT, 8), 0, 3);
                SetMessageArg(&args, 3, GetObjectArtName(EDITED_GAME, EDITED_OBJECT(scene), value));
            } else {
                SetMessageArg(&args, 3, gap);
            }
        } else if (value != 1) {
            SetMessageArg(&args, 3, gap);
        }
        break;
    }

    if (draw != 0 && text != 0) {
        s32 base;
        s32 gapBalloon;
        s32 lineBalloon;
        s32 marker;

        ExpandTextMarkers(&args, text);
        base = DrawTaggedTextOptionallyCentered(canvas, x, y, 2, args.text, (void *)HandleTextColorTag, 0, color);
        gapBalloon = 0;
        lineBalloon = 0;
        marker = 0;
        if (!custom) {
            switch (ClampRuleValue(ReadRuleBits(condition, RULE_KIND_BIT, 4), 0, 7)) {
            case CONDITION_TOUCH:
                if (draw != 0 && text != 0) {
                    value = ClampRuleValue(ReadRuleBits(condition, CONDITION_MODE_BIT, 2), 0, 2);
                    if (value != 0 && value != 1) {
                        gapBalloon = 1;
                    }
                }
                break;
            case CONDITION_TIME:
                value = ClampRuleValue(ReadRuleBits(condition, CONDITION_MODE_BIT, 8), 0, 2);
                if (value == 0 || value == 1) {
                    if (ReadSignedRuleBits(condition, TIME_START_BIT, 8) == TIME_NOT_SET) {
                        gapBalloon = 1;
                        marker = 0;
                    }
                } else {
                    gapBalloon = 1;
                    marker = 6;
                }
                break;
            case CONDITION_CONTACT:
                value = ClampRuleValue(ReadRuleBits(condition, CONDITION_MODE_BIT, 2), 0, 2);
                if (value == 0 || value == 1) {
                    value = ClampRuleValue(ReadRuleBits(condition, CONTACT_CONDITION_SHAPE_BIT, 2), 0, 2);
                    if (value == 0) {
                        break;
                    }
                    if (value == 1) {
                        s16 a = ReadSignedRuleBits(condition, CONTACT_BOTTOM_BIT, 10);
                        s16 b = ReadSignedRuleBits(condition, CONTACT_RIGHT_BIT, 10);
                        s16 c = ReadSignedRuleBits(condition, CONTACT_TOP_BIT, 10);
                        s16 d = ReadSignedRuleBits(condition, CONTACT_LEFT_BIT, 10);
                        s32 textWidth;
                        CopyTextUntilMarker(areaText, text, 8);
                        ExpandTextMarkers(&args, areaText);
                        textWidth = MeasureTextLine(target_021a0a50, 0, args.text, 0);
                        DrawRegionPreviewIcon(scene, d, c, b, a, icons, base + textWidth, y - 2);
                    } else {
                        gapBalloon = 1;
                        marker = 2;
                    }
                } else {
                    gapBalloon = 1;
                    marker = 2;
                }
                break;
            case CONDITION_SWITCH:
                if (ClampRuleValue(ReadRuleBits(condition, SWITCH_CONDITION_OBJECT_BIT, 4), 0, NO_OBJECT) == NO_OBJECT) {
                    lineBalloon = 1;
                } else if (ClampRuleValue(ReadRuleBits(condition, SWITCH_CONDITION_TEST_BIT, 8), 0, 4) == 4) {
                    lineBalloon = 1;
                }
                break;
            case CONDITION_ANIMATION:
                if (ClampRuleValue(ReadRuleBits(condition, CONDITION_MODE_BIT, 8), 0, 2) == 2) {
                    lineBalloon = 1;
                } else if (ClampRuleValue(ReadRuleBits(condition, CONDITION_MODE_BIT, 8), 0, 2) == 0) {
                    if (ClampRuleValue(ReadRuleBits(condition, CONDITION_ART_BIT, 8), 0, 4) == 4) {
                        gapBalloon = 1;
                        marker = 3;
                    }
                }
                break;
            case CONDITION_OUTCOME:
                if (ClampRuleValue(ReadRuleBits(condition, CONDITION_MODE_BIT, 8), 0, 6) == 6) {
                    lineBalloon = 1;
                }
                break;
            case CONDITION_BLANK:
                lineBalloon = 1;
                break;
            }
        }
        if (gapBalloon) {
            s32 textWidth;
            CopyTextUntilMarker(startTime, text, marker);
            ExpandTextMarkers(&args, startTime);
            textWidth = MeasureTextLine(target_021a0a50, 0, args.text, 0);
            ShowDescriptionBalloon(scene, (s16)(textWidth + (base + 16)), (s16)(y + 53), 1);
        }
        if (lineBalloon) {
            ShowDescriptionBalloon(scene, (s16)(x + 16), (s16)(y + 53), 2);
        }
    }

    value = ClampRuleValue(ReadRuleBits(condition, RULE_KIND_BIT, 4), 0, 6) == 0 ? 0 : 2;
    FreeTextStringBuffer(&args);
    return value;
}
