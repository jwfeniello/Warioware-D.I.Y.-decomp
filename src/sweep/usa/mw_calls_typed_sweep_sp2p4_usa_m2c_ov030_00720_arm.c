/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OS_Sleep target_020936b0
#define HaltForever target_02094ec0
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 OS_Sleep();
 HaltForever();
 target_0222521d();
 target_0223cccc();
 target_022438b4();
 target_022438d8();
extern M2C_UNK target_0222e618;
extern M2C_UNK target_0222e630;
extern M2C_UNK target_0222e640;
extern M2C_UNK target_022556c4;
extern u32 *target_022556c8;
extern u32 *target_022556ec;
extern u32 *target_022556f4;
s32 target_022292b1();
s32 target_02241f84();
s32 target_02242854();
void * target_02242908();

void ov030_0222d8a0_usa_m2c_sweep_sp2p4_natural(s32 arg0) {
    target_0222521d();
    if (arg0 != 0) {
        if ((M2C_FIELD(M2C_FIELD(&target_022556c4, void **, 4), u8 *, 0x116) == 0) && (M2C_FIELD(&target_022556c4, u8 *, 0) == 1)) {
            target_0223cccc(M2C_FIELD(&target_022556c4, void **, 4) + 0x117);
        }
    }
    target_022438d8(&target_022556c8);
}

void ov030_0222df48_usa_m2c_sweep_sp2p4_natural(void) {
    u32 *temp_r0;

    temp_r0 = target_022438b4(0x64, 4);
    target_022556ec = temp_r0;
    M2C_FIELD(target_022556ec, s32 *, 0x60) = target_02242854(8, temp_r0, 0xC);
}

void * ov030_0222df98_usa_m2c_sweep_sp2p4_byte(M2C_UNK arg0) {
    M2C_UNK sp0;
    s32 temp_r0;
    void *temp_r2;
    void *temp_r4;

    temp_r4 = target_02242908(M2C_FIELD(target_022556ec, s32 *, 0x60));
    temp_r0 = target_02241f84(arg0, &sp0, 4);
    temp_r2 = temp_r0 + 0x20;
    M2C_FIELD(temp_r4, s32 *, 8) = temp_r0;
    M2C_FIELD(temp_r4, s32 *, 0) = (s32) (((void *)temp_r2) + 0x10);
    M2C_FIELD(temp_r4, void **, 4) = (void *) (temp_r2 + M2C_FIELD(temp_r2, s32 *, 4) + 8);
    return temp_r4;
}

void ov030_0222e4a0_usa_m2c_sweep_sp2p4_natural(void) {
    target_022556f4 = target_022438b4(0xC, -4);
    if (target_022292b1(0xF, 0x40, &target_0222e618, &target_0222e630, &target_0222e640, 0x800) != 1) {
        HaltForever();
    }
    OS_Sleep(0xA);
}

