/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneSelectionState ov011_021e0538_usa_field_argument
#define UpdateAnimationTimer target_0200d814
#define SetSceneViewModeControls target_021e3190
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void UpdateAnimationTimer(void *);
void SetSceneViewModeControls(void *, u8);

void ResetSceneSelectionState(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s8 *, 0x150BC) = 0;
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    UpdateAnimationTimer(arg1 + 0x24);
    M2C_FIELD(arg0, s8 *, 0x14948) = 0;
    SetSceneViewModeControls(arg0, M2C_FIELD(arg0, s8 *, 0x14948));
}
