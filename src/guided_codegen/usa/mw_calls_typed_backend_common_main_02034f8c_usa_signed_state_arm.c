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


M2C_UNK target_01ff81fc();
M2C_UNK target_02002090();
M2C_UNK target_0200274c();
M2C_UNK target_02002878();
M2C_UNK target_02005b70();
M2C_UNK target_02008c44();
M2C_UNK target_0200cd04();
M2C_UNK target_02010c90();
M2C_UNK target_020112ec();
M2C_UNK target_02011b80();
M2C_UNK target_02012898();
M2C_UNK target_02012908();
M2C_UNK target_0202d610();
M2C_UNK target_0204364c();
M2C_UNK target_02043f0c();
extern M2C_UNK target_020c1628;
extern M2C_UNK target_020c1998;
extern M2C_UNK target_020c19f8;
extern M2C_UNK target_020c1a68;
extern s32 *target_021a2b34;
extern s32 target_020c97d8;
s32 * target_02034ca8(s32 *, s32 *);
s32 target_0201e23c(void *, s32);
s32 target_020b3f68(s32, s32);
u16 * target_02005950(void *, s32);
u16 target_02019234();
u16 target_0201d3ec(s32);
u16 target_0201d454(s32);
void ** target_0201168c();
void target_0200d7bc(void *, u16, s16, s16, s16, u8, u8, s16);
void target_0200d814(void *);
void target_0201856c(s32);
void target_02018934(void *, u32);
void target_0201a950(void *);
void target_0201a9a0(s32 *, void *);
void target_0201a9c4(s32 *, void *);
void target_0201a9e8(void *);
void target_0201e2ac(void *, s32);
void target_02035ad4();

void main_02034f8c_usa_signed_state(void *arg0, s32 arg1) {
    if (arg1 >= (s32) M2C_FIELD(arg0, s32 *, 0xD8)) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0xD4) = arg1;
    int num=arg1;
    target_02034ca8(arg0 + 8, (s32 *) ((M2C_FIELD(arg0, s32 *, 0xD4) * 0x44) + M2C_FIELD(arg0, s32 *, 4)));
}
