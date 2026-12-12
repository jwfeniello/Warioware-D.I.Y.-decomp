/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSpriteTileOffsetForEngine main_020168f8_usa_m2c_stackargs_sweep_sp2p4_natural_s
#define UploadSpriteTilesToVram target_020087c8
#define GetSpriteTileOffset target_02016d7c
#define GetMainSpriteTileOffset target_02016e48
#define GetSubSpriteTileOffset target_02016ef8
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
s32 GetSpriteTileOffset(void *);
s32 GetMainSpriteTileOffset(void *);
s32 GetSubSpriteTileOffset(void *);
void UploadSpriteTilesToVram(s32, s32, s32, s32, u32 *);

void GetSpriteTileOffsetForEngine(void *arg0) {
    u32 *outgoing_0;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r6;
    void *temp_r1;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    temp_r1 = M2C_FIELD(arg0, void **, 0);
    if ((temp_r1 != NULL) && (M2C_FIELD(temp_r1, s32 *, 4) != 0)) {
        if ((M2C_FIELD(arg0, s32 *, 4) & 0x30) == 0x30) {
            temp_r6 = GetMainSpriteTileOffset(arg0);
            temp_r0 = GetSubSpriteTileOffset(arg0);
            temp_r3 = M2C_FIELD(arg0, void **, 0);
            outgoing_0 = 0;
            UploadSpriteTilesToVram((M2C_FIELD(arg0, s32 *, 4) & ~0x30) | 0x10, M2C_FIELD(temp_r3, s32 *, 4), temp_r6, M2C_FIELD(temp_r3, s32 *, 8), outgoing_0);
            temp_r3_2 = M2C_FIELD(arg0, void **, 0);
            outgoing_0 = 0;
            UploadSpriteTilesToVram((M2C_FIELD(arg0, s32 *, 4) & ~0x30) | 0x20, M2C_FIELD(temp_r3_2, s32 *, 4), temp_r0, M2C_FIELD(temp_r3_2, s32 *, 8), outgoing_0);
            return;
        }
        temp_r0_2 = GetSpriteTileOffset(arg0);
        temp_r3_3 = M2C_FIELD(arg0, void **, 0);
        outgoing_0 = 0;
        UploadSpriteTilesToVram(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(temp_r3_3, s32 *, 4), temp_r0_2, M2C_FIELD(temp_r3_3, s32 *, 8), outgoing_0);
    }
}

