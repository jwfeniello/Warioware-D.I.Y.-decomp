/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FS_OpenFileDirect main_02098cc0_usa_m2c
#define FileResetSeekState main_02098dc0_usa_m2c
#define FlushAndClearCodeRange main_0209925c_usa_m2c
#define FileReadAsync main_02098f04_usa_m2c
#define FileRead main_02098f14_usa_m2c
#define FS_LoadTable main_02099220_usa_m2c
#define FSi_SendCommand target_02098298
#define FSi_ReadFileCore target_02098c04
#define DC_InvalidateRange target_02093df0
#define IC_InvalidateRange target_02093e64
#define MI_CpuFill8 target_0209561c
#define FS_LoadArchiveTables target_02098710
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 DC_InvalidateRange();
 IC_InvalidateRange();
 MI_CpuFill8();
 FSi_SendCommand();
 FS_LoadArchiveTables();
 FSi_ReadFileCore();
extern M2C_UNK target_021d6614;

s32 FS_OpenFileDirect(M2C_UNK *arg0, M2C_UNK *arg1, s32 arg2, s32 arg3, s32 arg4) {
    M2C_FIELD(arg0, M2C_UNK **, 8) = arg1;
    M2C_FIELD(arg0, s32 *, 0x38) = arg4;
    M2C_FIELD(arg0, s32 *, 0x30) = arg2;
    M2C_FIELD(arg0, s32 *, 0x34) = arg3;
    if (FSi_SendCommand(arg0, 7) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) ((M2C_FIELD(arg0, s32 *, 0xC) | 0x10) & ~0x20);
    return 1;
}

s32 FileResetSeekState(M2C_UNK *arg0) {
    if (FSi_SendCommand(arg0, 8) == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0xE;
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) & ~0x30);
    return 1;
}

void FlushAndClearCodeRange(void *arg0) {
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r6;

    temp_r4 = M2C_FIELD(arg0, s32 *, 4);
    temp_r5 = M2C_FIELD(arg0, s32 *, 8);
    temp_r6 = temp_r5 + M2C_FIELD(arg0, s32 *, 0xC);
    IC_InvalidateRange(temp_r4, temp_r6);
    DC_InvalidateRange(temp_r4, temp_r6);
    MI_CpuFill8(temp_r4 + temp_r5, 0, temp_r6 - temp_r5);
}

void FileReadAsync(M2C_UNK *arg0, s32 arg1, s32 arg2) {
    FSi_ReadFileCore(arg0, arg1, arg2, 1);
}

void FileRead(M2C_UNK *arg0, s32 arg1, s32 arg2) {
    FSi_ReadFileCore(arg0, arg1, arg2, 0);
}

void FS_LoadTable(s32 arg0, u32 arg1) {
    FS_LoadArchiveTables(&target_021d6614, arg0, arg1);
}

