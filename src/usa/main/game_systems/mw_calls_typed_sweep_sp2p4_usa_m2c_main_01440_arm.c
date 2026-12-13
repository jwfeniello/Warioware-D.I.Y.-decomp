/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyMicrogameObjectNames main_02030260_usa_m2c_sweep_sp2p4_natural
#define GenerateRecordPreviewAndCode main_020307fc_usa_m2c_sweep_sp2p4_byte
#define IsObjectRuleSlotUsed main_02030a34_usa_m2c_sweep_sp2p4_byte
#define gSaveManager target_021a2d24
#define CallIfEnabled target_020075e0
#define GenerateRecordCodeChars target_0202dba0
#define BuildGamePreviewTiles target_02031678
#define MemCopyAsm target_020956d8
#define gBackupDevice target_0219f920
#define CountRuleActions target_0202de40
#define IsObjectSlotUsed target_02030964
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 CallIfEnabled();
 GenerateRecordCodeChars();
 BuildGamePreviewTiles();
 MemCopyAsm();
extern M2C_UNK gBackupDevice;
extern M2C_UNK gSaveManager;
extern M2C_UNK target_021a2d7a;
s32 CountRuleActions();
s32 IsObjectSlotUsed();

/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_main_usa_720_1_arm.c. */
s32 CopyMicrogameObjectNames(s32 arg0, s32 arg1) {
    s32 var_ip;
    s8 temp_r3;
    void *temp_r2;

    if (arg1 == 0) {
        return 0;
    }
    var_ip = 0;
    do {
        temp_r3 = M2C_FIELD((arg1 + var_ip), s8 *, 0xE5F6);
        temp_r2 = arg0 + var_ip + 0xE000;
        var_ip += 1;
        M2C_FIELD(temp_r2, s8 *, 0x5F6) = temp_r3;
    } while (var_ip < 0xF);
    return 1;
}

void GenerateRecordPreviewAndCode(void *arg0, s32 arg1, s32 arg2, s16 arg3) {
    MemCopyAsm(&target_021a2d7a, ((void *)arg0) + 0xDA, 6);
    M2C_FIELD(arg0, u16 *, 0xE0) = (u16) M2C_FIELD(&gSaveManager, u16 *, 0x54);
    M2C_FIELD(arg0, s32 *, 0xE4) = (s32) M2C_FIELD(&gSaveManager, s32 *, 0x50);
    CallIfEnabled(&gBackupDevice, ((void *)arg0) + 0xF0);
    if (M2C_FIELD(arg0, u8 *, 0xA5) == 1) {
        M2C_FIELD(arg0, u8 *, 0xA5) = 0U;
    }
    M2C_FIELD(arg0, s32 *, 0x18) = arg2;
    GenerateRecordCodeChars(arg0);
    M2C_FIELD(arg0, s16 *, 0xAC) = arg3;
    M2C_FIELD(arg0, s16 *, 0xEE) = arg3;
    M2C_FIELD(arg0, s32 *, 0xD4) = arg1;
    M2C_FIELD(arg0, s8 *, 0xB95C) = 1;
    M2C_FIELD(arg0, s8 *, 0xB960) = 1;
    M2C_FIELD(arg0, s8 *, 0xB95B) = 6;
    M2C_FIELD(arg0, s8 *, 0xB95A) = 0;
    BuildGamePreviewTiles(arg0);
}

s32 IsObjectRuleSlotUsed(void *arg0, s32 arg1, s32 arg2) {
    s32 var_r0;

    if (IsObjectSlotUsed() == 0) {
        return 0;
    }
    if ((arg2 >= 0) && (arg2 < 6)) {
        if (CountRuleActions((arg2 * 0x78) + ((arg1 * 0x2D0) + (((void *)arg0) + 0xBB89))) != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        return var_r0;
    }
    return 0;
}

