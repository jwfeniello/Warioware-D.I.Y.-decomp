/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTransferChoiceWidgets ov005_02201a5c_usa_narrow_args
#define DynamicCast target_020b6384
#define IsTransferIdleFlagClear target_0220286c
#define SetEntryAnimation target_02011960
#define ActivateButtonAndPlaySound target_02037bd4_a3731669319
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 target_020c0544;
extern s32 target_020c0588;
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
s32 IsTransferIdleFlagClear(void *);
void SetEntryAnimation(void *, s32, s32);

void UpdateTransferChoiceWidgets(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    extern void ActivateButtonAndPlaySound(void *, void *, s32, s32, s32);
    s32 outgoing_0;
    void *var_r4;

    var_r4 = arg1;
    if (arg1 != NULL) {
        var_r4 = (void *) DynamicCast((s32 *) arg1, &target_020c0544, &target_020c0588, -1);
    }
    if ((arg2 != 0) && (M2C_FIELD(arg0, u8 *, 0x254F) == 0) && (arg3 != 0) && (IsTransferIdleFlagClear(arg0) != 0)) {
        outgoing_0 = 0;
        ActivateButtonAndPlaySound(arg0, arg1, arg2, 0, outgoing_0);
        return;
    }
    SetEntryAnimation(var_r4, arg2, 0);
}

