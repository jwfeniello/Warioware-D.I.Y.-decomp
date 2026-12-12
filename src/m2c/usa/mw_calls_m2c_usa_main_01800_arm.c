/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsSaveRecordMatch main_02040094_usa_m2c
#define CopyFromMember9534 main_02040598_usa_m2c
#define SetPositionAndUpdate main_0203d88c_usa_m2c
#define CallSceneManagerFunc0202c1a4 main_020402b8_usa_m2c
#define GetKeyboardKeyXPosition main_02040340_usa_m2c
#define GetGlobalByteB08 main_020400c8_usa_m2c
#define IsSaveRecordMatchDefault main_02040060_usa_m2c
#define CheckShopRecordAvailable main_02040038_usa_m2c
#define ClampInt_0203e654 main_0203e654_usa_m2c
#define IsEntryFlagSet main_020400d8_usa_m2c
#define GetSaveRecordTableEntry target_0202a41c
#define MoveControlToControl target_0200ef78
#define CloseSceneFileAndWaitDevice target_0202c1a4
#define InitializeTextKeyboardControls target_0203d8a4
#define _s32_div_f target_020b3f68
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


 MoveControlToControl();
 CloseSceneFileAndWaitDevice();
 InitializeTextKeyboardControls();
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021cad24;
extern s32 target_021a2d24;
s16 GetSaveRecordTableEntry();
s32 _s32_div_f();

s32 IsSaveRecordMatch(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, u16 *, 0x999C) == GetSaveRecordTableEntry(M2C_FIELD(arg0, s32 *, 0x99E0), M2C_FIELD(arg0, u32 *, 0x9984), arg1)) {
        return 1;
    }
    return 0;
}

void CopyFromMember9534(s32 arg0, void *arg1) {
    MoveControlToControl(arg1, arg0 + 0x9534);
}

void SetPositionAndUpdate(void *arg0, s32 arg1, s32 arg2, s16 arg3) {
    M2C_FIELD(arg0, s32 *, 0xD8) = arg1;
    M2C_FIELD(arg0, s32 *, 0xDC) = arg2;
    M2C_FIELD(arg0, s16 *, 0xE0) = arg3;
    InitializeTextKeyboardControls();
}

void CallSceneManagerFunc0202c1a4(void) {
    CloseSceneFileAndWaitDevice(&target_021a2d24, &target_021a5d24);
}

s16 GetKeyboardKeyXPosition(void *arg0, u8 arg1, s32 arg2) {
    if (arg2 >= (s32) M2C_FIELD(arg0, s32 *, 0x9998)) {
        return 0x22;
    }
    return (s16) ((_s32_div_f(arg1, 6) * 0x22) + 0x51);
}

u8 GetGlobalByteB08(void) {
    return M2C_FIELD(&target_021cad24, u8 *, 0xB08);
}

s32 IsSaveRecordMatchDefault(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 0x999C) == GetSaveRecordTableEntry(M2C_FIELD(arg0, s32 *, 0x99E0), M2C_FIELD(arg0, u32 *, 0x9984), 0x5A)) {
        return 1;
    }
    return 0;
}

s32 CheckShopRecordAvailable(void *arg0) {
    if (GetSaveRecordTableEntry(M2C_FIELD(arg0, s32 *, 0x99E0), M2C_FIELD(arg0, u32 *, 0x9984), 0x5A) != 0) {
        return 1;
    }
    return 0;
}

void ClampInt_0203e654(s32 *arg0, s32 arg1, s32 arg2) {
    if ((s32) *arg0 < arg1) {
        *arg0 = arg1;
    }
    if ((s32) *arg0 > arg2) {
        *arg0 = arg2;
    }
}

s32 IsEntryFlagSet(s32 arg0, s32 arg1) {
    if (((u32) (M2C_FIELD(((arg1 * 0x174) + arg0), u8 *, 0x25A) << 0x1F) >> 0x1F) != 0) {
        return 1;
    }
    return 0;
}

