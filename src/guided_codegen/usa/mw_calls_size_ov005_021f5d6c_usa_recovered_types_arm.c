/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetTransferScrollDirection ov005_021f5d6c_usa_recovered_types
#define ResetMenuSoundState target_02005f8c
#define UpdateTransferSessionCheckState target_021effe0
#define SortAndRefreshTransferRecordColumn target_021f5310
#define SetTransferRecordActionButtons target_021f5a68
#define SetTransferPanelCallback target_021fbcd8
#define SetTransferPromptCallback target_021fc004
#define SetTransferSlotEnabled target_0220185c
#define DisableAllTransferSlots target_0220193c
#define ConfigureTransferTransition target_0220276c
#define StartTransferPromptAnimation target_02202800
#define StartTransferPayloadLoad target_022034c8
#define StartTransferPayloadLoadAlt target_02203508
#define GetTransferContext_020263b8 target_020263b8
#define FindLatestTransferRecordByDate target_021f60fc
#define Transfer_Call02022294 target_020266e4
#define GetTransferRecordSlotAtOffset target_021f5b68
#define GetTransferRecordActionValue target_021f5cd0
#define ValidateTransferArchive target_022013c0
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


 ResetMenuSoundState();
 UpdateTransferSessionCheckState();
 target_021f2db0();
 SortAndRefreshTransferRecordColumn();
 SetTransferRecordActionButtons();
 SetTransferPanelCallback();
 SetTransferPromptCallback();
 SetTransferSlotEnabled();
 DisableAllTransferSlots();
 ConfigureTransferTransition();
 StartTransferPromptAnimation();
 StartTransferPayloadLoad();
 StartTransferPayloadLoadAlt();
M2C_UNK * GetTransferContext_020263b8();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205760;
extern M2C_UNK target_02205da0;
extern M2C_UNK target_02205db0;
extern M2C_UNK target_02205db8;
extern M2C_UNK target_02205df0;
extern M2C_UNK target_02205fa0;
extern M2C_UNK target_02206298;
extern M2C_UNK target_02206338;
extern s32 *target_021a2b90;
extern s32 FindLatestTransferRecordByDate();
s32 Transfer_Call02022294();
s32 GetTransferRecordSlotAtOffset();
s32 GetTransferRecordActionValue();
s32 ValidateTransferArchive();
s32 GetTransferBuffer_02202904();

s32 GetTransferScrollDirection(void) {
    s32 temp_r1;
    s32 *temp_r0;
    s32 temp_r0_2;

    temp_r0 = (void *)((u8 *)target_021a2b90 + 0xf64);
    temp_r1 = M2C_FIELD(temp_r0, s32 *, 0xc);
    temp_r0_2 = M2C_FIELD(temp_r0, s32 *, 0x8);
    if (temp_r0_2 == temp_r1) {
        return 0;
    }
    if (temp_r0_2 < temp_r1) {
        return 2;
    }
    return 1;
}
