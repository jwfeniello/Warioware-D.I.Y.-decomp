/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSoundMenuControl_021de6f0 ov018_021de6f0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ConstructImageBuffer target_01ff81c4
#define ConstructArrayElements target_020b5f70
#define gNoCallback target_020bfc00
#define DestructWidget_02012898 target_02012898
#define InitSoundHandle target_02005b54
#define ConstructMenuControlBase target_0200fe84
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define DestroySoundHandle target_02005b70
#define DestructImageBuffer target_01ff81fc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/music_editor.h"

extern MusicCallback gNoCallback; /* empty callback */
extern M2C_UNK target_02207e0c;
s32 DestroySoundHandle(void *);
s32 DestructWidget_02012898(void *);
void * DestructImageBuffer(void *);
void * InitSoundHandle(void *);
void * ConstructMenuControlBase(void);
void * ConstructMenuControlBaseB(void *);
void * ConstructWidgetList_02011758(void *);
void ConstructImageBuffer(void *);
void ConstructArrayElements(void *, s32, s32, void *, void *);

/* Constructor of the instrument picker panel. ConstructMenuControlBase is
 * called without an argument: `picker` is still in r0. */
MusicInstrumentPicker *ConstructSoundMenuControl_021de6f0(MusicInstrumentPicker *picker) {
    ConstructMenuControlBase();
    *(M2C_UNK **)&picker->base = &target_02207e0c; /* probably the vtable */
    ConstructImageBuffer(picker->images[0]);
    ConstructImageBuffer(picker->images[1]);
    ConstructImageBuffer(picker->images[2]);
    ConstructArrayElements(picker->images[3], 14, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructMenuControlBaseB(&picker->list380);
    ConstructArrayElements(picker->widgets458, 40, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&picker->list3DD8);
    ConstructArrayElements(picker->widgets3EB0, 47, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(picker->sounds, MUSIC_MELODIC_TRACKS, 8, InitSoundHandle, DestroySoundHandle);
    InitSoundHandle(&picker->sounds[MUSIC_RHYTHM_TRACK]);
    picker->song = 0;
    picker->pattern = 0;
    picker->instrument = 0;
    picker->instrument8275 = 0;
    picker->demoPlaying = 1;
    picker->demoStep = 0x10;
    picker->onInstrumentSelect = gNoCallback;
    picker->onGroupSelect = gNoCallback;
    return picker;
}
