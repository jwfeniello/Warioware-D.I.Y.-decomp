/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawObjectSlotPreview ov019_021f1960_usa_linear_guards
#define DrawGlyphWithDefault target_01ff8724
#define GetSpriteTileNumber target_0200aa84
#define IsObjectSlotUsed target_02030964
#define DrawObjectSlotIconToCanvas target_0202cce8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

extern s32 GetSpriteTileNumber(void *);
extern s32 IsObjectSlotUsed(s32, s32);
extern u8 target_021cb850[];
extern void DrawGlyphWithDefault(void *, s32, s32);
extern void DrawObjectSlotIconToCanvas(s32, void *, s32, s32);

void DrawObjectSlotPreview(s32 arg0, void * arg1, s32 arg2, void * arg3, s32 arg4) {
    u32 value0;
    s32 result1;
    u32 value2;
    s32 result3;
    s16 value4;
    value0 = *(u32 *)(((u32)target_021cb850));
    result1 = IsObjectSlotUsed(value0, arg2);
    if (((u32)(result1) == (u32)(0))) {
        return;
    }
    value2 = *(u32 *)(((u32)target_021cb850));
    DrawObjectSlotIconToCanvas(value2, (void *)(((u32)arg1)), arg2, ((u32)arg3));
    result3 = GetSpriteTileNumber((void *)((arg4 + 0xc8)));
    value4 = *(s16 *)((arg4 + 0x16c));
    if (((u32)((value4 & 0x10u)) != (u32)(0))) {
        DrawGlyphWithDefault((void *)(((u32)arg1)), 0x18u, (result3 << 7));
        return;
    }
    DrawGlyphWithDefault((void *)(((u32)arg1)), 0x28u, (result3 << 7));
    return;
}

