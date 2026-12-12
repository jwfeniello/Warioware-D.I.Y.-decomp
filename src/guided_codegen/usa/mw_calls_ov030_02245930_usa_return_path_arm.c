
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_02245f68();
extern M2C_UNK target_0225584c;
extern s32 target_02245f50();
extern s32 target_02245f94();

s32 ov030_02245930_usa_return_path(void *arg0, s32 arg1, void *arg2, s32 arg3) {
    s32 temp_r0;

    M2C_FIELD(&target_0225584c, void **, 8) = arg0;
    M2C_FIELD(&target_0225584c, s32 *, 0xC) = arg1;
    M2C_FIELD(&target_0225584c, s32 *, 4) = 0;
    M2C_FIELD(&target_0225584c, s32 *, 0x1C) = 0;
    M2C_FIELD(&target_0225584c, s32 *, 0x20) = 0;
    M2C_FIELD(&target_0225584c, s32 *, 0x10) = 0;
    M2C_FIELD(&target_0225584c, s32 *, 0x14) = 0;
    if (target_02245f50() == 0) {
        M2C_FIELD(&target_0225584c, s32 *, 4) = 9;
        return 0;
    }
    temp_r0 = ((s32 (*)(M2C_UNK, M2C_UNK)) M2C_FIELD(&target_0225584c, void **, 8))(0x2000, 8);
    M2C_FIELD(&target_0225584c, s32 *, 0x18) = temp_r0;
    if (temp_r0 == 0) {
        M2C_FIELD(&target_0225584c, s32 *, 4) = 1;
        target_02245f68();
        return 0;
    }
    if (target_02245f94((s32) arg2, temp_r0) == 0) {
        M2C_FIELD(&target_0225584c, s32 *, 4) = 9;
        ((M2C_UNK (*)(s32)) M2C_FIELD(&target_0225584c, s32 *, 0xC))(M2C_FIELD(&target_0225584c, s32 *, 0x18));
        target_02245f68();
        return 0;
    }
    M2C_FIELD(&target_0225584c, s32 *, 0) = 1;
    return 1;
}
