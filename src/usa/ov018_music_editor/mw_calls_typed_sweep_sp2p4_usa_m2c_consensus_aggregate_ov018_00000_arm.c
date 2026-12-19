/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSoundMenuControl_021de6f0 ov018_021de6f0_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ConstructImageBuffer target_01ff81c4
#define ConstructArrayElements target_020b5f70
#define gNoCallback target_020bfc00
#define DestructSprite target_02012898
#define ConstructSoundPlayer target_02005b54
#define ConstructDisplayContainer target_0200fe84
#define ConstructDisplayContainerB target_0200feb4
#define ConstructSpriteB target_02011758
#define gInstrumentPickerVtable target_02207e0c
#define DestructSoundPlayer target_02005b70
#define DestructImageBuffer target_01ff81fc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

extern MusicCallback gNoCallback; /* empty callback */
extern u8 gInstrumentPickerVtable[];
s32 DestructSoundPlayer(void *);
s32 DestructSprite(void *);
void * DestructImageBuffer(void *);
void * ConstructSoundPlayer(void *);
void * ConstructDisplayContainer(void);
void * ConstructDisplayContainerB(void *);
void * ConstructSpriteB(void *);
void ConstructImageBuffer(void *);
void ConstructArrayElements(void *, s32, s32, void *, void *);

/* Constructor of the instrument picker panel. ConstructDisplayContainer is
 * called without an argument: `picker` is still in r0. */
MusicInstrumentPicker *ConstructSoundMenuControl_021de6f0(MusicInstrumentPicker *picker) {
    ConstructDisplayContainer();
    *(void **)&picker->base = gInstrumentPickerVtable; /* probably the vtable */
    ConstructImageBuffer(picker->images[0]);
    ConstructImageBuffer(picker->images[1]);
    ConstructImageBuffer(picker->images[2]);
    ConstructArrayElements(picker->images[3], 14, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructDisplayContainerB(&picker->list380);
    ConstructArrayElements(picker->widgets458, 40, 0x170, ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&picker->list3DD8);
    ConstructArrayElements(picker->widgets3EB0, 47, 0x170, ConstructSpriteB, DestructSprite);
    ConstructArrayElements(picker->sounds, MUSIC_MELODIC_TRACKS, 8, ConstructSoundPlayer, DestructSoundPlayer);
    ConstructSoundPlayer(&picker->sounds[MUSIC_RHYTHM_TRACK]);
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
