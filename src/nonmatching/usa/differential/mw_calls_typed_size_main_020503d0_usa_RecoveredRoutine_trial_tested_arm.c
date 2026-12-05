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


extern M2C_UNK target_020c41cc;
extern M2C_UNK target_021cca7c;
extern M2C_UNK target_021ccab8;
extern s32 target_021cca94;
extern u8 target_021ccaa4;
s32  target_0207a358_a3(s32, s32, s32);
void target_0207ad40(u8, u8 *);


static inline void* fieldAddress(const void *base, unsigned offset){return (void*)((const unsigned char*)base+offset); }

s32 * main_020503d0_usa_RecoveredRoutine_v0(void) {
    extern void target_0207ad40_a3366970971(s32, u8 *);
    (*(M2C_UNK **)fieldAddress((const void*)(&target_021cca7c),  0x18)) = &target_020c41cc;
    (*(M2C_UNK **)fieldAddress((const void*)(&target_021cca7c),  0x1C)) = &target_021cca7c;
    (*(s16 *)fieldAddress((const void*)(&target_021cca7c),  0x20)) = 2;
    (*(s16 *)fieldAddress((const void*)(&target_021cca7c),  0x22)) = 0;
    (*(M2C_UNK **)fieldAddress((const void*)(&target_021cca7c),  0x24)) = &target_021ccab8;
    (*(s32 *)fieldAddress((const void*)(&target_021cca7c),  0x28)) = 0;
    target_0207ad40_a3366970971(target_0207a358_a3((s32) &target_021cca7c, (s32) &target_021ccab8, 0), &target_021ccaa4);
    if ((*(s32 *)fieldAddress((const void*)(&target_021cca7c),  0x28)) == 0) {
        return NULL;
    }
    (*(u8 **)fieldAddress((const void*)(&target_021cca7c),  0x3C)) = &target_021ccaa4;
    (*(s16 *)fieldAddress((const void*)(&target_021cca7c),  0x22)) = 4;
    (*(s32 *)fieldAddress((const void*)(&target_021cca7c),  0x40)) = 0;
    return &target_021cca94;
}
