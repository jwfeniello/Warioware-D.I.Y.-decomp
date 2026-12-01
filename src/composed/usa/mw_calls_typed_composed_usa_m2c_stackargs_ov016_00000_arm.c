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

typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK ** target_0200dcd0();
extern M2C_UNK target_021e55fc;
extern M2C_UNK target_021e5a5c;
extern M2C_UNK target_021e5abc;
extern M2C_UNK target_021e5b2c;
s32 target_02012898();
void * target_02008c44();
void * target_0200feb4();
void * target_02011758();
void * target_02011f90();
void * target_02035084();
void * target_02039e10();
void * target_0203a888();
void * target_02040814();
void * target_02046ad8();
void target_01ff81c4();
void target_0200138c();
void target_02008c18();
void target_020b5f70();

void * ov016_021de4e0_usa_m2c_stackargs_composed(void *arg0) {
    void *outgoing_0;

    target_0200138c(arg0 + 0x17D40);
    target_02035084(arg0, &target_021e55fc);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021e5a5c;
    M2C_FIELD(arg0, M2C_UNK **, 0x17D40) = &target_021e5b2c;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021e5abc;
    target_01ff81c4(arg0 + 0x24E8);
    target_01ff81c4(arg0 + 0x2510);
    outgoing_0 = target_02008c44;
    target_020b5f70(arg0 + 0x2538, 0xB, 0x14, target_02008c18, outgoing_0);
    target_02008c18(arg0 + 0x2614);
    target_0200feb4(arg0 + 0x2628);
    outgoing_0 = target_02012898;
    target_020b5f70(arg0 + 0x2700, 9, 0x170, target_02011758, outgoing_0);
    target_0200feb4(arg0 + 0x33F0);
    outgoing_0 = target_02012898;
    target_020b5f70(arg0 + 0x34C8, 0xA, 0x170, target_02011758, outgoing_0);
    target_0200feb4(arg0 + 0x4328);
    outgoing_0 = target_02012898;
    target_020b5f70(arg0 + 0x4400, 9, 0x170, target_02011758, outgoing_0);
    target_0200feb4(arg0 + 0x50F0);
    outgoing_0 = target_02012898;
    target_020b5f70(arg0 + 0x51C8, 3, 0x170, target_02011758, outgoing_0);
    target_0200feb4(arg0 + 0x5618);
    outgoing_0 = target_02012898;
    target_020b5f70(arg0 + 0x56F0, 3, 0x170, target_02011758, outgoing_0);
    target_0200feb4(arg0 + 0x5B40);
    outgoing_0 = target_02012898;
    target_020b5f70(arg0 + 0x5C18, 6, 0x170, target_02011758, outgoing_0);
    target_0200feb4(arg0 + 0x64B8);
    outgoing_0 = target_02012898;
    target_020b5f70(arg0 + 0x6590, 9, 0x170, target_02011758, outgoing_0);
    target_0200feb4(arg0 + 0x7280);
    outgoing_0 = target_02012898;
    target_020b5f70(arg0 + 0x7358, 0x10, 0x170, target_02011758, outgoing_0);
    target_0200feb4(arg0 + 0x8A58);
    outgoing_0 = target_02012898;
    target_020b5f70(arg0 + 0x8B30, 1, 0x170, target_02011758, outgoing_0);
    target_0200feb4(arg0 + 0x8CA0);
    outgoing_0 = target_02012898;
    target_020b5f70(arg0 + 0x8D78, 2, 0x170, target_02011758, outgoing_0);
    target_0200dcd0(arg0 + 0x9058);
    target_0200feb4(arg0 + 0x9120);
    outgoing_0 = target_02012898;
    target_020b5f70(arg0 + 0x91F8, 2, 0x170, target_02011758, outgoing_0);
    target_02040814(arg0 + 0x94D8);
    outgoing_0 = target_02012898;
    target_020b5f70(arg0 + 0x9794, 0x1D, 0x170, target_02011758, outgoing_0);
    target_02039e10(arg0 + 0xC144);
    target_02011f90(arg0 + 0xC2D4);
    target_02046ad8(arg0 + 0xC3B0);
    target_0203a888(arg0 + 0xC6F4);
    M2C_FIELD(arg0, s8 *, 0xC6DC) = M2C_FIELD(arg0, s32 *, 0xC6D8) = M2C_FIELD(arg0, s32 *, 0xC6D4) = M2C_FIELD(arg0, s32 *, 0xC6D0) = M2C_FIELD(arg0, s32 *, 0xC6CC) = M2C_FIELD(arg0, s32 *, 0xC6C8) = M2C_FIELD(arg0, s32 *, 0xC6C4) = M2C_FIELD(arg0, s32 *, 0xC6C0) = M2C_FIELD(arg0, s32 *, 0xC6BC) = M2C_FIELD(arg0, s32 *, 0x24DC) = M2C_FIELD(arg0, s32 *, 0x24D8) = M2C_FIELD(arg0, s32 *, 0x24CC) = M2C_FIELD(arg0, s32 *, 0x24C8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC6E8) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0xC6EC) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0xC6F0) = 0x200;
    return arg0;
}

