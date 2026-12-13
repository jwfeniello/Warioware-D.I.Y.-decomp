
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 *target_02252874;

void ov030_02217b48_usa_m2c(s32 arg0) {
    M2C_FIELD(target_02252874, s32 *, 0x28) = (s32) M2C_FIELD(target_02252874, s32 *, 0x24);
    M2C_FIELD(target_02252874, s32 *, 0x24) = arg0;
}

