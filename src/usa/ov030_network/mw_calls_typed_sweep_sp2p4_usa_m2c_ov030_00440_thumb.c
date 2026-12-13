
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_02224eb5();
extern M2C_UNK target_022531a8;
extern M2C_UNK target_022531c8;
extern s32 target_022531cc;
extern s32 target_02253f08;

void ov030_02223990_usa_m2c_sweep_sp2p4_byte(void *arg0) {
    target_02224eb5(&target_02253f08, 0, 8);
    M2C_FIELD(&target_022531a8, s32 *, 0x10) = 1;
    target_02224eb5(&target_022531cc, 0, 0x1C);
    M2C_FIELD(&target_022531a8, s32 *, 0x24) = (s32) (((void *)arg0) + 6);
    M2C_FIELD(&target_022531a8, s32 *, 0x28) = (s32) M2C_FIELD(arg0, u16 *, 4);
    M2C_FIELD(&target_022531a8, s32 *, 0x2C) = (s32) (0xF & M2C_FIELD(arg0, u16 *, 0));
    M2C_FIELD(&target_022531c8, u8 *, 0x1D) = (u8) M2C_FIELD(arg0, u8 *, 2);
    M2C_FIELD(&target_022531a8, s32 *, 0x30) = 0;
    M2C_FIELD(&target_022531a8, s32 *, 0x34) = 0xC0A80B01;
    M2C_FIELD(&target_022531c8, s8 *, 0x1C) = 0;
}

