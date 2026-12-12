/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferRecordCountMax100 ov005_021f0938_usa_context
#define CanShowTransferEntry ov005_021f0880_usa_context
#define SetTransferRecordCountMax30 ov005_021f0a5c_usa_context
#define SetTransferDialogTextForRecords ov005_021f15f4_usa_context
#define GetTransferEntryCappedCounter target_021f0774
#define SetTransferDialogText target_021fc71c
#define GetMessageString target_0200c3cc
#define IsTransferRecordSetEmpty target_021efa54
#define IsTransferTimeExpired target_021f0800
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


 SetTransferDialogText();
extern M2C_UNK target_021a2760;
extern s32 GetMessageString();
extern s32 IsTransferRecordSetEmpty();
extern s32 GetTransferEntryCappedCounter();
extern s32 IsTransferTimeExpired();
extern void *target_021a2b90;

void SetTransferRecordCountMax100(s32 arg0, s32 arg1) {
    M2C_FIELD(target_021a2b90, s8 *, 0x15CC) = 0;
    if (arg1 > 0x64) {
        M2C_FIELD(target_021a2b90, s32 *, 0x15C8) = 0;
        return;
    }
    M2C_FIELD(target_021a2b90, s32 *, 0x15C8) = arg1;
}

s32 CanShowTransferEntry(void *arg0) {
    if ((s32) M2C_FIELD(target_021a2b90, s32 *, 0x1BC4) <= 0) {
        return 0;
    }
    if (GetTransferEntryCappedCounter((s32) arg0) != 0) {
        return 0;
    }
    if (IsTransferTimeExpired((u32) arg0) == 0) {
        return 1;
    }
    return 0;
}

void SetTransferRecordCountMax30(s32 arg0, s32 arg1) {
    M2C_FIELD(target_021a2b90, s8 *, 0x1684) = 0;
    if (arg1 > 0x1E) {
        M2C_FIELD(target_021a2b90, s32 *, 0x1680) = 0;
        return;
    }
    M2C_FIELD(target_021a2b90, s32 *, 0x1680) = arg1;
}

void SetTransferDialogTextForRecords(void *arg0) {
    s32 var_r1;

    if (M2C_FIELD(arg0, s32 *, 0x25F0) == 0) {
        if (IsTransferRecordSetEmpty() != 0) {
            var_r1 = 0x70029;
        } else {
            var_r1 = 0x70028;
        }
    } else if ((s32) M2C_FIELD(target_021a2b90, s32 *, 0x1BC4) <= 0) {
        var_r1 = 0x70027;
    } else if (GetTransferEntryCappedCounter((s32) arg0) != 0) {
        var_r1 = 0x70026;
    } else {
        var_r1 = 0x70025;
    }
    SetTransferDialogText(arg0, GetMessageString((s32) &target_021a2760, var_r1), 0);
}

