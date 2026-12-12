/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaySoundEffectFromField1180 main_0203411c_usa_m2c_consensus_sweep_sp2p4_byte
#define PlaySoundEffectFromField1182 main_02034144_usa_m2c_consensus_sweep_sp2p4_byte
#define PlaySoundEffect target_02005ba4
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
void PlaySoundEffect(void *, s32);

void PlaySoundEffectFromField1180(void *arg0) {
    s16 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s16 *, 0x1180);
    if (temp_r1 == -1) {
        return;
    }
    PlaySoundEffect(((void *)arg0) + 0x10D0, (s32) temp_r1);
}

void PlaySoundEffectFromField1182(void *arg0) {
    s16 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s16 *, 0x1182);
    if (temp_r1 == -1) {
        return;
    }
    PlaySoundEffect(((void *)arg0) + 0x10D0, (s32) temp_r1);
}

