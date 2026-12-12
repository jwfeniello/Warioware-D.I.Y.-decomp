/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMenuEntryBarChart main_02041490_usa_m2c_consensus_access_sweep_sp2p4_calls
#define _s32_div_f target_020b3f68
#define GetEntryTextValue target_02042d58
#define CopyClampedBufferRange target_01ff8488
#define SetControlVisibility target_0200ea20
#define DrawDateTimeSprites target_020419f4
#define LayoutMenuPanelBackground target_02042078
#define DrawBarChart target_020427e8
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
extern M2C_UNK target_021cad24;
extern s32 target_021a2d24;
s32 _s32_div_f();
u16 GetEntryTextValue();
void CopyClampedBufferRange();
void SetControlVisibility();
void DrawDateTimeSprites();
void LayoutMenuPanelBackground();
void DrawBarChart();

void DrawMenuEntryBarChart(void *arg0, s32 *arg1, s32 *arg2, s32 arg3) {
    s32 *var_r6;
    s32 temp_r9;
    s32 var_r1;
    s32 var_r5;
    u16 temp_r4;
    void *temp_r0;

    var_r6 = arg2;
    var_r5 = arg3;
    if (arg1 == NULL) {
        return;
    }
    if (M2C_FIELD(arg0, s32 *, 0x1CC) != -1) {
        if (var_r6 == NULL) {
            var_r6 = &target_021a2d24;
        }
        if (var_r5 == -1) {
            var_r5 = M2C_FIELD(&target_021cad24, s32 *, 0xB14);
        }
        temp_r4 = GetEntryTextValue(arg0, arg1, var_r6, var_r5);
        temp_r0 = M2C_FIELD(arg0, void **, 0x2AC);
        if (temp_r0 != NULL) {
            temp_r9 = M2C_FIELD(var_r6, u16 *, 0x26) - temp_r4;
            if ((temp_r9 > 0) && (temp_r9 < 0x54)) {
                var_r1 = 1;
            } else {
                var_r1 = 0;
            }
            SetControlVisibility(temp_r0, var_r1);
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x2AC), s8 *, 0xBC) = (s8) _s32_div_f(temp_r9, 7);
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x2AC), s16 *, 0x16) = 0xC0;
        }
        DrawDateTimeSprites(arg0, arg0 + 0x294, (s32) temp_r4, 0U, 0);
        CopyClampedBufferRange(arg0 + 0x138, 0, M2C_FIELD(arg0, s32 *, 0x164), 0, M2C_FIELD(arg0, s32 *, 0x168));
        DrawBarChart(arg0, (s32) arg1, var_r6, M2C_FIELD(arg0, s32 *, 0x1CC), var_r5);
    }
    LayoutMenuPanelBackground(arg0);
}

