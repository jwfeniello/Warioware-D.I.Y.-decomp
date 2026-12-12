/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartSpriteAnimation main_02042e00_usa_context
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

 StartWidgetMotion();
 UpdateAnimationTimer();

void RestartSpriteAnimation(s32 arg0, u8 arg1, s32 arg2) {
    if (arg1 != 0) {
        UpdateAnimationTimer(arg1 + 0x24);
        StartWidgetMotion(arg1 + 0x24, 0U, -1U, 0, 0, 0, (s32) (u8) arg2);
    }
}

