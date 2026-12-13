/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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
M2C_UNK target_01ff87cc();
M2C_UNK target_0200904c();
extern M2C_UNK target_021a17d0;
extern M2C_UNK target_021a17e4;
extern M2C_UNK target_021a1820;
extern M2C_UNK target_021a1834;
extern M2C_UNK target_021e2be8;
extern M2C_UNK target_021e2c84;
void target_021e2a7c();

void ov000_021e1d58_eur_m2c_tables_sweep_sp2p4_array5(void *arg0, s32 arg1) {
    target_021e2a7c(arg0, 0x14, *(u32 *)((u8 *)&target_021e2c84 + ((arg1 * 4))));
    target_01ff87cc((void *) ((*(u32 *)((u8 *)&target_021e2be8 + ((arg1 * 4))) * 0x28) + (s32) (arg0 + 0x24E8)), 0x14, 0);
    target_0200904c(&target_021a17d0, 0, (void *) ((arg1 * 0x14) + (s32) (arg0 + 0x28D0)));
}

void ov000_021e1dc4_eur_m2c_tables_sweep_sp2p4_array5(void *arg0, s32 arg1) {
    target_021e2a7c(arg0, 0x24, *(u32 *)((u8 *)&target_021e2c84 + ((arg1 * 4))));
    target_01ff87cc((void *) ((*(u32 *)((u8 *)&target_021e2be8 + ((arg1 * 4))) * 0x28) + (s32) (arg0 + 0x24E8)), 0x24, 0);
    target_0200904c(&target_021a1820, 0, (void *) ((arg1 * 0x14) + (s32) (arg0 + 0x28D0)));
}

void ov000_021e1e30_eur_m2c_tables_sweep_sp2p4_array5(void *arg0, s32 arg1) {
    target_021e2a7c(arg0, 0x14, *(u32 *)((u8 *)&target_021e2c84 + ((arg1 * 4))));
    target_01ff87cc((void *) ((*(u32 *)((u8 *)&target_021e2be8 + ((arg1 * 4))) * 0x28) + (s32) (arg0 + 0x24E8)), 0x15, 0);
    target_0200904c(&target_021a17e4, 0, (void *) ((arg1 * 0x14) + (s32) (arg0 + 0x28D0)));
}

void ov000_021e1e9c_eur_m2c_tables_sweep_sp2p4_array5(void *arg0, s32 arg1) {
    target_021e2a7c(arg0, 0x24, *(u32 *)((u8 *)&target_021e2c84 + ((arg1 * 4))));
    target_01ff87cc((void *) ((*(u32 *)((u8 *)&target_021e2be8 + ((arg1 * 4))) * 0x28) + (s32) (arg0 + 0x24E8)), 0x25, 0);
    target_0200904c(&target_021a1834, 0, (void *) ((arg1 * 0x14) + (s32) (arg0 + 0x28D0)));
}

