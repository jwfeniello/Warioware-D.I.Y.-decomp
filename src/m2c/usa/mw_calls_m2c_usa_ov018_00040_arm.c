/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowPrompt_021e4f78 ov018_021e4f78_usa_m2c
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;

 ActivateButtonAndPlaySound();

void ShowPrompt_021e4f78(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, 0);
}

