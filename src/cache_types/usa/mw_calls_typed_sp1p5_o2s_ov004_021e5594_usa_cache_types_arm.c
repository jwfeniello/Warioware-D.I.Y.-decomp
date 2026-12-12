/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleMenuButtonAction ov004_021e5594_usa_cache_types
#define ActivateButtonAndPlaySound target_02037bd4
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define PushControlAnimationKeyframe target_0200d840
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;

void UpdateAnimationTimer(void *);
void PushControlAnimationKeyframe(void *, s32);
void SetWidgetPosition(void *, s16, s16);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

void HandleMenuButtonAction(void *arg0, u8 arg1) {
    switch (arg1) {
case 0:
        ActivateButtonAndPlaySound(arg0, arg0 + 0x16240, 0U, 1, 0);
        ActivateButtonAndPlaySound(arg0, arg0 + 0x163B0, 0U, 0, 0);
        ActivateButtonAndPlaySound(arg0, arg0 + 0x16520, 0U, 0, 0);
        PushControlAnimationKeyframe(arg0 + 0x16264, 3);
        UpdateAnimationTimer(arg0 + 0x163D4);
        SetWidgetPosition(arg0 + 0x163B0, 0, 0);
        UpdateAnimationTimer(arg0 + 0x16544);
        SetWidgetPosition(arg0 + 0x16520, 0, 0);
        break;

case 1:
        ActivateButtonAndPlaySound(arg0, arg0 + 0x16240, 0U, 0, 0);
        ActivateButtonAndPlaySound(arg0, arg0 + 0x163B0, 0U, 1, 0);
        ActivateButtonAndPlaySound(arg0, arg0 + 0x16520, 0U, 0, 0);
        UpdateAnimationTimer(arg0 + 0x16264);
        SetWidgetPosition(arg0 + 0x16240, 0, 0);
        PushControlAnimationKeyframe(arg0 + 0x163D4, 3);
        UpdateAnimationTimer(arg0 + 0x16544);
        SetWidgetPosition(arg0 + 0x16520, 0, 0);
        break;

case 2:
        ActivateButtonAndPlaySound(arg0, arg0 + 0x16240, 0U, 0, 0);
        ActivateButtonAndPlaySound(arg0, arg0 + 0x163B0, 0U, 0, 0);
        ActivateButtonAndPlaySound(arg0, arg0 + 0x16520, 0U, 1, 0);
        UpdateAnimationTimer(arg0 + 0x16264);
        SetWidgetPosition(arg0 + 0x16240, 0, 0);
        UpdateAnimationTimer(arg0 + 0x163D4);
        SetWidgetPosition(arg0 + 0x163B0, 0, 0);
        PushControlAnimationKeyframe(arg0 + 0x16544, 3);
        break;
}
}
