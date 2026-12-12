/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSceneMusic ov027_021deb74_usa_m2c_sweep_dsi12_natural
#define CallInitializeScenePromptControls target_0203566c
#define NNS_SndHeapLoadState target_0208dd2c
#define IsIdle target_0208dea0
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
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

