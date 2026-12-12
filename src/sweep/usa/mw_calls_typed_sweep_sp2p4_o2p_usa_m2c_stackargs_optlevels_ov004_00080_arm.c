/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmAllEntriesAndPlaySound ov004_021e7c28_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfirmEntriesState target_021e6478
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

void PlaySoundEffect(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void ConfirmEntriesState(void *);

void ConfirmAllEntriesAndPlaySound(void *arg0, void *arg1) {
    s32 outgoing_0;
    s32 var_r9;

    if (((u32) (M2C_FIELD(arg1, u8 *, 0x21) << 0x19) >> 0x1F) == 0) {
        return;
    }
    M2C_FIELD(arg0, s8 *, 0x2B49) = 0;
    var_r9 = 1;
    do {
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, (void *) ((var_r9 * 0x170) + (s32) (arg0 + 0x18630)), M2C_FIELD(arg0, u8 *, 0x2B72), 0, outgoing_0);
        var_r9 += 1;
    } while (var_r9 <= 0xA);
    ConfirmEntriesState(arg0);
    PlaySoundEffect(arg0 + 0x120, 0x2D);
    StopSoundHandle_02005be0(arg0 + 0x128, 0);
}

