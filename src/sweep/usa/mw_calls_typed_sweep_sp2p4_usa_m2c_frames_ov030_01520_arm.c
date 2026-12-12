
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 target_02243e04();

s32 ov030_02243f9c_usa_m2c_sweep_sp2p4_frame_8(void *arg0) {
    struct {
        u16 sp0;
        u16 sp2;
        s16 sp4;
        s16 sp6;
    } frame;

    if (((s32) (*(u16 *)0x027FFFA8 & 0x8000) >> 0xF) != 0) {
        return 0;
    }
    frame.sp0 = M2C_FIELD(arg0, u16 *, 0);
    frame.sp2 = M2C_FIELD(arg0, u16 *, 2);
    frame.sp4 = M2C_FIELD(arg0, u16 *, 0) + M2C_FIELD(arg0, u16 *, 4);
    frame.sp6 = M2C_FIELD(arg0, u16 *, 2) + M2C_FIELD(arg0, u16 *, 6);
    return target_02243e04(&frame.sp0);
}

