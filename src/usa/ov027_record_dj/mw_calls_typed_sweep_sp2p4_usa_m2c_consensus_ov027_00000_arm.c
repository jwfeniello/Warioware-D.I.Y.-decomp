/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructRecordDj ov027_021de7ac_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteRecordDj ov027_021de98c_usa_m2c_consensus_sweep_sp2p4_byte
#define __cxa_vec_cleanup target_020b6020
#define DestructDisplayContainer target_02012908
#define DestructSprite target_02012898
#define DestructSoundPlayer target_02005b70
#define vtable_CRPlay_021e24fc target_021e24fc
#define vtable_CRPlay target_021e255c
#define vtable_CRPlay_021e25cc target_021e25cc
#define DestructMotion target_0200cd04
#define DestructSceneBase target_0203553c
#define OperatorDelete_02002878 target_02002878
#define DestroySceneBuffers target_021df880
/* NAMES END */
typedef int s32;
#include "wwdiy/record_dj.h"

s32 ** DestructDisplayContainer(void *);
/* The scene's vtables: the construction table passed to the scene base
 * (021e236c), the class's own (021e24fc), the virtual base's (021e25cc)
 * and the control's (021e255c). */
extern s32 target_021e236c;
extern s32 vtable_CRPlay_021e24fc;
extern s32 vtable_CRPlay;
extern s32 vtable_CRPlay_021e25cc;
s32 DestructSoundPlayer(void *);
s32 DestructMotion(void *);
s32 DestructSprite(void *);
void * DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void __cxa_vec_cleanup(void *, s32, s32, void *);
void DestroySceneBuffers(RecordDj *);

#define VTABLE_AT(dj, offset) (*(s32 **)((u8 *)(dj) + (offset)))

/* Destroys the members in the reverse order of the constructor. */
#define DESTROY_RECORD_DJ_MEMBERS(dj) \
    VTABLE_AT(dj, 0) = &vtable_CRPlay_021e24fc; \
    VTABLE_AT(dj, RECORD_DJ_VIRTUAL_BASE) = &vtable_CRPlay_021e25cc; \
    VTABLE_AT(dj, 0x38) = &vtable_CRPlay; /* base.control */ \
    DestroySceneBuffers(dj); \
    DestructSoundPlayer(dj->sound); \
    DestructSoundPlayer(dj->drumVoice); \
    __cxa_vec_cleanup(dj->voices, MUSIC_MELODIC_TRACKS, 8, DestructSoundPlayer); \
    DestructSoundPlayer(dj->fade.sound); \
    DestructMotion(dj->fade.motion); \
    __cxa_vec_cleanup(dj->card, RECORD_DJ_CARDS, RECORD_DJ_SPRITE_SIZE, DestructSprite); \
    DestructDisplayContainer(&dj->cardList); \
    __cxa_vec_cleanup(dj->meters, MUSIC_TRACKS * RECORD_DJ_LEVEL_BARS, RECORD_DJ_SPRITE_SIZE, DestructSprite); \
    DestructDisplayContainer(&dj->meterList); \
    __cxa_vec_cleanup(dj->speakers, 2, RECORD_DJ_SPRITE_SIZE, DestructSprite); \
    DestructDisplayContainer(&dj->speakerList); \
    __cxa_vec_cleanup(dj->pads, RECORD_DJ_PADS, RECORD_DJ_SPRITE_SIZE, DestructSprite); \
    DestructDisplayContainer(&dj->padList); \
    __cxa_vec_cleanup(dj->effectControls, RECORD_DJ_EFFECT_CONTROLS, RECORD_DJ_SPRITE_SIZE, DestructSprite); \
    DestructDisplayContainer(&dj->effectList); \
    __cxa_vec_cleanup(dj->trackButtons, MUSIC_TRACKS, RECORD_DJ_SPRITE_SIZE, DestructSprite); \
    DestructDisplayContainer(&dj->trackList); \
    __cxa_vec_cleanup(dj->patternButtons, RECORD_DJ_PATTERN_BUTTONS, RECORD_DJ_SPRITE_SIZE, DestructSprite); \
    DestructDisplayContainer(&dj->patternList); \
    __cxa_vec_cleanup(dj->controls, RECORD_DJ_CONTROLS, RECORD_DJ_SPRITE_SIZE, DestructSprite); \
    DestructDisplayContainer(&dj->controlList); \
    __cxa_vec_cleanup(&dj->exitButton, 1, RECORD_DJ_SPRITE_SIZE, DestructSprite); \
    DestructDisplayContainer(&dj->exitList); \
    DestructSceneBase(dj, &target_021e236c)

/* The destructor. */
void * DestructRecordDj(RecordDj *dj) {
    DESTROY_RECORD_DJ_MEMBERS(dj);
    return dj;
}

/* The deleting destructor: the same, then frees the scene. */
void * DeleteRecordDj(RecordDj *dj) {
    DESTROY_RECORD_DJ_MEMBERS(dj);
    OperatorDelete_02002878(dj);
    return dj;
}
