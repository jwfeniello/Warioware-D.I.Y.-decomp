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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK ** target_02012908(M2C_UNK **);
M2C_UNK ** target_02045da8(M2C_UNK **);
M2C_UNK ** target_02046c20(M2C_UNK **);
extern M2C_UNK target_020c295c;
extern M2C_UNK target_020c2afc;
extern M2C_UNK target_020c2b5c;
extern M2C_UNK target_020c2bcc;
s32 target_02005b70(void *);
s32 target_0200cd04(void *);
s32 target_02012898(void *);
s32 target_0203a420(void *);
void * target_02008c44(void *);
void * target_0203553c(void *, void *);
void target_02002878(void *);
void target_0204d470(void);
void target_0204e794(void *);
void target_020b6020(void *, s32, s32, void *);

void * main_0204d598_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_020c2afc;
    M2C_FIELD(arg0, M2C_UNK **, 0xCA54) = &target_020c2bcc;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_020c2b5c;
    target_0204e794(arg0);
    target_020b6020(((void *)arg0) + 0xC060, 0x5B, 0x1C, target_0204d470);
    target_02046c20(((void *)arg0) + 0xBD50);
    target_02005b70(((void *)arg0) + 0xBD34);
    target_0200cd04(((void *)arg0) + 0xBC98);
    target_02045da8(((void *)arg0) + 0xB884);
    target_02012898(((void *)arg0) + 0xB714);
    target_0203a420(((void *)arg0) + 0xB584);
    target_020b6020(((void *)arg0) + 0x25C4, 0x64, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x24EC);
    target_02008c44(((void *)arg0) + 0x24D8);
    target_0203553c(arg0, &target_020c295c);
    return arg0;
}

void * main_0204d67c_usa_m2c_consensus_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_020c2afc;
    M2C_FIELD(arg0, M2C_UNK **, 0xCA54) = &target_020c2bcc;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_020c2b5c;
    target_0204e794(arg0);
    target_020b6020(((void *)arg0) + 0xC060, 0x5B, 0x1C, target_0204d470);
    target_02046c20(((void *)arg0) + 0xBD50);
    target_02005b70(((void *)arg0) + 0xBD34);
    target_0200cd04(((void *)arg0) + 0xBC98);
    target_02045da8(((void *)arg0) + 0xB884);
    target_02012898(((void *)arg0) + 0xB714);
    target_0203a420(((void *)arg0) + 0xB584);
    target_020b6020(((void *)arg0) + 0x25C4, 0x64, 0x170, target_02012898);
    target_02012908(((void *)arg0) + 0x24EC);
    target_02008c44(((void *)arg0) + 0x24D8);
    target_0203553c(arg0, &target_020c295c);
    target_02002878(arg0);
    return arg0;
}

