/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadValidatedArchiveRecordB main_0202bddc_usa_m2c
#define IncrementSaveCountersAndUpdate main_0202b3e8_usa_m2c
#define CallFreeSaveDataBuffer main_0202b1a4_usa_m2c
#define LoadSaveRecordToBuffer main_0202be60_usa_m2c
#define GetEntryTextChar main_0202a6a0_usa_m2c
#define LoadValidatedArchiveRecord main_0202bd54_usa_m2c
#define LoadSaveArchiveResource target_0202b670
#define IsValidArchiveHeader target_0202da58
#define GetSaveGroupEntryValue target_0202a350
#define ClearBuffer100 target_0202d760
#define DoNothing_0202d8d8 target_0202d8d8
#define FreeSaveDataBuffer target_0202b2c0
#define ClearRecordBuffer target_0202d778
#define LoadAndValidateSaveRecord target_0202d79c
#define ResetSceneRecordSlots target_020308a0
#define GetSaveRecordSize target_0202d410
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


 FreeSaveDataBuffer();
 LoadSaveArchiveResource();
 ClearBuffer100();
 ClearRecordBuffer();
 LoadAndValidateSaveRecord();
 DoNothing_0202d8d8();
 IsValidArchiveHeader();
 ResetSceneRecordSlots();
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a4d24;
extern M2C_UNK target_021cad24;
s32 GetSaveGroupEntryValue();
s32 GetSaveRecordSize();

void LoadValidatedArchiveRecordB(s32 arg0, s32 *arg1, s32 arg2, u32 arg3, s32 arg4) {
    ClearBuffer100(arg1);
    LoadSaveArchiveResource(arg0, arg1, arg2, arg3, arg4, GetSaveGroupEntryValue(arg0, arg2, arg3, arg4), 1, 0x100, 0, arg0);
    DoNothing_0202d8d8(arg1);
    IsValidArchiveHeader(arg1);
}

void IncrementSaveCountersAndUpdate(void) {
    M2C_FIELD(&target_021a2d24, s32 *, 0x6C8) = (s32) (M2C_FIELD(&target_021a2d24, s32 *, 0x6C8) + 1);
    M2C_FIELD(&target_021a4d24, s32 *, 0xCBC) = (s32) (M2C_FIELD(&target_021a4d24, s32 *, 0xCBC) + 1);
    ResetSceneRecordSlots(M2C_FIELD(&target_021cad24, s32 *, 0xB2C));
}

void CallFreeSaveDataBuffer(void) {
    FreeSaveDataBuffer();
}

void LoadSaveRecordToBuffer(s32 arg0, s32 *arg1, s32 arg2, u32 arg3, s32 arg4) {
    s32 temp_r7;

    ClearRecordBuffer(arg1, arg2);
    temp_r7 = GetSaveGroupEntryValue(arg0, arg2, arg3, arg4);
    LoadSaveArchiveResource(arg0, arg1, arg2, arg3, arg4, temp_r7, 1, GetSaveRecordSize(arg2), 0, arg0);
    LoadAndValidateSaveRecord(arg1, arg2, 0);
    IsValidArchiveHeader(arg1);
}

u16 GetEntryTextChar(s32 arg0, s32 arg1, s32 arg2) {
    if ((arg2 < 0) || (arg2 >= 0x5A)) {
        return 0U;
    }
    return M2C_FIELD(((arg1 * 0xB4) + arg0 + (arg2 * 2)), u16 *, 0x2866);
}

void LoadValidatedArchiveRecord(s32 arg0, s32 *arg1, s32 arg2, u32 arg3, s32 arg4, s32 arg5) {
    ClearBuffer100(arg1);
    LoadSaveArchiveResource(arg0, arg1, arg2, arg3, arg4, GetSaveGroupEntryValue(arg5, arg2, arg3, arg4), 1, 0x100, 0, arg5);
    DoNothing_0202d8d8(arg1);
    IsValidArchiveHeader(arg1);
}

