/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define SetMessageArg target_0200c250
#define ReadSignedRuleBits target_0202d6f8
#define GetMessageString target_0200c3cc
#define ExpandTextMarkers target_0200c084
#define GetObjectName target_02030f94
#define gMessageBank target_021a2760
#define MemClear target_020b68d0
#define sprintf target_020ab084
#define CopyTextUntilMarker target_0200b574
#define MeasureTextLine target_0200b678
#define ShowDescriptionBalloon target_021f8fe4
#define gSaveWriteRecord target_021cb850
#define InitTextStringBuffer target_0200c034
#define FreeTextStringBuffer target_0200c05c
#define GetRuleDescriptionMessage target_021f3ae0
#define GetObjectArtName target_02031018
#define GetEditorTimelineScale target_02206258
#define DrawTaggedTextOptionallyCentered target_0200bfd4
#define ProcessScriptOperandWidth target_0200b9d8
#define DrawRegionPreviewIcon target_02205fc4
#define gSaveManagerHigh target_021cad24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

struct TextArgs {
    u32 unk0;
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
extern "C" s32 ClampUnsigned_021e389c(s32 value, s32 min, s32 max);
extern "C" void *GetObjectName(void *table, u32 index);
extern "C" void *GetObjectArtName(void *table, u32 a, s32 b);
extern "C" s32 GetEditorTimelineScale(void *self);
extern "C" void sprintf(void *buf, const void *fmt, ...);
extern "C" void CopyTextUntilMarker(void *dst, void *src, s32 mode);
extern "C" s32 MeasureTextLine(void *font, s32 a, u8 *text, s32 b);
extern "C" s32 DrawTaggedTextOptionallyCentered(void *a, s32 b, s32 c, s32 d, u8 *text, void *cb, s32 e, s32 f);
extern "C" void ProcessScriptOperandWidth(void);
extern "C" void DrawRegionPreviewIcon(void *self, s32 a, s32 b, s32 c, s32 d, void *e, s32 f, s32 g);
extern "C" void ShowDescriptionBalloon(void *self, s32 x, s32 y, s32 kind);

extern "C" u8 gMessageBank[];
extern "C" u8 gSaveManagerHigh[];
extern "C" void *gSaveWriteRecord;
extern "C" u8 target_0220f364[];
extern "C" u8 target_0220f36c[];
extern "C" u8 target_021a0a50[];

#define TABLE_B2C (*(void **)(gSaveManagerHigh + 0xb2c))
#define SELF_768(s) (*(u32 *)((u8 *)(s) + 0x2b768))

#define FormatId(self, data, offset, buf)                                        \
    do {                                                                         \
        s32 v_ = ReadSignedRuleBits(data, offset, 8);                               \
        if (v_ < GetEditorTimelineScale(self)) {                                        \
            s32 a_ = ReadSignedRuleBits(data, offset, 8);                           \
            s32 b_ = ReadSignedRuleBits(data, offset, 8);                           \
            sprintf(buf, target_0220f364, b_ / 4 + 1, a_ % 4 + 1);       \
        } else {                                                                 \
            u8 *s_ = GetMessageString(gMessageBank, 0x1401a7);                \
            sprintf(buf, target_0220f36c, s_);                           \
        }                                                                        \
    } while (0)

extern "C" s32 ov019_021f3fd4_usa_Function(void *self, s32 enabled, void *data, void *dest,
                                           void *arg4, s32 x, s32 y, u8 kind, void *p8, void *p9)
{
    TextArgs args;
    u8 buf24[0x40];
    u8 bufB0[0x80];
    u8 buf130[0x80];
    u8 *text;
    u8 *defaultText;
    u8 *altText;
    s32 alt;
    s32 v;

    MemClear(buf130, 0x80);
    MemClear(bufB0, 0x80);
    defaultText = GetMessageString(gMessageBank, 0x1401a8);
    altText = GetMessageString(gMessageBank, 0x1401a9);
    InitTextStringBuffer(&args);
    SetMessageArg(&args, 0, p8);
    SetMessageArg(&args, 1, p9);
    text = GetRuleDescriptionMessage(self, data, kind);
    alt = ClampUnsigned_021e389c(ReadRuleBits(data, 0x34, 2), 0, 2) == 1;
    if (alt) {
        text = GetMessageString(gMessageBank, kind + 0x1401ab);
    }

    switch (ClampUnsigned_021e389c(ReadRuleBits(data, 0, 4), 0, 7)) {
    case 1:
        v = ClampUnsigned_021e389c(ReadRuleBits(data, 4, 2), 0, 2);
        if (v == 0) {
            SetMessageArg(&args, 2, GetObjectName(TABLE_B2C, SELF_768(self)));
        } else if (v != 1) {
            SetMessageArg(&args, 0, defaultText);
        }
        break;
    case 2:
        v = ClampUnsigned_021e389c(ReadRuleBits(data, 4, 8), 0, 2);
        if (v == 0) {
            if (ReadSignedRuleBits(data, 0xc, 8) == 0x41) {
                SetMessageArg(&args, 0, defaultText);
            } else {
                FormatId(self, data, 0xc, buf130);
                SetMessageArg(&args, 6, buf130);
            }
        } else if (v == 1) {
            if (ReadSignedRuleBits(data, 0xc, 8) == 0x41) {
                SetMessageArg(&args, 0, defaultText);
                ExpandTextMarkers(&args, text);
            } else {
                FormatId(self, data, 0xc, buf130);
                FormatId(self, data, 0x14, bufB0);
                SetMessageArg(&args, 6, buf130);
                SetMessageArg(&args, 7, bufB0);
            }
        } else {
            SetMessageArg(&args, 6, defaultText);
        }
        break;
    case 3:
        SetMessageArg(&args, 1, GetObjectName(gSaveWriteRecord, SELF_768(self)));
        v = ClampUnsigned_021e389c(ReadRuleBits(data, 4, 2), 0, 2);
        if (v == 0 || v == 1) {
            v = ClampUnsigned_021e389c(ReadRuleBits(data, 0x32, 2), 0, 2);
            if (v == 0) {
                if (ClampUnsigned_021e389c(ReadRuleBits(data, 6, 4), 0, 0xe) != 0xf) {
                    v = ClampUnsigned_021e389c(ReadRuleBits(data, 6, 4), 0, 0xe);
                    SetMessageArg(&args, 2, GetObjectName(gSaveWriteRecord, v));
                }
            } else if (v == 1) {
                SetMessageArg(&args, 8, altText);
            } else {
                SetMessageArg(&args, 2, defaultText);
            }
        } else {
            SetMessageArg(&args, 2, defaultText);
        }
        break;
    case 4:
        v = ClampUnsigned_021e389c(ReadRuleBits(data, 0xc, 4), 0, 0xf);
        if (v >= 0 && v < 0xf) {
            v = ClampUnsigned_021e389c(ReadRuleBits(data, 0xc, 4), 0, 0xf);
            SetMessageArg(&args, 2, GetObjectName(TABLE_B2C, v));
        }
        break;
    case 5:
        v = ClampUnsigned_021e389c(ReadRuleBits(data, 4, 8), 0, 2);
        if (v == 0) {
            if ((u32)ClampUnsigned_021e389c(ReadRuleBits(data, 0xc, 8), 0, 4) < 4) {
                v = ClampUnsigned_021e389c(ReadRuleBits(data, 0xc, 8), 0, 3);
                SetMessageArg(&args, 3, GetObjectArtName(TABLE_B2C, SELF_768(self), v));
            } else {
                SetMessageArg(&args, 3, defaultText);
            }
        } else if (v != 1) {
            SetMessageArg(&args, 3, defaultText);
        }
        break;
    }

    if (enabled != 0 && text != 0) {
        s32 width;
        s32 mark;
        s32 cross;
        s32 mode;

        ExpandTextMarkers(&args, text);
        width = DrawTaggedTextOptionallyCentered(dest, x, y, 2, args.text, (void *)ProcessScriptOperandWidth, 0, kind);
        mark = 0;
        cross = 0;
        mode = 0;
        if (!alt) {
            switch (ClampUnsigned_021e389c(ReadRuleBits(data, 0, 4), 0, 7)) {
            case 1:
                if (enabled != 0 && text != 0) {
                    v = ClampUnsigned_021e389c(ReadRuleBits(data, 4, 2), 0, 2);
                    if (v != 0 && v != 1) {
                        mark = 1;
                    }
                }
                break;
            case 2:
                v = ClampUnsigned_021e389c(ReadRuleBits(data, 4, 8), 0, 2);
                if (v == 0 || v == 1) {
                    if (ReadSignedRuleBits(data, 0xc, 8) == 0x41) {
                        mark = 1;
                        mode = 0;
                    }
                } else {
                    mark = 1;
                    mode = 6;
                }
                break;
            case 3:
                v = ClampUnsigned_021e389c(ReadRuleBits(data, 4, 2), 0, 2);
                if (v == 0 || v == 1) {
                    v = ClampUnsigned_021e389c(ReadRuleBits(data, 0x32, 2), 0, 2);
                    if (v == 0) {
                        break;
                    }
                    if (v == 1) {
                        s16 a = ReadSignedRuleBits(data, 0x28, 10);
                        s16 b = ReadSignedRuleBits(data, 0x1e, 10);
                        s16 c = ReadSignedRuleBits(data, 0x14, 10);
                        s16 d = ReadSignedRuleBits(data, 10, 10);
                        s32 w;
                        CopyTextUntilMarker(buf24, text, 8);
                        ExpandTextMarkers(&args, buf24);
                        w = MeasureTextLine(target_021a0a50, 0, args.text, 0);
                        DrawRegionPreviewIcon(self, d, c, b, a, arg4, width + w, y - 2);
                    } else {
                        mark = 1;
                        mode = 2;
                    }
                } else {
                    mark = 1;
                    mode = 2;
                }
                break;
            case 4:
                if (ClampUnsigned_021e389c(ReadRuleBits(data, 0xc, 4), 0, 0xf) == 0xf) {
                    cross = 1;
                } else if (ClampUnsigned_021e389c(ReadRuleBits(data, 0x10, 8), 0, 4) == 4) {
                    cross = 1;
                }
                break;
            case 5:
                if (ClampUnsigned_021e389c(ReadRuleBits(data, 4, 8), 0, 2) == 2) {
                    cross = 1;
                } else if (ClampUnsigned_021e389c(ReadRuleBits(data, 4, 8), 0, 2) == 0) {
                    if (ClampUnsigned_021e389c(ReadRuleBits(data, 0xc, 8), 0, 4) == 4) {
                        mark = 1;
                        mode = 3;
                    }
                }
                break;
            case 6:
                if (ClampUnsigned_021e389c(ReadRuleBits(data, 4, 8), 0, 6) == 6) {
                    cross = 1;
                }
                break;
            case 7:
                cross = 1;
                break;
            }
        }
        if (mark) {
            s32 w;
            CopyTextUntilMarker(buf130, text, mode);
            ExpandTextMarkers(&args, buf130);
            w = MeasureTextLine(target_021a0a50, 0, args.text, 0);
            ShowDescriptionBalloon(self, (s16)(w + (width + 0x10)), (s16)(y + 0x35), 1);
        }
        if (cross) {
            ShowDescriptionBalloon(self, (s16)(x + 0x10), (s16)(y + 0x35), 2);
        }
    }

    v = ClampUnsigned_021e389c(ReadRuleBits(data, 0, 4), 0, 6) == 0 ? 0 : 2;
    FreeTextStringBuffer(&args);
    return v;
}
