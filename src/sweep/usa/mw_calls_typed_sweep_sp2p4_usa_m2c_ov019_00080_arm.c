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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_0200136c();
 target_02001c50();
 target_02005b84();
 target_0200604c();
 target_02007f08();
 target_0200e4a4();
 target_02202c3c();
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_0220f170;
extern M2C_UNK target_0220f31c;
extern M2C_UNK target_0220f328;
s32 target_02039dbc();

void ov019_021efc28_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x2B734) = 0x40;
    target_02001c50(((void *)arg0) + 0x2B730, 0);
    target_02202c3c(arg0, 0);
    target_0200604c(&target_020ca010, 0x1F);
    if (target_02039dbc() != 0) {
        target_02005b84(((void *)arg0) + 0x29E8, 0x16F);
    }
    target_0200136c(&target_0220f170);
    target_02007f08(&target_021a0a6c, 0x34, &target_0220f31c, 0);
    target_02007f08(&target_021a0a6c, 0x18, &target_0220f328, 0);
    target_0200e4a4(((void *)arg0) + 0x3088);
}

