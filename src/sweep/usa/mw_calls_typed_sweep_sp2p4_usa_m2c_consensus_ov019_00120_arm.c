/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopEditorSoundIfFlagged ov019_021f0454_usa_m2c_consensus_sweep_sp2p4_natural
#define ConfirmEditorObjectRemoval ov019_021f0be0_usa_m2c_consensus_sweep_sp2p4_natural
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define SetEntryAnimation target_02011960
#define GetEditorRemainingSpace target_021f0d64
#define UpdatePopupSideArrows target_021fc800
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

s32 GetEditorRemainingSpace(void *);
void PlaySoundEffect(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void UpdatePopupSideArrows(void *);

void StopEditorSoundIfFlagged(s32 arg0, void *arg1) {
    if (((u32) (M2C_FIELD(arg1, u8 *, 0x21) << 0x19) >> 0x1F) == 0) {
        return;
    }
    UpdatePopupSideArrows((void *) arg0);
    StopSoundHandle_02005be0(arg0 + 0x29E0, 0);
    PlaySoundEffect(arg0 + 0x29D8, 0x30);
}

void ConfirmEditorObjectRemoval(s32 arg0, void *arg1) {
    s32 var_r0;

    if (((u32) (M2C_FIELD(arg1, u8 *, 0x21) << 0x19) >> 0x1F) == 0) {
        return;
    }
    if (GetEditorRemainingSpace((void *) arg0) >= 1) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        return;
    }
    SetEntryAnimation(arg0 + 0x13530, 0, 0);
    SetEntryAnimation(arg0 + 0x13DD0, 0, 0);
    PlaySoundEffect(arg0 + 0x29D8, 0xD0);
    StopSoundHandle_02005be0(arg0 + 0x29E0, 0);
}

