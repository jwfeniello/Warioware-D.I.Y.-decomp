/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetAndStartTransferPrompt ov005_021e8ed8_usa_m2c_objects_sweep_sp2p4_args
#define ChangeTransferState_021e8f34 ov005_021e8f34_usa_m2c_objects_sweep_sp2p4_args
#define OpenTransferMenuMessagePrompt ov005_021e9364_usa_m2c_objects_sweep_sp2p4_both
#define StartTransferPromptAnim5cc0 ov005_021e93ec_usa_m2c_objects_sweep_sp2p4_args
#define StartTransferPromptIfChannelIdle ov005_021e988c_usa_m2c_objects_sweep_sp2p4_args
#define SetTransferPanelCallback target_021fbcd8
#define StartTransferPromptAnimation target_02202800
#define StartTransferPromptWithSound target_021fb6cc
#define ResetTransferPromptTransition target_021e8818
#define OpenMenuMessage_021e8938 target_021e8938
#define HideTransferPromptAndRestart target_021fbd50
#define DisableAllTransferSlots target_0220193c
#define IsChannelIdle target_0201dc28
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK ResetTransferPromptTransition();
M2C_UNK OpenMenuMessage_021e8938();
M2C_UNK StartTransferPromptWithSound();
M2C_UNK SetTransferPanelCallback();
M2C_UNK HideTransferPromptAndRestart();
M2C_UNK DisableAllTransferSlots();
M2C_UNK StartTransferPromptAnimation();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02204fa0;
extern M2C_UNK target_02205248;
extern M2C_UNK target_02205c70;
extern M2C_UNK target_02205c78;
extern M2C_UNK target_02205cc0;
extern M2C_UNK target_02205cd0;
extern M2C_UNK target_022063d8;
extern s32 target_021a2b34;
s32 IsChannelIdle();
s32 MarkTransferPromptRequestAndCheckIdle();

void ResetAndStartTransferPrompt(void *arg0) {
    StartTransferPromptWithSound();
    DisableAllTransferSlots(arg0);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_022063d8, const Copy2 *, 0x0), 1);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void ChangeTransferState_021e8f34(M2C_UNK arg0) {
    HideTransferPromptAndRestart(arg0, 0, M2C_FIELD(&target_02205248, const Copy2 *, 0x0), 0);
}

void OpenTransferMenuMessagePrompt(void *arg0) {
    s32 temp_r0;

    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205cd0, const Copy2 *, 0x0), 0);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x25E8);
    switch (temp_r0) {
    case 0:
        ResetTransferPromptTransition(arg0);
        break;
    case 1:
        OpenMenuMessage_021e8938(arg0);
        break;
    }
    M2C_FIELD(arg0, Copy2 *, 0x2588) = M2C_FIELD(&target_02204fa0, const Copy2 *, 0xd28);
    StartTransferPromptWithSound(arg0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void StartTransferPromptAnim5cc0(void *arg0) {
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205cc0, const Copy2 *, 0x0), 0);
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void StartTransferPromptIfChannelIdle(void *arg0, s32 arg1) {
    if (MarkTransferPromptRequestAndCheckIdle() == 0) {
        return;
    }
    if ((arg1 != 0) && (IsChannelIdle(target_021a2b34) == 0)) {
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 0x2551) == 0) {
        return;
    }
    M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) & ~0x80);
    SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205c78, const Copy2 *, 0x0), 0);
    if (arg1 != 0) {
        SetTransferPanelCallback(arg0, M2C_FIELD(&target_02205c70, const Copy2 *, 0x0), 0);
    }
    StartTransferPromptAnimation(arg0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

