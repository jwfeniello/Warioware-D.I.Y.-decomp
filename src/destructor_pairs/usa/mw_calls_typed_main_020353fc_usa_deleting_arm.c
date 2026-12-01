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
extern M2C_UNK target_020c1998;
extern M2C_UNK target_020c19f8;
extern M2C_UNK target_020c1a68;
extern s32 target_01ff81fc();
extern s32 target_02002090();
extern s32 target_02005b70();
extern s32 target_02008c44();
extern s32 target_0200cd04();
extern s32 target_02011b80();
extern s32 target_02012898();
extern s32 target_02012908();
extern s32 target_02035ad4();
extern s32 target_0204364c();
extern s32 target_02043f0c();
extern s32 target_020c1628;

extern void target_02002878(void *);
void * main_020353fc_usa_deleting(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_020c1998;
    M2C_FIELD(arg0, M2C_UNK **, 0x24C8) = &target_020c1a68;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_020c19f8;
    target_02035ad4(arg0);
    target_0204364c(((void *)arg0) + 0x23E8);
    target_02008c44(((void *)arg0) + 0x238C);
    target_01ff81fc(((void *)arg0) + 0x2364);
    target_01ff81fc(((void *)arg0) + 0x233C);
    target_02043f0c(((void *)arg0) + 0xEDC);
    target_02005b70((s32) (((void *)arg0) + 0xED4));
    target_0200cd04((s32) (((void *)arg0) + 0xE38));
    target_02005b70((s32) (((void *)arg0) + 0xE0C));
    target_0200cd04((s32) (((void *)arg0) + 0xD70));
    target_02005b70((s32) (((void *)arg0) + 0xD44));
    target_0200cd04((s32) (((void *)arg0) + 0xCA8));
    target_02012898((s32) (((void *)arg0) + 0xB14));
    target_02012898((s32) (((void *)arg0) + 0x9A4));
    target_02012898((s32) (((void *)arg0) + 0x834));
    target_02012898((s32) (((void *)arg0) + 0x6C4));
    target_02012898((s32) (((void *)arg0) + 0x554));
    target_02012898((s32) (((void *)arg0) + 0x3E4));
    target_02012898((s32) (((void *)arg0) + 0x274));
    target_02012908(((void *)arg0) + 0x19C);
    target_02005b70((s32) (((void *)arg0) + 0x128));
    target_02005b70((s32) (((void *)arg0) + 0x120));
    target_02011b80(((void *)arg0) + 0x38);
    target_02002090((s32 **) arg0, &target_020c1628);
    target_02002878(arg0);
    return arg0;
}
