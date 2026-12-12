/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopAndPlaySoundIfFlagged ov017_021fa8a0_usa_m2c_consensus_sweep_sp2p4_natural
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void PlaySoundEffect(void *, s32);
void StopSoundHandle_02005be0(void *, s32);

void StopAndPlaySoundIfFlagged(s32 arg0, void *arg1) {
    if (((u32) (M2C_FIELD(arg1, u8 *, 0x21) << 0x19) >> 0x1F) == 0) {
        return;
    }
    StopSoundHandle_02005be0(arg0 + 0x2670, 0);
    PlaySoundEffect(arg0 + 0x2668, 0x30);
}

