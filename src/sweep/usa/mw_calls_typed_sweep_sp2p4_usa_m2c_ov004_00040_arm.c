/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateModeSelectionWidget ov004_021e4f64_usa_m2c_sweep_sp2p4_byte
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define PushControlAnimationKeyframe target_0200d840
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
 UpdateAnimationTimer();
 PushControlAnimationKeyframe();
 SetWidgetPosition();

void AnimateModeSelectionWidget(void *arg0, s32 arg1) {
    switch (arg1) {
    case 0:
        PushControlAnimationKeyframe(((void *)arg0) + 0x17514, 3);
        UpdateAnimationTimer(((void *)arg0) + 0x17684);
        SetWidgetPosition(((void *)arg0) + 0x17660, 0, 0);
        UpdateAnimationTimer(((void *)arg0) + 0x177F4);
        SetWidgetPosition(((void *)arg0) + 0x177D0, 0, 0);
        return;
    case 1:
        UpdateAnimationTimer(((void *)arg0) + 0x17514);
        SetWidgetPosition(((void *)arg0) + 0x174F0, 0, 0);
        PushControlAnimationKeyframe(((void *)arg0) + 0x17684, 3);
        UpdateAnimationTimer(((void *)arg0) + 0x177F4);
        SetWidgetPosition(((void *)arg0) + 0x177D0, 0, 0);
        return;
    case 2:
        UpdateAnimationTimer(((void *)arg0) + 0x17514);
        SetWidgetPosition(((void *)arg0) + 0x174F0, 0, 0);
        UpdateAnimationTimer(((void *)arg0) + 0x17684);
        SetWidgetPosition(((void *)arg0) + 0x17660, 0, 0);
        PushControlAnimationKeyframe(((void *)arg0) + 0x177F4, 3);
        return;
    }
}

