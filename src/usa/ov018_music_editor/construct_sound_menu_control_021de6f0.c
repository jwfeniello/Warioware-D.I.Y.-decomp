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
void __cxa_vec_ctor(void *, s32, s32, void *, void *);

/* Constructor of the instrument picker panel. ConstructDisplayContainer is
 * called without an argument: `picker` is still in r0. */
MusicInstrumentPicker *ConstructSoundMenuControl_021de6f0(MusicInstrumentPicker *picker) {
    ConstructDisplayContainer();
    *(void **)&picker->base = gInstrumentPickerVtable; /* probably the vtable */
    ConstructImageBuffer(picker->images[0]);
    ConstructImageBuffer(picker->images[1]);
    ConstructImageBuffer(picker->images[2]);
    __cxa_vec_ctor(picker->images[3], 14, 0x28, ConstructImageBuffer, DestructImageBuffer);
    ConstructDisplayContainerB(&picker->list380);
    __cxa_vec_ctor(picker->widgets458, 40, 0x170, ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&picker->list3DD8);
    __cxa_vec_ctor(picker->widgets3EB0, 47, 0x170, ConstructSpriteB, DestructSprite);
    __cxa_vec_ctor(picker->sounds, MUSIC_MELODIC_TRACKS, 8, ConstructSoundPlayer, DestructSoundPlayer);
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
