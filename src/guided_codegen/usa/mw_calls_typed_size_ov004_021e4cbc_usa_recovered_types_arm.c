/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowMenuTransitionMessage ov004_021e4cbc_usa_recovered_types
#define GetMessageString target_0200c3cc
#define SetMenuMessageTextExpanded target_02043ae4
#define GetSpriteShapeSizeIndex target_02007eb0
#define CountMenuStorageEntries target_0202a29c
#define HasStorageNotification target_0202a328
#define SetupSpriteWithResource target_02007a40
#define ActivateButtonAndPlaySound target_02037bd4
#define InitMenuScene target_021dfe7c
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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a2cd4;
extern s32 target_021a2760;
extern s32 target_021a2d24;
extern u8 target_021a2b5c;
extern u8 target_021a2b5d;
extern u8 target_021a2b62;
extern u8 target_021a2b73;
s32 GetSpriteShapeSizeIndex(s32);
s32 CountMenuStorageEntries(M2C_UNK *, s32);
s32 HasStorageNotification(void *);
s8 * GetMessageString(M2C_UNK *, s32);
void SetupSpriteWithResource(void *, s32, void *, s32, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void SetMenuMessageTextExpanded(void *, s32);
void InitMenuScene(void *);

void ShowMenuTransitionMessage(void *arg0, u32 arg1) {
    s32 var_r1;
    s32 var_r2;

    switch (arg1) {
    case 0:
        switch (target_021a2b5c) {
        case 0:
            SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x8016C));
            return;
        case 1:
            SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x80167));
            return;
        case 2:
            SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x80168));
            return;
        }
        break;
    case 1:
        SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x80000));
        return;
    case 2:
        switch (target_021a2b73) {
        case 0:
            SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x80190));
            return;
        case 1:
            SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x80192));
            return;
        case 2:
            SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x80191));
            return;
        }
        break;
    case 5:
        var_r1 = 0;
        var_r2 = 0;
while (var_r2 < 0x20) { if (M2C_FIELD((arg0 + (var_r2 * 4)), s32 *, 0x2BB4) == 1) { var_r1 = 1; break; } var_r2++; }
        if (var_r1 != 0) {
            SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x800E6));
            return;
        }
        SetMenuMessageTextExpanded(arg0 + 0x23E8, (s32) GetMessageString(&target_021a2760, 0x800E5));
        return;
        return;
    default:
        return;
    }
}
