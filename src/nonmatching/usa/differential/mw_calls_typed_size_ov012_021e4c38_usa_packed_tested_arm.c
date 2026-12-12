/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetControlVisibility target_0200ea20
#define GetMessageString target_0200c3cc
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define DrawGlyphWithDefault target_01ff8724
#define FillTilemapRange target_02008e20
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define SetModeIfChanged target_020176c4
#define DrawSpriteText_020376c4 target_020376c4
#define DrawEditorPromptBackground target_02038ca0
#define RenderObjectThumbnail target_021e75e4
#define UpdateObjectCapacityAnimation target_021e94fc
#define UpdateSlotCountDigits target_021e95a0
#define GetSpriteTileNumber target_0200aa84
#define GetObjectNameString target_02031018
#define GetObjectAnimationByte16 target_02031458
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)


M2C_UNK ConstructImageBuffer();
M2C_UNK DestructImageBuffer();
M2C_UNK InitCanvasSurface();
M2C_UNK FillBufferRange();
M2C_UNK DrawGlyphWithDefault();
M2C_UNK FillTilemapRange();
M2C_UNK SetControlVisibility();
M2C_UNK MoveWidgetToAbsolutePositionAlt();
M2C_UNK SetEntryAnimation();
M2C_UNK SetModeIfChanged();
M2C_UNK DrawSpriteText_020376c4();
M2C_UNK DrawEditorPromptBackground();
M2C_UNK RenderObjectThumbnail();
M2C_UNK target_021e896c();
M2C_UNK UpdateObjectCapacityAnimation();
M2C_UNK UpdateSlotCountDigits();
extern M2C_UNK *target_021cb850;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a2760;
extern s32 target_021a2c98;
s32 GetSpriteTileNumber();
s32 GetMessageString();
s32 GetObjectNameString();
s32 GetObjectAnimationByte16();

void ov012_021e4c38_usa_packed_v0(void *arg0) {
    struct PackedBits7_1 { unsigned char : 7; unsigned char value : 1; };
    M2C_UNK sp4;
    s32 temp_r0;
    s32 temp_r4;
    s32 var_r4;
    s32 var_r7;
    s32 var_r9;
    u8 temp_r6;
    void *temp_r5;

    ((struct PackedBits7_1 *)&(M2C_FIELD(arg0, u8 *, 0x58)))->value = 0;
    DrawEditorPromptBackground(arg0, arg0 + 0x2578, GetMessageString(&target_021a2760, 0xA0017));
    ConstructImageBuffer(&sp4);
    InitCanvasSurface(&sp4, 4, 4);
    FillBufferRange(&sp4, 0);
    temp_r6 = M2C_FIELD(arg0, u8 *, 0x5EC8);
    var_r7 = 0;
    temp_r5 = arg0 + 0x64A4;
    do {
        temp_r0 = GetObjectAnimationByte16(target_021cb850, (s32) temp_r6, var_r7);
        if (temp_r0 >= 1) {
            var_r9 = 1;
        } else {
            var_r9 = 0;
        }
        if (var_r9 != 0) {
            DrawSpriteText_020376c4(((var_r7 + 8) * 0x170) + (s32) temp_r5, GetObjectNameString(target_021cb850, temp_r6, var_r7), 0xE);
            RenderObjectThumbnail(arg0, target_021cb850, &sp4, temp_r6, var_r7);
            DrawGlyphWithDefault(&sp4, 0x18, GetSpriteTileNumber(((var_r7 + 4) * 0x170) + (s32) temp_r5 + 0xC8) << 7);
        }
        SetControlVisibility((void *) ((var_r7 * 0x170) + (s32) temp_r5), var_r9);
        SetControlVisibility((void *) (((var_r7 + 4) * 0x170) + (s32) temp_r5), var_r9);
        SetControlVisibility((void *) (((var_r7 + 8) * 0x170) + (s32) temp_r5), var_r9);
        SetControlVisibility((void *) (((var_r7 + 0xC) * 0x170) + (s32) temp_r5), var_r9);
        temp_r4 = (var_r7 + 0x10) * 0x170;
        SetControlVisibility(temp_r5 + temp_r4, var_r9);
        SetControlVisibility((void *) (((var_r7 + 0x14) * 0x170) + (s32) temp_r5), var_r9);
        SetControlVisibility((void *) (((var_r7 + 0x18) * 0x170) + (s32) temp_r5), var_r9);
        SetEntryAnimation(temp_r5 + temp_r4, 0, temp_r0);
        var_r7 += 1;
    } while (var_r7 < 4);
    var_r4 = 0;
    do {
        UpdateSlotCountDigits(arg0, var_r4);
        var_r4 += 1;
    } while (var_r4 < 4);
    UpdateObjectCapacityAnimation(arg0);
    SetControlVisibility(arg0 + 0x47A4, 0);
    SetControlVisibility(arg0 + 0x63CC, 1);
    target_021e896c(arg0, target_021a2c98, 1);
    MoveWidgetToAbsolutePositionAlt(arg0 + 0xD6F4, 8, 0, 8, 4);
    FillTilemapRange(&target_021a0ad0, 0);
    SetModeIfChanged(arg0 + 0x22E4, GetMessageString(&target_021a2760, 0xB0002));
    DestructImageBuffer(&sp4);
}

