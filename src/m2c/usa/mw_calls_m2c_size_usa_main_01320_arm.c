/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSaveRecordFromArchive main_0202bef8_usa_m2c
#define LoadSaveArchiveResource target_0202b670
#define GetSaveGroupEntryValue target_0202a350
#define ClearBuffer100 target_0202d760
#define ClearRecordBuffer target_0202d778
#define DoNothing_0202d8d8 target_0202d8d8
#define IsValidArchiveHeader target_0202da58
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


 LoadSaveArchiveResource();
 ClearBuffer100();
 ClearRecordBuffer();
 DoNothing_0202d8d8();
 IsValidArchiveHeader();
s32 GetSaveGroupEntryValue();
s32 GetSaveRecordSize();

s32 LoadSaveRecordFromArchive(s32 arg0, s32 *arg1, s32 arg2, u32 arg3, s32 arg4, s32 arg5) {
    s32 temp_r10;

    ClearRecordBuffer(arg1, arg2);
    ClearBuffer100(arg1);
    LoadSaveArchiveResource(arg0, arg1, arg2, arg3, arg4, GetSaveGroupEntryValue(arg5, arg2, arg3, arg4), 1, 0x100, 0, arg5);
    DoNothing_0202d8d8(arg1);
    if (IsValidArchiveHeader(arg1) == 0) {
        return 0;
    }
    temp_r10 = GetSaveGroupEntryValue(arg5, arg2, arg3, arg4);
    LoadSaveArchiveResource(arg0, arg1, arg2, arg3, arg4, temp_r10, 0, GetSaveRecordSize(arg2), 1, arg5);
    return 1;
}

