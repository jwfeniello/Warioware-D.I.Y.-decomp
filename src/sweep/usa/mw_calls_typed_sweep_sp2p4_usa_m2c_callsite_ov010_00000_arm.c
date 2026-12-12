/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSceneTransition_021de8b4 ov010_021de8b4_usa_m2c_callsite_sweep_sp2p4_natural
#define CallInitializeScenePromptControls target_0203566c_a3
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_0219f010;
void  CallInitializeScenePromptControls(s32, s32, s32);
void target_021dea88(void *);

void StartSceneTransition_021de8b4(void *arg0) {
    M2C_FIELD(&target_0219f010, s32 *, 0xD8) = 0x1E;
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 1;
    CallInitializeScenePromptControls((s32) arg0, (s32) &target_0219f010, 1);
    target_021dea88(arg0);
}

