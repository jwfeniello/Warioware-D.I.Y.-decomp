/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishTransferAndSave ov005_021fc5f8_usa_m2c
#define GetTransferContext_020263b8 target_020263b8
#define gSaveManagerHigh target_021cad24
#define CommitSaveWithWorkerSync target_0202c25c
#define UpdateTransferContextByte target_021ffffc
#define CommitTransferAndSave target_02200088
#define gSaveManager target_021a2d24
#define Transfer_GetByte31F8 target_02026428
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 GetTransferContext_020263b8();
 CommitSaveWithWorkerSync();
 UpdateTransferContextByte();
 CommitTransferAndSave();
extern M2C_UNK gSaveManager;
extern M2C_UNK gSaveManagerHigh;
s32 Transfer_GetByte31F8();

s32 FinishTransferAndSave(M2C_UNK arg0, s32 arg1) {
    GetTransferContext_020263b8();
    UpdateTransferContextByte(arg0);
    GetTransferContext_020263b8();
    if ((arg1 != 0) || (Transfer_GetByte31F8() != 0)) {
        CommitTransferAndSave(arg0);
        M2C_FIELD(&gSaveManagerHigh, u8 *, 0xB08) = 1U;
    }
    if (M2C_FIELD(&gSaveManagerHigh, u8 *, 0xB08) != 0) {
        CommitSaveWithWorkerSync(&gSaveManager);
    }
    return 2;
}

