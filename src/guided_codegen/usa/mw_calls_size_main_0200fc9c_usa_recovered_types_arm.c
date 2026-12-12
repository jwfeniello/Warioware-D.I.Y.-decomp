/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CastAndDispatchObject main_0200fc9c_usa_recovered_types
#define SetWidgetSpritePriority target_0200a90c
#define DynamicCast target_020b6384
#define UpdateWidgetScrollYMotionAlt target_0200f6b4
#define GetVectorElementPtr target_0200ffe0
#define SetEntryAnimation target_02011960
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


 SetWidgetSpritePriority();
 UpdateWidgetScrollYMotionAlt();
 GetVectorElementPtr();
 SetEntryAnimation();
extern M2C_UNK target_020c0544;
extern M2C_UNK target_020c0588;
extern s32 DynamicCast();

void CastAndDispatchObject(void *arg0, s32 arg1) {
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r1_3;
    s32 temp_r2;
    s32 temp_r2_2;
    s32 temp_r2_3;
    s32 var_r0;

    var_r0 = arg1;
    if (arg1 != 0) {
        var_r0 = DynamicCast((s32 *) var_r0, (s32) &target_020c0544, (s32) &target_020c0588, -1);
    }
    if (var_r0 == 0) {
        return;
    }
    temp_r2 = M2C_FIELD(arg1, s32 *, 0xC);
    if (temp_r2 <= 0x10000) {
        temp_r1 = ((s32) (temp_r2 + ((u32) (temp_r2 >> 4) >> 0x1B)) >> 5) + 0x1000;
        M2C_FIELD(var_r0, s32 *, 0xD4) = temp_r1;
        M2C_FIELD(var_r0, s32 *, 0xD8) = temp_r1;
    } else if (temp_r2 <= 0x18000) {
        temp_r1_2 = temp_r2 - 0x10000;
        temp_r2_2 = temp_r1_2 * temp_r1_2;
        temp_r2_3 = (s32) (temp_r2_2 + ((u32) (temp_r2_2 >> 0xB) >> 0x14)) >> 0xC;
        temp_r1_3 = 0x1800 - ((s32) (temp_r2_3 + ((u32) (temp_r2_3 >> 6) >> 0x19)) >> 7);
        M2C_FIELD(var_r0, s32 *, 0xD4) = temp_r1_3;
        M2C_FIELD(var_r0, s32 *, 0xD8) = temp_r1_3;
    } else if (temp_r2 >= 0x20000) {
        M2C_FIELD(arg1, s32 *, 0xC) = (s32) (temp_r2 - 0x20000);
    }
    SetWidgetSpritePriority(var_r0 + 0xC8);
}
