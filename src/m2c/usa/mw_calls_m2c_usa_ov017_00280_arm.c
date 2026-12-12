/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitGraphicsToolScene ov017_021f9a3c_usa_m2c
#define ActivateButtonAndPlaySound target_02037bd4
#define RestoreGraphicsToolControls target_021fc8c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

 ActivateButtonAndPlaySound();
 RestoreGraphicsToolControls();

void InitGraphicsToolScene(void *arg0, M2C_UNK arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
    RestoreGraphicsToolControls(arg0);
}

