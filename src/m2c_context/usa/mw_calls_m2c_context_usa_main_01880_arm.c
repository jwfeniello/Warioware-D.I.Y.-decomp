/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetRecordSlotPointer main_02042b6c_usa_context
#define SetMenuSlotPointer main_02042bf4_usa_context
#define SetMenuSpriteSlotPointer main_02042b98_usa_context
#define GetRecordBarChartValue main_02042d84_usa_context
#define SetRecordCoordinates target_02042520
#define SetMenuSpritePosition target_02042568
#define SetMenuSlotWidthFromTable target_02042604
#define GetRecordStatPrimary target_0202a5a0
#define GetRecordStatSecondary target_0202a5c0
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


 SetRecordCoordinates();
 SetMenuSpritePosition();
 SetMenuSlotWidthFromTable();
extern s32 GetRecordStatPrimary();
extern s32 GetRecordStatSecondary();

void SetRecordSlotPointer(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 < 0) {
        return;
    }
    if (arg1 >= 0xF) {
        return;
    }
    M2C_FIELD((arg0 + (arg1 * 4)), s32 *, 0x234) = arg2;
    if (arg2 == 0) {
        return;
    }
    SetRecordCoordinates((void *) arg0, arg1, (void *) arg2);
}

void SetMenuSlotPointer(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 < 0) {
        return;
    }
    if (arg1 >= 6) {
        return;
    }
    M2C_FIELD((arg0 + (arg1 * 4)), s32 *, 0x294) = arg2;
    if (arg2 == 0) {
        return;
    }
    SetMenuSlotWidthFromTable(arg0, (void *) arg1, arg2);
}

void SetMenuSpriteSlotPointer(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 < 0) {
        return;
    }
    if (arg1 >= 6) {
        return;
    }
    M2C_FIELD((arg0 + (arg1 * 4)), s32 *, 0x270) = arg2;
    if (arg2 == 0) {
        return;
    }
    SetMenuSpritePosition((void *) arg0, arg1, (void *) arg2);
}

u32 GetRecordBarChartValue(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u16 var_r0;

    var_r0 = 0;
    switch (arg3) {
    default:
        return 0U;
    case 0:
        if (arg2 == 0) {
            return 0U;
        }
        return (u32) GetRecordStatPrimary(arg2, M2C_FIELD(arg0, s32 *, 0x1C8), arg4, arg5);
    case 1:
        if (arg2 == 0) {
            return 0U;
        }
        return (u32) GetRecordStatSecondary(arg2, M2C_FIELD(arg0, s32 *, 0x1C8), arg4, arg5);
    case 2:
        if (arg1 != 0) {
            var_r0 = M2C_FIELD((arg1 + (arg5 * 2)), u16 *, 0xB0);
        }
        return (u32) var_r0;
    }
}

