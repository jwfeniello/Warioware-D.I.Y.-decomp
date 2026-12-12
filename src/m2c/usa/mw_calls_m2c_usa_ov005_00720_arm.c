/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitTransferAndSave ov005_02200088_usa_m2c
#define ParseAndCheckTransferDateAt0A ov005_022015a0_usa_m2c
#define SetTransferChannelByte ov005_0220137c_usa_m2c
#define GetTransferRecordDateAndApply ov005_02201554_usa_m2c
#define GetTransferRecordDateAndApplyAlt ov005_02201664_usa_m2c
#define IsTransferSlotIndexValid ov005_02201464_usa_m2c
#define ValidateTransferArchive ov005_022013c0_usa_m2c
#define ParseAndCheckTransferDateAt15 ov005_022016b0_usa_m2c
#define MemCopyAsm target_020956d8
#define ParseTransferDate target_021de888
#define DecodeClampedDate target_021eff84
#define IsTransferDateValid target_02201504
#define IsValidTransferDate target_022015f0
#define GetTransferContext_020263b8 target_020263b8
#define ClearTransferFlag31F8 target_02026438
#define Transfer_Call02021dd0 target_02026594
#define Transfer_Call02021df4 target_020265b0
#define Transfer_Call02021e3c target_02026604
#define DoNothing_0202d8d8 target_0202d8d8
#define ValidateRecordChecksum target_0202d95c
#define CopySaveRecordWithChecksum target_0202d9d4
#define IsValidArchiveHeader target_0202da58
#define GetTransferBuffer_02202904 target_02202904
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


 GetTransferContext_020263b8();
 ClearTransferFlag31F8();
 Transfer_Call02021dd0();
 Transfer_Call02021df4();
 Transfer_Call02021e3c();
 DoNothing_0202d8d8();
 MemCopyAsm();
 ParseTransferDate();
 DecodeClampedDate();
 IsTransferDateValid();
 IsValidTransferDate();
extern M2C_UNK target_021a2d80;
extern M2C_UNK target_021a2dc0;
extern M2C_UNK target_021a2dcc;
extern M2C_UNK target_021a3024;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02204fa0;
extern u8 *target_021a2b90;
s32 ValidateRecordChecksum();
s32 CopySaveRecordWithChecksum();
s32 IsValidArchiveHeader();
s32 GetTransferBuffer_02202904();

void CommitTransferAndSave(void) {
    s32 temp_r0;

    temp_r0 = GetTransferContext_020263b8();
    Transfer_Call02021dd0(temp_r0, target_021a2b90 + 0x1C);
    Transfer_Call02021df4(temp_r0, target_021a2b90 + 0x68);
    Transfer_Call02021e3c(temp_r0, target_021a2b90 + 0x8C, 0x32);
    ClearTransferFlag31F8(temp_r0);
    MemCopyAsm(target_021a2b90 + 0x1C, &target_021a2d80, 0x40);
    MemCopyAsm(target_021a2b90 + 0x68, &target_021a2dc0, 0xC);
    MemCopyAsm(target_021a2b90 + 0x8C, &target_021a2dcc, 0x258);
    MemCopyAsm(target_021a2b90 + 0x2E4, &target_021a3024, 0x3B6);
    M2C_FIELD(&target_021cad24, s8 *, 0xB08) = 1;
}

void ParseAndCheckTransferDateAt0A(s32 arg0, s32 arg1) {
    s32 sp8;
    s32 sp4;
    s32 sp0;

    sp8 = 0;
    sp4 = 0;
    sp0 = 0;
    ParseTransferDate(&sp8, &sp4, &sp0, arg1 + 0xA);
    IsTransferDateValid(arg0, sp8, sp4, sp0);
}

s32 SetTransferChannelByte(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x39FB0), u8 *, 0x12) = (u8) M2C_FIELD(&target_02204fa0, u8 *, 3);
    return 1;
}

void GetTransferRecordDateAndApply(s32 arg0, s32 arg1) {
    s32 spC;
    s32 sp8;
    s32 sp4;

    spC = 0;
    sp8 = 0;
    sp4 = 0;
    DecodeClampedDate(arg0, &spC, &sp8, &sp4, arg1);
    IsTransferDateValid(arg0, spC, sp8, sp4);
}

void GetTransferRecordDateAndApplyAlt(s32 arg0, s32 arg1) {
    s32 spC;
    s32 sp8;
    s32 sp4;

    spC = 0;
    sp8 = 0;
    sp4 = 0;
    DecodeClampedDate(arg0, &spC, &sp8, &sp4, arg1);
    IsValidTransferDate(arg0, spC, sp8, sp4);
}

s32 IsTransferSlotIndexValid(void *arg0) {
    s32 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x25C0);
    if ((temp_r1 < 0) || (temp_r1 >= 0x5A)) {
        M2C_FIELD(arg0, s8 *, 0x28E8C) = 1;
        return 0;
    }
    return 1;
}

s32 ValidateTransferArchive(s32 arg0, s32 arg1) {
    s32 temp_r0;
    s32 var_r4;
    s32 var_r5;

    var_r4 = 0;
    var_r5 = 0;
    temp_r0 = GetTransferBuffer_02202904(arg0, arg1, 0);
    switch (arg1) {
    case 2:
        var_r4 = temp_r0;
        break;
    case 0:
        var_r4 = temp_r0;
        break;
    case 1:
        var_r4 = temp_r0;
        break;
    }
    DoNothing_0202d8d8(var_r4);
    if (var_r4 != 0) {
        if ((IsValidArchiveHeader(var_r4) != 0) && (ValidateRecordChecksum(var_r4, arg0 + 0x4BA80) != 0) && (CopySaveRecordWithChecksum(var_r4, arg0 + 0x39FB4) != 0)) {
            var_r5 = 1;
        } else {
            var_r5 = 0;
        }
    }
    return var_r5;
}

void ParseAndCheckTransferDateAt15(s32 arg0, s32 arg1) {
    s32 sp8;
    s32 sp4;
    s32 sp0;

    sp8 = 0;
    sp4 = 0;
    sp0 = 0;
    ParseTransferDate(&sp8, &sp4, &sp0, arg1 + 0x15);
    IsValidTransferDate(arg0, sp8, sp4, sp0);
}

