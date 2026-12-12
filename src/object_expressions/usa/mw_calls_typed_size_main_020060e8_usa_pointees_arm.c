/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSoundBuffer main_020060e8_usa_pointees
#define LoadFile target_02001304
#define AllocWithFlags target_02002730
#define SetSoundParamsLocked target_0208f148
#define MemFill32 target_02095568
#define StopSoundAndFreeBuffer target_020061c8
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


M2C_UNK * LoadFile();
M2C_UNK * AllocWithFlags();
M2C_UNK SetSoundParamsLocked();
M2C_UNK MemFill32();
extern M2C_UNK target_020b7508;
extern M2C_UNK target_020bff18;
extern M2C_UNK target_020bff34;
void StopSoundAndFreeBuffer();

s32 LoadSoundBuffer(void *arg0, s32 arg1) {
    M2C_UNK *temp_r0;
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r0_3;

    StopSoundAndFreeBuffer();
    if ((arg1 < 0) || (arg1 >= 6)) {
        return 0;
    }
    SetSoundParamsLocked(*(u32 *)((u8 *)&target_020b7508 + ((arg1 * 4))), arg0 + 0xD50E8);
    M2C_FIELD(arg0, s32 *, 0xD50E8) = 0;
    switch (arg1) {
    default:
        break;
    case 0:
    case 5:
        temp_r0 = AllocWithFlags(0x8000);
        M2C_FIELD(arg0, M2C_UNK **, 0xD502C) = temp_r0;
        M2C_FIELD(arg0, M2C_UNK **, 0xD50F0) = temp_r0;
        M2C_FIELD(arg0, void **, 0xD50F4) = (void *) (((u8 *)(M2C_FIELD(arg0, M2C_UNK **, 0xD502C)) + 0x4000));
        MemFill32(0, M2C_FIELD(arg0, M2C_UNK **, 0xD502C), 0x8000U);
        break;
    case 3:
        temp_r0_2 = LoadFile(&target_020bff18);
        M2C_FIELD(arg0, M2C_UNK **, 0xD502C) = temp_r0_2;
        M2C_FIELD(arg0, M2C_UNK **, 0xD50F0) = temp_r0_2;
        break;
    case 4:
        temp_r0_3 = LoadFile(&target_020bff34);
        M2C_FIELD(arg0, M2C_UNK **, 0xD502C) = temp_r0_3;
        M2C_FIELD(arg0, M2C_UNK **, 0xD50F0) = temp_r0_3;
        break;
    }
    return 1;
}

