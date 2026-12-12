/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmAllEntriesAndPlaySound ov004_021e7c28_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfirmEntriesState target_021e6478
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
void PlaySoundEffect(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void ConfirmEntriesState(void *);

void ConfirmAllEntriesAndPlaySound(void *arg0, void *arg1) {
    s32 outgoing_0;
    s32 var_r9;

    if (((u32) (M2C_FIELD(arg1, u8 *, 0x21) << 0x19) >> 0x1F) == 0) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x2B49) = 0;
    var_r9 = 1;
    do {
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, (void *) ((var_r9 * 0x170) + (s32) (arg0 + 0x18630)), M2C_FIELD(arg0, u8 *, 0x2B72), 0, outgoing_0);
        var_r9 += 1;
    } while (var_r9 <= 0xA);
    ConfirmEntriesState(arg0);
    PlaySoundEffect(arg0 + 0x120, 0x2D);
    StopSoundHandle_02005be0(arg0 + 0x128, 0);
}

