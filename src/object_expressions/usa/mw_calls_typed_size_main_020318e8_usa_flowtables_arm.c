/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsObjectAnimationNameTaken main_020318e8_usa_flowtables
#define HasObjectAnimationFrames target_0203099c
#define strcmp target_020ab570
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

s32 HasObjectAnimationFrames(s32, s32, s32);
s32 strcmp(u8 *, u8 *);

s32 IsObjectAnimationNameTaken(s32 arg0, s32 *arg1, s32 arg2, s32 arg3) {
    s32 var_r7;

    for (var_r7 = 0; var_r7 < 4; var_r7 += 1) {
    if ((var_r7 != arg3) && (HasObjectAnimationFrames(arg0, arg2, var_r7) != 0) && (strcmp((u8 *) ((var_r7 * 0x1C) + ((arg2 * 0x88) + (arg0 + 0xB11F))), (u8 *) arg1) == 0)) {
        return 1;
    }
    }
    return 0;
}

