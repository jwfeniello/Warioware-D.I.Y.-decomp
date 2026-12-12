/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitRecordFromProfile main_02031fb0_usa_m2c_sweep_sp2p4_byte
#define InitBlankRecordType2 main_020320e8_usa_m2c_sweep_sp2p4_byte
#define InitRecordSelectionEntry main_02032178_usa_m2c_sweep_sp2p4_byte
#define MemCopyAsm target_020956d8
#define CallIfEnabled target_020075e0
#define GenerateRecordCodeChars target_0202dba0
#define MemFill32 target_02095568
#define ComputeRecordTempoValue target_02031e90
#define IsValidArchiveHeader target_0202da58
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 CallIfEnabled();
 GenerateRecordCodeChars();
 MemFill32();
 MemCopyAsm();
extern M2C_UNK target_020b7d00;
extern M2C_UNK target_0219f920;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a2d7a;
extern s32 ComputeRecordTempoValue();
s32 IsValidArchiveHeader();

void InitRecordFromProfile(void *arg0, s32 arg1, s32 arg2, s16 arg3) {
    MemCopyAsm(&target_021a2d7a, ((void *)arg0) + 0xDA, 6);
    M2C_FIELD(arg0, u16 *, 0xE0) = (u16) M2C_FIELD(&target_021a2d24, u16 *, 0x54);
    M2C_FIELD(arg0, s32 *, 0xE4) = (s32) M2C_FIELD(&target_021a2d24, s32 *, 0x50);
    CallIfEnabled(&target_0219f920, ((void *)arg0) + 0xF0);
    M2C_FIELD(arg0, s32 *, 0x18) = arg2;
    GenerateRecordCodeChars(arg0);
    M2C_FIELD(arg0, s16 *, 0xAC) = arg3;
    M2C_FIELD(arg0, s16 *, 0xEE) = arg3;
    M2C_FIELD(arg0, s32 *, 0xD4) = arg1;
    M2C_FIELD(arg0, u8 *, 0xCE) = ComputeRecordTempoValue(((void *)arg0) + 0x100);
}

s32 InitBlankRecordType2(void *arg0, M2C_UNK *arg1, s16 arg2, s32 arg3) {
    if (IsValidArchiveHeader() != 0) {
        return 0;
    }
    MemFill32(0, arg0, 0x3800);
    MemCopyAsm(&target_020b7d00, ((void *)arg0) + 8, 8);
    M2C_FIELD(arg0, s16 *, 0) = 0x11;
    M2C_FIELD(arg0, s16 *, 2) = 0x11;
    M2C_FIELD(arg0, s8 *, 0xA4) = 2;
    MemCopyAsm(arg1, ((void *)arg0) + 0xDA, 6);
    M2C_FIELD(arg0, s16 *, 0xE0) = arg2;
    M2C_FIELD(arg0, s32 *, 0xE4) = arg3;
    return 1;
}

void InitRecordSelectionEntry(void *arg0, s32 arg1, s32 arg2, s16 arg3) {
    MemCopyAsm(&target_021a2d7a, ((void *)arg0) + 0xDA, 6);
    M2C_FIELD(arg0, u16 *, 0xE0) = (u16) M2C_FIELD(&target_021a2d24, u16 *, 0x54);
    M2C_FIELD(arg0, s32 *, 0xE4) = (s32) M2C_FIELD(&target_021a2d24, s32 *, 0x50);
    CallIfEnabled(&target_0219f920, ((void *)arg0) + 0xF0);
    M2C_FIELD(arg0, s32 *, 0x18) = arg2;
    GenerateRecordCodeChars(arg0);
    M2C_FIELD(arg0, s16 *, 0xAC) = arg3;
    M2C_FIELD(arg0, s16 *, 0xEE) = arg3;
    M2C_FIELD(arg0, s32 *, 0xD4) = arg1;
}

