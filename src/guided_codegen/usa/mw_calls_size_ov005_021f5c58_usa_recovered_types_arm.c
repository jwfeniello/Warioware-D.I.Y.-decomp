/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferRecordByte ov005_021f5c58_usa_recovered_types
#define PlaySoundEffectAlt target_02005bb0
#define ResetMenuSoundState target_02005f8c
#define HideTransferPromptControls target_020387d4
#define UpdateTransferSessionCheckState target_021effe0
#define SortAndRefreshTransferRecordColumn target_021f5310
#define SetTransferRecordActionButtons target_021f5a68
#define SetTransferPanelCallback target_021fbcd8
#define SetTransferPromptCallback target_021fc004
#define SetTransferSlotEnabled target_0220185c
#define DisableAllTransferSlots target_0220193c
#define ConfigureTransferTransition target_0220276c
#define StartTransferPromptAnimation target_02202800
#define GetTransferRecordSlotAtOffset target_021f5b68
#define GetTransferRecordActionValue target_021f5cd0
#define CheckTransferPromptState target_021fc1f4
#define ValidateTransferArchive target_022013c0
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


 PlaySoundEffectAlt();
 ResetMenuSoundState();
 HideTransferPromptControls();
 UpdateTransferSessionCheckState();
 SortAndRefreshTransferRecordColumn();
 SetTransferRecordActionButtons();
 SetTransferPanelCallback();
 SetTransferPromptCallback();
 SetTransferSlotEnabled();
 DisableAllTransferSlots();
 ConfigureTransferTransition();
 StartTransferPromptAnimation();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_02203aec;
extern M2C_UNK target_02205760;
extern M2C_UNK target_02205da0;
extern M2C_UNK target_02205db0;
extern M2C_UNK target_02205db8;
extern M2C_UNK target_02205df0;
extern M2C_UNK target_02206298;
extern M2C_UNK target_02206338;
extern s32 GetTransferRecordSlotAtOffset();
extern s32 GetTransferRecordActionValue();
extern s32 CheckTransferPromptState();
extern s32 ValidateTransferArchive();
extern s8 *target_021a2b90;

u8 GetTransferRecordByte(void *arg0, s32 arg1) {
    s32 temp_r2;
    s8 *temp_r3;

    temp_r2 = M2C_FIELD(target_021a2b90, s32 *, 0xF64);
    temp_r3 = target_021a2b90 + 0xF64;
    switch (temp_r2) {
    case 0:
        return M2C_FIELD(&temp_r3[arg1], u8 *, 0x7C54);
    case 1:
        return M2C_FIELD(&temp_r3[arg1], u8 *, 0xE948);
    case 2:
        return M2C_FIELD(((u8 *)((M2C_FIELD(target_021a2b90, s32 *, 0xF94) * 0x30) + (s32) temp_r3) + arg1), u8 *, 0x14B64);
    default:
        return 0U;
    }
}
