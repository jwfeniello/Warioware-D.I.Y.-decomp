/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructRecordDj ov027_021de7ac_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteRecordDj ov027_021de98c_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyArray target_020b6020
#define DestructWidgetList_02012908 target_02012908
#define DestructWidget_02012898 target_02012898
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define DestructSceneBase target_0203553c
#define OperatorDelete_02002878 target_02002878
#define DestroySceneBuffers target_021df880
/* NAMES END */
typedef int s32;
typedef s32 M2C_UNK;
#include "wwdiy/record_dj.h"

M2C_UNK ** DestructWidgetList_02012908(void *);
/* The scene's vtables: the construction table passed to the scene base
 * (021e236c), the class's own (021e24fc), the virtual base's (021e25cc)
 * and the control's (021e255c). */
extern M2C_UNK target_021e236c;
extern M2C_UNK target_021e24fc;
extern M2C_UNK target_021e255c;
extern M2C_UNK target_021e25cc;
s32 DestroySoundHandle(void *);
s32 DestroyMemberAt20(void *);
s32 DestructWidget_02012898(void *);
void * DestructSceneBase(void *, void *);
void OperatorDelete_02002878(void *);
void DestroyArray(void *, s32, s32, void *);
void DestroySceneBuffers(RecordDj *);

#define VTABLE_AT(dj, offset) (*(M2C_UNK **)((u8 *)(dj) + (offset)))

/* Destroys the members in the reverse order of the constructor. */
#define DESTROY_RECORD_DJ_MEMBERS(dj)     VTABLE_AT(dj, 0) = &target_021e24fc;     VTABLE_AT(dj, RECORD_DJ_VIRTUAL_BASE) = &target_021e25cc;     VTABLE_AT(dj, 0x38) = &target_021e255c; /* base.control */     DestroySceneBuffers(dj);     DestroySoundHandle(dj->sound);     DestroySoundHandle(dj->drumVoice);     DestroyArray(dj->voices, MUSIC_MELODIC_TRACKS, 8, DestroySoundHandle);     DestroySoundHandle(dj->fade.sound);     DestroyMemberAt20(dj->fade.motion);     DestroyArray(dj->card, RECORD_DJ_CARDS, RECORD_DJ_SPRITE_SIZE, DestructWidget_02012898);     DestructWidgetList_02012908(&dj->cardList);     DestroyArray(dj->meters, MUSIC_TRACKS * RECORD_DJ_LEVEL_BARS, RECORD_DJ_SPRITE_SIZE, DestructWidget_02012898);     DestructWidgetList_02012908(&dj->meterList);     DestroyArray(dj->speakers, 2, RECORD_DJ_SPRITE_SIZE, DestructWidget_02012898);     DestructWidgetList_02012908(&dj->speakerList);     DestroyArray(dj->pads, RECORD_DJ_PADS, RECORD_DJ_SPRITE_SIZE, DestructWidget_02012898);     DestructWidgetList_02012908(&dj->padList);     DestroyArray(dj->effectControls, RECORD_DJ_EFFECT_CONTROLS, RECORD_DJ_SPRITE_SIZE, DestructWidget_02012898);     DestructWidgetList_02012908(&dj->effectList);     DestroyArray(dj->trackButtons, MUSIC_TRACKS, RECORD_DJ_SPRITE_SIZE, DestructWidget_02012898);     DestructWidgetList_02012908(&dj->trackList);     DestroyArray(dj->patternButtons, RECORD_DJ_PATTERN_BUTTONS, RECORD_DJ_SPRITE_SIZE, DestructWidget_02012898);     DestructWidgetList_02012908(&dj->patternList);     DestroyArray(dj->controls, RECORD_DJ_CONTROLS, RECORD_DJ_SPRITE_SIZE, DestructWidget_02012898);     DestructWidgetList_02012908(&dj->controlList);     DestroyArray(&dj->exitButton, 1, RECORD_DJ_SPRITE_SIZE, DestructWidget_02012898);     DestructWidgetList_02012908(&dj->exitList);     DestructSceneBase(dj, &target_021e236c)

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
