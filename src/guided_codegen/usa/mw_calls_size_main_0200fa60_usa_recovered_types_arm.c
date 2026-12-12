/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisableCastSpriteFlag main_0200fa60_usa_recovered_types
#define SetEntryAnimation target_02011960
#define DynamicCast target_020b6384
#define SetWidgetSpritePriority target_0200a90c
#define UpdateWidgetScrollYMotionAlt target_0200f6b4
#define GetVectorElementPtr target_0200ffe0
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

void DisableCastSpriteFlag(void *arg0, s32 arg1) {
    s32 var_r0;

    if (((u32) (M2C_FIELD(arg1, u8 *, 0x21) << 0x19) >> 0x1F) == 0) {
        return;
    }
    var_r0 = arg1;
    if (arg1 != 0) {
        var_r0 = DynamicCast((s32 *) var_r0, (s32) &target_020c0544, (s32) &target_020c0588, -1);
    }
    if (var_r0 == 0) {
        return;
    }
    SetEntryAnimation((void *) var_r0, (s32) M2C_FIELD(arg1, u8 *, 0xBC), 0);
}
