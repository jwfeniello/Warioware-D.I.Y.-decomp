/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetAnimationAndClearSceneFlag_021f4ac0 ov018_021f4ac0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define UpdateAnimationTimer target_0200d814
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/music_editor.h"

extern MusicCallback gNoCallback; /* empty callback */
void UpdateAnimationTimer(void *);

/* Clears callbackA4 of `widget`, updates its motion timer and clears bit 7
 * of the scene's flags58. */
void ResetAnimationAndClearSceneFlag_021f4ac0(ArrangementScene *scene, MusicWidget *widget) {
    widget->callbackA4 = gNoCallback;
    UpdateAnimationTimer(widget->motion);
    scene->flags58 = (u8) (scene->flags58 & ~0x80);
}
