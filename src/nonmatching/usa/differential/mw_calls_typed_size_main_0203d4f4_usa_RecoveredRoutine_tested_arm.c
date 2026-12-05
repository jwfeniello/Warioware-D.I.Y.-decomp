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
 target_01ff81c4();
 target_01ff81fc();
 target_01ff82f0();
 target_01ff8398();
 target_01ff8724();
 target_020011ec();
 target_02005b54();
 target_02005ba4();
 target_0200aa2c();
 target_0200c3cc();
 target_0200ea20();
 target_0200ee2c();
 target_0200fe84();
 target_0200feb4();
 target_02011718();
 target_02011758();
 target_0203b2b8();
 target_0203c3c8();
 target_0203d358();
 target_0203d480();
 target_0203d49c();
 target_020b5f70();
extern M2C_UNK target_020b800c;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c1d28;
extern M2C_UNK target_020c1d70;
extern M2C_UNK target_021a0a38;
extern M2C_UNK target_021a2760;
s32 target_0200a5b4();
s32 target_0200aa84();
s32 target_02012898();
s32 target_0203cc40();
s32 target_0203cd60();
s32 target_0203ce5c();
s32 target_0203d6e4();
u32 target_0200a514();
u8 * target_0203cccc();
void * target_0203d4f4();


void * main_0203d4f4_usa_RecoveredRoutine(void *arg0) {
    u8 temp_ip;
    u8 temp_lr;

    target_02011718();
    VOL_FIELD(arg0, M2C_UNK **, 0) = &target_020c1d28;
    VOL_FIELD(arg0, s8 *, 0x170) = 0;
    VOL_FIELD(arg0, s8 *, 0x171) = 0;
    temp_lr = (u8) (VOL_FIELD(arg0, u8 *, 0x172) & ~1) & ~6;
    temp_ip = (u8) (temp_lr & ~8) & ~0x10;
    VOL_FIELD(arg0, u8 *, 0x172) = temp_lr;
    VOL_FIELD(arg0, u8 *, 0x172) = temp_ip;
    VOL_FIELD(arg0, u8 *, 0x172) = (u8) ((u8) (temp_ip & ~0x20) & ~0x40);
    VOL_FIELD(arg0, s8 *, 0x173) = 0;
    return arg0;
}
