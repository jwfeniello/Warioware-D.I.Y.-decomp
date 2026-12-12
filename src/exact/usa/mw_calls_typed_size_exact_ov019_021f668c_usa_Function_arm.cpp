/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRuleParameterText ov019_021f668c_usa_Function
#define ReadRuleBits target_0202d690
#define SetMessageArg target_0200c250
#define MemClear target_020b68d0
#define ExpandTextMarkers target_0200c084
#define ShowDescriptionBalloon target_021f8fe4
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define ClearObjectNameEntry target_02030f94
#define ProcessScriptOperandWidth target_0200b9d8
#define InitTextStringBuffer target_0200c034
#define FreeTextStringBuffer target_0200c05c
#define DrawTaggedTextOptionallyCentered target_0200bfd4
#define CopyTextUntilMarker target_0200b574
#define MeasureTextLine target_0200b678
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

#define TEXT(id) GetMessageString(gMessageBank, (id))
#define FIELD(st, o) (*(s32 *)((u8 *)(st) + (o)))
#define SET_COUNT_ARG(st, a2) \
    SetMessageArg((st), 2, ClearObjectNameEntry(*(void **)(target_021cad24 + 0xb2c), ReadRuleBits((a2), 4, 4)))

extern "C" {
extern u8 gMessageBank[];
extern u8 target_021cad24[];
extern u8 target_0220f360[];
extern u8 target_021a0a50[];
void ProcessScriptOperandWidth(void);
void MemClear(void *buf, s32 size);
void *GetMessageString(void *t, s32 id);
void InitTextStringBuffer(void *st);
void FreeTextStringBuffer(void *st);
void SetMessageArg(void *st, s32 slot, s32 v);
s32 ReadRuleBits(void *p, s32 off, s32 bits);
s32 ClearObjectNameEntry(void *p, s32 v);
void ExpandTextMarkers(void *st, void *text);
s32 DrawTaggedTextOptionallyCentered(void *a, s32 x, s32 y, s32 m, s32 s0, void *fn, s32 z, s32 c);
void CopyTextUntilMarker(void *buf, void *text, s32 z);
s32 MeasureTextLine(void *font, s32 a, s32 s, s32 b);
void ShowDescriptionBalloon(void *self, s32 x, s32 y, s32 kind);

s32 DrawRuleParameterText(u8 *self, s32 enabled, void *data, void *target,
                                s32 x, s32 y, u8 color, s32 arg7, s32 arg8)
{
    u8 bufA[0x80];
    u8 bufB[0x80];
    u8 st[0x4c];
    void *text;
    s32 k, result;

    MemClear(bufA, 0x80);
    MemClear(bufB, 0x80);
    TEXT(0x1401a8);
    TEXT(0x1401a9);
    InitTextStringBuffer(st);
    SetMessageArg(st, 0, arg7);
    SetMessageArg(st, 1, arg8);
    text = 0;
    switch (ReadRuleBits(data, 0, 4)) {
    case 3:
        k = ReadRuleBits(data, 4, 4);
        if (k >= 0 && k < 0xf) {
            text = TEXT(0x14018b);
            SET_COUNT_ARG(st, data);
        } else {
            text = target_0220f360;
        }
        break;
    case 1:
        text = TEXT(color + 0x1401b7);
        SET_COUNT_ARG(st, data);
        break;
    case 2:
        text = TEXT(color + 0x1401b9);
        SET_COUNT_ARG(st, data);
        break;
    }
    if (enabled != 0 && text != 0) {
        s32 w;
        ExpandTextMarkers(st, text);
        w = DrawTaggedTextOptionallyCentered(target, x, y, 2, FIELD(st, 4), (void *)ProcessScriptOperandWidth, 0, color);
        if (ReadRuleBits(data, 0, 4) == 3) {
            if (ReadRuleBits(data, 4, 4) != 0xf) {
                CopyTextUntilMarker(bufA, text, 0);
                ExpandTextMarkers(st, bufA);
                k = MeasureTextLine(target_021a0a50, 0, FIELD(st, 4), 0);
                ShowDescriptionBalloon(self, (s16)(k + (w + 0x10)), (s16)(y + 0x35), 1);
            } else {
                ShowDescriptionBalloon(self, (s16)(x + 0x10), (s16)(y + 0x35), 2);
            }
        }
    }
    result = text ? 2 : 0;
    FreeTextStringBuffer(st);
    return result;
}
}
