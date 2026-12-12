/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateModeSelectionWidget ov004_021e4f64_usa_m2c_sweep_sp2p4_byte
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define PushControlAnimationKeyframe target_0200d840
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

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

