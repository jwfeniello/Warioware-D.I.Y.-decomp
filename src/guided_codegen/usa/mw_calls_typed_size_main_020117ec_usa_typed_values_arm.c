/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSpriteAnimationNode main_020117ec_usa_typed_values
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateSpriteIfActive target_02009ecc
#define AdvanceAnimationIfActive target_0200e344
#define GetArrayElement16 target_02088374
#define UpdateNodeIfChanged target_02089b1c
#define ConstructMenuControlBase target_0200fe84
#define AttachChildToVector_02010eb0 target_02010eb0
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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c0808;
extern s32 UpdateSpriteIfActive();
extern s32 SetSpriteAnimationIndex();
extern s32 AdvanceAnimationIfActive();
extern s32 ConstructMenuControlBase();
extern s32 AttachChildToVector_02010eb0();
extern s32 GetArrayElement16();
extern s32 UpdateNodeIfChanged();
extern s32 target_020c050c;

void UpdateSpriteAnimationNode(void *arg0, s32 arg1) {
    s16 temp_r5;
    s32 var_r2;
    u16 *temp_r0;
    u16 temp_r1;
    u16 temp_r5_2;
    u32 var_r3;

    UpdateSpriteIfActive(arg0 + 0xC8);
    if (M2C_FIELD(arg0, s32 *, 0x48) == 0) {
        return;
    }
    temp_r5 = M2C_FIELD(arg0, s16 *, 0x34);
    AdvanceAnimationIfActive(arg0, arg1);
    if ((M2C_FIELD(arg0, s16 *, 0x34) != temp_r5) && (M2C_FIELD(arg0, s16 *, 0x36) != -1)) {
        M2C_FIELD(arg0, s32 *, 0x100) = 0;
        M2C_FIELD(arg0, s32 *, 0xF0) = 0;
        if (((u32) (M2C_FIELD(arg0, u8 *, 0x40) << 0x1D) >> 0x1F) == 0) {
            SetSpriteAnimationIndex(arg0 + 0xC8, M2C_FIELD(arg0, s16 *, 0x36));
            return;
        }
        M2C_FIELD(arg0, s32 *, 0x100) = 3;
        SetSpriteAnimationIndex(arg0 + 0xC8, M2C_FIELD(arg0, s16 *, 0x36));
        temp_r0 = (u16 *) GetArrayElement16(M2C_FIELD(arg0, void **, 0xE4), (u32) (u16) M2C_FIELD(arg0, s16 *, 0x36));
        var_r2 = 0;
        var_r3 = 0;
        temp_r5_2 = M2C_FIELD(temp_r0, u16 *, 0);
        while (var_r3 < (u32) temp_r5_2) {
            temp_r1 = M2C_FIELD((M2C_FIELD(temp_r0, s32 *, 0xC) + (var_r3 * 8)), u16 *, 4);
            var_r3 += 1;
            var_r2 += temp_r1;
        }
        UpdateNodeIfChanged(arg0 + 0xE8, var_r2 << 0xC);
    }
}
