/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PushControlAnimationKeyframe main_0200d840_usa_m2c_consensus_integers_sweep_sp2p4_cast_implicit
#define PushAnimationKeyframe target_0200d7bc
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void PushAnimationKeyframe(void *, u16, s16, s16, s16, u8, u8, s16);
void UpdateAnimationTimer(void *);

void PushControlAnimationKeyframe(void *arg0, s32 arg1) {
    UpdateAnimationTimer(arg0);
    PushAnimationKeyframe(arg0, 0U, -1, 0, 0, 1U, 1U, -1);
    PushAnimationKeyframe(arg0, 0x10U, -1, 0, (0 - (s16) (arg1 * 2)), 2U, 1U, -1);
    PushAnimationKeyframe(arg0, 0x18U, -1, 0, 0, 0U, 1U, -1);
    PushAnimationKeyframe(arg0, 0x20U, -1, 0, 0, 0U, 1U, -1);
    M2C_FIELD(arg0, u8 *, 8) = (u8) (M2C_FIELD(arg0, u8 *, 8) | 2);
}

