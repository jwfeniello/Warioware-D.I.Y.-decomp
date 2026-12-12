/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSceneTransitionClearFlag ov014_021e1500_usa_m2c_callsite_sweep_sp2p4_natural
#define StartSceneTransition target_021e1528_a3
#define HideTransferPromptControls target_020387d4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_0219f010;
void  StartSceneTransition(void *, s32, s32);
void HideTransferPromptControls(void);

void StartSceneTransitionClearFlag(void *arg0) {
    HideTransferPromptControls();
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 0;
    StartSceneTransition(arg0, 0, (s32) &target_0219f010);
}

