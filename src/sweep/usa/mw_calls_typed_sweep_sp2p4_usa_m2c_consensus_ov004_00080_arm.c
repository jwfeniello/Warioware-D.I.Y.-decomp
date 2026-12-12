/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleSceneSelectionButtonPress ov004_021e79f4_usa_m2c_consensus_sweep_sp2p4_byte
#define HandleTransferMenuButtonPress ov004_021e7ab0_usa_m2c_consensus_sweep_sp2p4_byte
#define PlaySoundEffect target_02005ba4
#define GetSceneSelectionIndex_021ea4b8 target_021ea4b8
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern u8 target_021a2b5d;
s16 GetSceneSelectionIndex_021ea4b8(void *, u8);
void PlaySoundEffect(void *, s32);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);

void HandleSceneSelectionButtonPress(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, M2C_FIELD(arg0, u8 *, 0x2B72), 1, 0);
    if (GetSceneSelectionIndex_021ea4b8(arg0, target_021a2b5d) != 0) {
        M2C_FIELD(arg0, s32 *, 0x2B54) = 2;
        M2C_FIELD(arg0, s16 *, 0x2B6E) = 0;
        MoveWidgetToAbsolutePositionAlt(((void *)arg0) + 0x23ABC, 0, 0x1C, 4U, 4U);
        PlaySoundEffect(((void *)arg0) + 0x120, 7);
        return;
    }
    if (((u32) (M2C_FIELD(arg1, u8 *, 0x1F) << 0x1A) >> 0x1A) == 0) {
        return;
    }
    PlaySoundEffect(((void *)arg0) + 0x120, 7);
}

void HandleTransferMenuButtonPress(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, M2C_FIELD(arg0, u8 *, 0x2B72), 1, 0);
    if (M2C_FIELD(arg0, u8 *, 0x2B3F) != GetSceneSelectionIndex_021ea4b8(arg0, target_021a2b5d)) {
        M2C_FIELD(arg0, s32 *, 0x2B54) = 1;
        M2C_FIELD(arg0, s16 *, 0x2B6E) = 0;
        MoveWidgetToAbsolutePositionAlt(((void *)arg0) + 0x23ABC, 0, -0x24, 4U, 4U);
        PlaySoundEffect(((void *)arg0) + 0x120, 7);
        return;
    }
    if (((u32) (M2C_FIELD(arg1, u8 *, 0x1F) << 0x1A) >> 0x1A) == 0) {
        return;
    }
    PlaySoundEffect(((void *)arg0) + 0x120, 7);
}

