/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneObjectAndRefresh ov007_021e0108_usa_m2c_sweep_sp2p4_byte
#define ResetSceneObjectAndPlaySound ov007_021e02dc_usa_m2c_sweep_sp2p4_byte
#define ActivateButtonAndPlaySound target_02037bd4
#define HideBgLayers_021e2bb4 target_021e2bb4
#define PlaySoundEffect target_02005ba4
#define InitTempoTiming target_020346e8
#define UpdateSceneControls_021e3714 target_021e3714
#define RefreshRecordPlaybackOrder target_021e37d0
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
 PlaySoundEffect();
 InitTempoTiming();
 ActivateButtonAndPlaySound();
 HideBgLayers_021e2bb4();
 UpdateSceneControls_021e3714();
 RefreshRecordPlaybackOrder();

void ResetSceneObjectAndRefresh(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
    InitTempoTiming(((void *)arg0) + 0x11F14, 0);
    M2C_FIELD(arg0, s32 *, 0x11F30) = 0;
    UpdateSceneControls_021e3714(arg0);
    HideBgLayers_021e2bb4(arg0);
}

void ResetSceneObjectAndPlaySound(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
    HideBgLayers_021e2bb4(arg0);
    RefreshRecordPlaybackOrder(arg0);
    M2C_FIELD(arg0, s32 *, 0x11F30) = 0;
    PlaySoundEffect(((void *)arg0) + 0xF350, 0x34);
}

