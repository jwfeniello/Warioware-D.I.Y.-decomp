/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawWinConditionGroupText ov019_021f668c_usa_Function
#define SetMessageArg target_0200c250
#define ReadRuleBits target_0202d690
#define InitTextStringBuffer target_0200c034
#define MeasureTextLine target_0200b678
#define MemClear target_020b68d0
#define ExpandTextMarkers target_0200c084
#define ShowDescriptionBalloon target_021f8fe4
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define gSaveManagerHigh target_021cad24
#define GetObjectName target_02030f94
#define gEditorSpaceText target_0220f360
#define ProcessScriptOperandWidth target_0200b9d8
#define FreeTextStringBuffer target_0200c05c
#define DrawTaggedTextOptionallyCentered target_0200bfd4
#define CopyTextUntilMarker target_0200b574
/* NAMES END */
typedef int s32;
typedef short s16;
typedef unsigned char u8;

#define TEXT(id) GetMessageString(gMessageBank, (id))
/* The game being edited; addressed from 021cad24 like the retail code. */
#define EDITED_GAME (*(void **)(gSaveManagerHigh + 0xb2c))
/* A win-condition byte (SavedWinCondition): kind in bits 0-3, object in
 * bits 4-7. DrawMenuRowMessages_021f7188 passes each win-condition group,
 * so its first condition is read. */
#define WIN_KIND(condition) ReadRuleBits((condition), 0, 4)
#define WIN_OBJECT(condition) ReadRuleBits((condition), 4, 4)
/* Sets message argument 2 to the name of the condition's object. */
#define SET_OBJECT_NAME_ARG(message, condition) \
    SetMessageArg((message), 2, GetObjectName(EDITED_GAME, WIN_OBJECT(condition)))
/* Win-condition kinds 1 and 2 are WIN_SWITCH_ON / WIN_SWITCH_OFF
 * (wwdiy/microgame.h); 3 is not named there. */
#define WIN_KIND_3 3
#define NO_OBJECT 0xf

/* A text string buffer (InitTextStringBuffer): text is the built string. */
struct Message {
    unsigned state;
    const char *text;
    u8 buffer[0x44];
};

extern "C" {
extern u8 gMessageBank[];
extern u8 gSaveManagerHigh[];
extern u8 gEditorSpaceText[];  /* the string " " */
extern u8 target_021a0a50[];  /* probably a font (MeasureTextLine) */
void ProcessScriptOperandWidth(void);
void MemClear(void *buf, s32 size);
void *GetMessageString(void *bank, s32 id);
void InitTextStringBuffer(Message *message);
void FreeTextStringBuffer(Message *message);
void SetMessageArg(Message *message, s32 slot, s32 value);
s32 ReadRuleBits(void *bits, s32 start, s32 width);
/* Returns the object's name (see the ov017 callers). */
s32 GetObjectName(void *game, s32 object);
void ExpandTextMarkers(Message *message, void *text);
s32 DrawTaggedTextOptionallyCentered(void *a, s32 x, s32 y, s32 m, const char *text, void *fn, s32 z, s32 c);
void CopyTextUntilMarker(void *buf, void *text, s32 z);
s32 MeasureTextLine(void *font, s32 a, const char *text, s32 b);
void ShowDescriptionBalloon(void *editor, s32 x, s32 y, s32 kind);

}

/* Builds the text of a win-condition group from its first condition
 * (message arguments 0 and 1 are messageArg0 and messageArg1, argument 2 the name of the
 * condition's object): kind 1 and 2
 * use message 0x1401b7 / 0x1401b9 + `color`, kind 3 message 0x14018b, or
 * " " when its object is 15 (none). When `enabled` and there is a text,
 * draws it at (x, y) on `target` in `color`; for kind 3 it then shows the
 * description balloon (kind 1) right after the part of the text before the
 * first marker, 0x35 below y, or (kind 2) at x + 16 when there is no
 * object. Returns 2 when there was a text, else 0. The two message lookups
 * at the start have unused results. */
extern "C" s32 DrawWinConditionGroupText(u8 *editor, s32 enabled, void *condition, void *target,
                                s32 x, s32 y, u8 color, s32 messageArg0, s32 messageArg1)
{
    u8 bufA[0x80];
    u8 bufB[0x80];
    Message message;
    void *text;
    s32 object, result;

    MemClear(bufA, 0x80);
    MemClear(bufB, 0x80);
    TEXT(0x1401a8);
    TEXT(0x1401a9);
    InitTextStringBuffer(&message);
    SetMessageArg(&message, 0, messageArg0);
    SetMessageArg(&message, 1, messageArg1);
    text = 0;
    switch (WIN_KIND(condition)) {
    case WIN_KIND_3:
        object = WIN_OBJECT(condition);
        if (object >= 0 && object < NO_OBJECT) {
            text = TEXT(0x14018b);
            SET_OBJECT_NAME_ARG(&message, condition);
        } else {
            text = gEditorSpaceText;
        }
        break;
    case 1:
        text = TEXT(color + 0x1401b7);
        SET_OBJECT_NAME_ARG(&message, condition);
        break;
    case 2:
        text = TEXT(color + 0x1401b9);
        SET_OBJECT_NAME_ARG(&message, condition);
        break;
    }
    if (enabled != 0 && text != 0) {
        s32 width;
        ExpandTextMarkers(&message, text);
        width = DrawTaggedTextOptionallyCentered(target, x, y, 2, message.text, (void *)ProcessScriptOperandWidth, 0, color);
        if (WIN_KIND(condition) == WIN_KIND_3) {
            if (WIN_OBJECT(condition) != NO_OBJECT) {
                CopyTextUntilMarker(bufA, text, 0);
                ExpandTextMarkers(&message, bufA);
                s32 prefix = MeasureTextLine(target_021a0a50, 0, message.text, 0);
                ShowDescriptionBalloon(editor, (s16)(prefix + (width + 0x10)), (s16)(y + 0x35), 1);
            } else {
                ShowDescriptionBalloon(editor, (s16)(x + 0x10), (s16)(y + 0x35), 2);
            }
        }
    }
    result = text ? 2 : 0;
    FreeTextStringBuffer(&message);
    return result;
}
