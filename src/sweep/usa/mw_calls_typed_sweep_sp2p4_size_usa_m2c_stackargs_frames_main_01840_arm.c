/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMenuSubPageEntry main_02040e78_usa_m2c_stackargs_sweep_sp2p4_frame_118_s
#define DrawAlignedSpriteLabel target_02041598
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define ConfigureSceneControlText target_0204128c
#define DrawTwoLineTextPreview target_020416b0
#define FormatRecordLabelText target_02042e48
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
void SetControlVisibility(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void ConfigureSceneControlText(void *, void *);
void DrawAlignedSpriteLabel(void *, M2C_UNK *, M2C_UNK *, s32, s32, u8, u8, u8, u8, u8);
void DrawTwoLineTextPreview(void *, void *, s32);
void FormatRecordLabelText(M2C_UNK *, void *, s32);

void DrawMenuSubPageEntry(void *arg0, void *arg1, s32 arg2) {
    struct {
        s32 sp18;
        u8 pad_1c[252];
    } frame;
    u8 outgoing_14;
    u8 outgoing_10;
    u8 outgoing_c;
    u8 outgoing_8;
    u8 outgoing_4;
    s32 outgoing_0;

    s32 *temp_r0;
    s32 var_r1;
    void *temp_r0_2;

    if (arg1 != NULL) {
        if (M2C_FIELD(arg0, s32 **, 0x220) != NULL) {
            M2C_FIELD(arg1, s8 *, 0x34) = 0;
            outgoing_0 = 2;
            outgoing_4 = 0xE;
            outgoing_8 = 0;
            outgoing_c = 0;
            outgoing_10 = 0;
            outgoing_14 = 0;
            DrawAlignedSpriteLabel(arg0, M2C_FIELD(arg0, s32 **, 0x220), arg1 + 0x1C, 0xC, outgoing_0, outgoing_4, outgoing_8, outgoing_c, outgoing_10, outgoing_14);
        }
        temp_r0 = M2C_FIELD(arg0, s32 **, 0x22C);
        if (temp_r0 != NULL) {
            if (M2C_FIELD(arg1, u8 *, 0xA5) == 0) {
                var_r1 = 1;
            } else {
                var_r1 = 0;
            }
            SetControlVisibility(temp_r0, var_r1);
            M2C_FIELD(arg1, s8 *, 0x47) = 0;
            FormatRecordLabelText(&frame.sp18, arg1 + 0x35, M2C_FIELD(arg0, s32 *, 0x1C8));
            outgoing_0 = 4;
            outgoing_4 = 0xE;
            outgoing_8 = 0;
            outgoing_c = 0;
            outgoing_10 = 0;
            outgoing_14 = 1;
            DrawAlignedSpriteLabel(arg0, M2C_FIELD(arg0, s32 **, 0x22C), &frame.sp18, 8, outgoing_0, outgoing_4, outgoing_8, outgoing_c, outgoing_10, outgoing_14);
        }
        temp_r0_2 = M2C_FIELD(arg0, void **, 0x230);
        if (temp_r0_2 != NULL) {
            SetEntryAnimation(temp_r0_2, 0, M2C_FIELD(arg0, s32 *, 0x1C8) + (M2C_FIELD(arg1, u8 *, 0xA5) * 3));
        }
        M2C_FIELD(arg1, s8 *, 0xA3) = 0;
        DrawTwoLineTextPreview(arg0, arg1 + 0x5B, 1);
        M2C_FIELD(arg0, s32 *, 0x1CC) = arg2;
        ConfigureSceneControlText(arg0, arg1);
    }
}

