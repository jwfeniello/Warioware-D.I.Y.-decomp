/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSoundEditorPanelControls main_0204b8f8_usa_stores
#define DynamicCast target_020b6384
#define SetSoundEditorFlagAndControlVisibility target_021ebfec
#define SetSoundPanelButtonState target_021ebfc8
#define InitScriptSubobject32BC target_021ec014
#define ResolveScriptVariableOperandU8 target_0204c6d4_a4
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


extern s32 target_020c0544;
extern s32 target_020c165c;
extern s32 target_020c27c8;
extern u32 target_021cc99c;
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
u8  ResolveScriptVariableOperandU8(void **, u8 *, u32 *, s32);
void SetSoundPanelButtonState(void *, u8);
void SetSoundEditorFlagAndControlVisibility(void *, s8);
void InitScriptSubobject32BC(void **);

u32 InitSoundEditorPanelControls(void **arg0) {
    u8 sp0;
    s32 *var_r0;
    s32 *var_r0_2;
    s32 *var_r0_3;
    s32 *var_r0_4;
    s32 *var_r0_5;
    s32 *var_r5;
    s32 *var_r5_2;

    if (M2C_FIELD(arg0, u8 *, 0xD5) == 0) {
        M2C_FIELD(arg0, u8 *, 0xD5) = 1U;
        sp0 = 0;
        ResolveScriptVariableOperandU8(arg0, &sp0, &target_021cc99c, 0);
        var_r0 = M2C_FIELD(arg0, s32 **, 8);
        if (var_r0 != NULL) {
            var_r0 = (s32 *) DynamicCast(var_r0, &target_020c0544, &target_020c165c, -1);
        }
        if (var_r0 != NULL) {
            switch (sp0) {
            default:
                break;
            case 0:
                M2C_FIELD(M2C_FIELD(var_r0, s32 *, 0), M2C_UNK (**)(), 0x48)(var_r0);
                M2C_FIELD(arg0, s32 *, 0xC) = 0;
                break;
            case 1:
                M2C_FIELD(M2C_FIELD(var_r0, s32 *, 0), M2C_UNK (**)(), 0x4C)(var_r0);
                M2C_FIELD(arg0, s32 *, 0xC) = 0;
                break;
            case 2:
                M2C_FIELD(M2C_FIELD(var_r0, s32 *, 0), M2C_UNK (**)(), 0x54)(var_r0);
                M2C_FIELD(arg0, s32 *, 0xC) = 0x10000;
                break;
            case 3:
                M2C_FIELD(var_r0, s8 *, 0x24C4) = 1;
                M2C_FIELD(arg0, s32 *, 0xC) = 0x10000;
                break;
            case 4:
                M2C_FIELD(var_r0, s8 *, 0x24C4) = 0;
                M2C_FIELD(arg0, s32 *, 0xC) = 0x10000;
                break;
            case 5:
                var_r0_2 = M2C_FIELD(arg0, s32 **, 8);
                if (var_r0_2 != NULL) {
                    var_r0_2 = (s32 *) DynamicCast(var_r0_2, &target_020c0544, &target_020c27c8, -1);
                }
                if (var_r0_2 != NULL) {
                    SetSoundPanelButtonState(var_r0_2, 1U);
                }
                M2C_FIELD(arg0, s32 *, 0xC) = 0x10000;
                break;
            case 6:
                var_r0_3 = M2C_FIELD(arg0, s32 **, 8);
                if (var_r0_3 != NULL) {
                    var_r0_3 = (s32 *) DynamicCast(var_r0_3, &target_020c0544, &target_020c27c8, -1);
                }
                if (var_r0_3 != NULL) {
                    SetSoundPanelButtonState(var_r0_3, 0U);
                }
                M2C_FIELD(arg0, s32 *, 0xC) = 0x10000;
                break;
            case 7:
                var_r0_4 = M2C_FIELD(arg0, s32 **, 8);
                if (var_r0_4 != NULL) {
                    var_r0_4 = (s32 *) DynamicCast(var_r0_4, &target_020c0544, &target_020c27c8, -1);
                }
                if (var_r0_4 != NULL) {
                    SetSoundEditorFlagAndControlVisibility(var_r0_4, 0);
                }
                M2C_FIELD(arg0, s32 *, 0xC) = 0;
                break;
            case 8:
                var_r0_5 = M2C_FIELD(arg0, s32 **, 8);
                if (var_r0_5 != NULL) {
                    var_r0_5 = (s32 *) DynamicCast(var_r0_5, &target_020c0544, &target_020c27c8, -1);
                }
                if (var_r0_5 != NULL) {
                    SetSoundEditorFlagAndControlVisibility(var_r0_5, 1);
                }
                M2C_FIELD(arg0, s32 *, 0xC) = 0;
                break;
            case 9:
                var_r5 = M2C_FIELD(arg0, s32 **, 8);
                if (var_r5 != NULL) {
                    var_r5 = (s32 *) DynamicCast(var_r5, &target_020c0544, &target_020c27c8, -1);
                }
                if (var_r5 != NULL) {
                    SetSoundEditorFlagAndControlVisibility(var_r5, 0);
                    InitScriptSubobject32BC((void **) var_r5);
                }
                M2C_FIELD(arg0, s32 *, 0xC) = 0x10000;
                break;
            case 10:
                var_r5_2 = M2C_FIELD(arg0, s32 **, 8);
                if (var_r5_2 != NULL) {
                    var_r5_2 = (s32 *) DynamicCast(var_r5_2, &target_020c0544, &target_020c27c8, -1);
                }
                if (var_r5_2 != NULL) {
                    SetSoundEditorFlagAndControlVisibility(var_r5_2, 1);
                    InitScriptSubobject32BC((void **) var_r5_2);
                }
                M2C_FIELD(arg0, s32 *, 0xC) = 0x10000;
                break;
            }
        }
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0xC) >= 0x10000) return (M2C_FIELD(arg0, u8 *, 0xD5) = 0);
    return 0;
}

