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


extern void target_020a61c0(void *table, int polynomial);
extern u8 target_020a6338(void *table, void *data, int size);
extern void target_0209986c(void *context);
extern void target_020998ac(void *context, void *data, int size);
extern void target_02099974(void *digest, void *context);

u64 ov030_02245000_usa_DWC_Acc_CreateFriendKey(int profile, unsigned game, int method)
{
    unsigned table[64], context[22];
    unsigned char digest[16];
    unsigned code[2];
    unsigned checksum;

    code[0] = profile;
    code[1] = game;
    switch (method) {
    case 0:
        target_020a61c0(table, 7);
        checksum = target_020a6338(table, code, sizeof(code)) & 0x7f;
        break;
    case 1:
    default:
        target_0209986c(context);
        target_020998ac(context, code, sizeof(code));
        target_02099974(digest, context);
        checksum = (digest[0] >> 1) & 0x7f;
        break;
    }
    return ((u64)checksum << 32) | (unsigned)profile;
}
