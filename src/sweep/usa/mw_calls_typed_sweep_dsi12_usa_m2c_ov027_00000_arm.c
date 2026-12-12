/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSceneMusic ov027_021deb74_usa_m2c_sweep_dsi12_natural
#define CallInitializeScenePromptControls target_0203566c
#define NNS_SndHeapLoadState target_0208dd2c
#define IsIdle target_0208dea0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 CallInitializeScenePromptControls();
 NNS_SndHeapLoadState();
 IsIdle();
 target_021dece0();
extern s32 target_0219f040;

void StartSceneMusic(void *arg0) {
    CallInitializeScenePromptControls();
    target_021dece0(arg0);
    NNS_SndHeapLoadState(target_0219f040, 2);
    IsIdle(0x25, target_0219f040);
}

