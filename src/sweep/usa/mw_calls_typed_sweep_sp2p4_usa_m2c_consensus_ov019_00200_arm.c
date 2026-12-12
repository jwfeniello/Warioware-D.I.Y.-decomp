/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePopupSideArrows ov019_021fc800_usa_m2c_consensus_sweep_sp2p4_natural
#define SetAnimationActive target_0200ee2c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void SetAnimationActive(void *, s32);

void UpdatePopupSideArrows(void *arg0) {
    SetAnimationActive(arg0 + 0x3A98, 0);
    SetAnimationActive(arg0 + 0x37B8, 0);
    SetAnimationActive(arg0 + 0x3C08, 0);
    SetAnimationActive(arg0 + 0x3928, 0);
    if ((s32) M2C_FIELD(arg0, s16 *, 0x1F326) > 0x60) {
        SetAnimationActive(arg0 + 0x3C08, 1);
        SetAnimationActive(arg0 + 0x3928, 1);
        return;
    }
    SetAnimationActive(arg0 + 0x3A98, 1);
    SetAnimationActive(arg0 + 0x37B8, 1);
}

