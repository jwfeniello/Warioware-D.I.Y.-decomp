/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateButtonWithSound ov019_021f0008_usa_m2c_stackargs_sweep_sp2p4_natural
#define HandleEditorButtonRelease ov019_021f0064_usa_m2c_stackargs_sweep_sp2p4_natural
#define HandleEditorButtonPress ov019_021f019c_usa_m2c_stackargs_sweep_sp2p4_byte
#define DynamicCast target_020b6384
#define PlaySoundEffect target_02005ba4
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
extern s32 target_020c0544;
extern s32 target_020c0588;
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
void PlaySoundEffect(void *, s32);
void SetEntryAnimation(void *, s32, s32);

void ActivateButtonWithSound(s32 arg0, void *arg1) {
    void *var_r1;

    var_r1 = arg1;
    if (var_r1 != NULL) {
        var_r1 = (void *) DynamicCast((s32 *) var_r1, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r1 != NULL) {
        SetEntryAnimation(var_r1, 0, 1);
    }
    PlaySoundEffect(arg0 + 0x29D8, 0xD9);
}

void HandleEditorButtonRelease(s32 arg0, void *arg1) {
    void *var_r1;

    var_r1 = arg1;
    if (((u32) (M2C_FIELD(var_r1, u8 *, 0x21) << 0x19) >> 0x1F) == 0) {
        return;
    }
    if (var_r1 != NULL) {
        var_r1 = (void *) DynamicCast((s32 *) var_r1, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r1 != NULL) {
        SetEntryAnimation(var_r1, 0, 0);
    }
    PlaySoundEffect(arg0 + 0x29D8, 0xDA);
}

void HandleEditorButtonPress(void *arg0, void *arg1) {
    void *var_r1;

    var_r1 = arg1;
    if (((u32) (M2C_FIELD(arg0, u8 *, 0x1DC89) << 0x19) >> 0x1F) != 0) {
        return;
    }
    if (var_r1 != NULL) {
        var_r1 = (void *) DynamicCast((s32 *) var_r1, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r1 != NULL) {
        SetEntryAnimation(var_r1, 0, 1);
    }
    PlaySoundEffect(((void *)arg0) + 0x29D8, 0xD9);
}

