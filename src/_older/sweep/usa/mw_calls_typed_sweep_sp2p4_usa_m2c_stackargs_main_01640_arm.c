/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowButtonStateAndPlaySound main_02037bd4_usa_m2c_stackargs_sweep_sp2p4_byte
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define __dynamic_cast target_020b6384
#define PlaySoundEffect target_02005ba4
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 gTypeInfoCDisplayObject;
extern s32 gTypeInfoCSprite;
s32 __dynamic_cast(s32 *, M2C_UNK *, M2C_UNK *, s32);
void PlaySoundEffect(void *, s32);
void SetEntryAnimation(void *, s32, s32);

void ShowButtonStateAndPlaySound(void *arg0, void *arg1, u8 arg2, s32 arg3, s32 arg4) {
    s16 temp_r2;
    void *temp_r4;
    void *var_r1;

    var_r1 = arg1;
    if (var_r1 != NULL) {
        var_r1 = (void *) __dynamic_cast((s32 *) var_r1, &gTypeInfoCDisplayObject, &gTypeInfoCSprite, -1);
    }
    temp_r4 = M2C_FIELD(var_r1, void **, 4);
    SetEntryAnimation(var_r1, (s32) arg2, arg3);
    temp_r2 = M2C_FIELD(temp_r4, s16 *, 0x14);
    if (temp_r2 == -1) {
        return;
    }
    PlaySoundEffect(((void *)arg0) + 0x120, (s32) (s16) (temp_r2 + arg4));
}

