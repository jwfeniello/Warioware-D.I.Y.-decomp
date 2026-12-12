
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 target_0207a64c();

s32 ov030_022470dc_usa_cache_types(void *arg0, s32 arg1, s32 arg2, short arg3) {
    struct {
        s8 sp0;
        s8 sp1;
        s16 sp2;
        s32 sp4;
    } frame;

    s32 var_r0;
    u16 temp_r3;

    temp_r3 = arg3;
    frame.sp0 = 8;
    frame.sp1 = 2;
    frame.sp2 = (u8) ((s32) temp_r3 >> 8) | ((temp_r3 << 8) & 0xFF00);
    frame.sp4 = arg2;
    if (target_0207a64c(arg1, &frame.sp0) < 0) {
        if (M2C_FIELD(arg0, s32 *, 4) != 0) {
            var_r0 = -0x3EA;
        } else {
            var_r0 = -0x3E9;
        }
        return var_r0;
    }
    return 0;
}
