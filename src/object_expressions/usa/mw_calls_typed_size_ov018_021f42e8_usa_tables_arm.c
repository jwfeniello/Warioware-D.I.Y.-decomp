/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayArrangementDrumPreview ov018_021f42e8_usa_tables
#define gMusicSong target_021a2c1c
#define GetCurrentSoundSelectionByte target_021f78a0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define NNS_SndPlayerSetVolume target_0208c368
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/music.h"

M2C_UNK SetSpriteAnimationIndex();
M2C_UNK SetControlVisibility();
M2C_UNK NNS_SndPlayerSetVolume();
M2C_UNK SndPlayerSetTrackPan();
M2C_UNK NNS_SndPlayerSetTempoRatio();
M2C_UNK NNS_SndArcPlayerStartSeqArcEx();
extern u8 target_0219f010[];
extern s8 target_021fef78[]; /* pan for each pan index */
extern u8 target_021fef80[]; /* volume for each volume index */
extern MusicSong *gMusicSong;
s16 _s32_div_f();
u32 GetCurrentSoundSelectionByte();

#define DRUM_SEQ_ARC 6      /* sequence archive of the drum sounds */
#define DRUMS_PER_KIT 14
#define RHYTHM_TRACK 4

/* Plays one drum sound of pattern `pattern` of gMusicSong
 * on the handle at scene + 0x2598, if the byte at target_0219f010 + 0xd0 is
 * set: sequence `kit * 14 + drum` of the drum archive, with the pattern's
 * rhythm-track volume and pan, at the tempo from GetCurrentSoundSelectionByte
 * (BPM = 60 + 10 * value, or 120 when it returns -1). Then shows the
 * control at 0xe424 and sets the sprite at 0xe4ec. */
void PlayArrangementDrumPreview(u8 *scene, s32 pattern, s32 player, s32 drum) {
    MusicPattern *p;
    s32 bpm;
    u32 tempo;

    if (target_0219f010[0xD0] != 0) {
        p = &gMusicSong->patterns[pattern];
        NNS_SndArcPlayerStartSeqArcEx(scene + 0x2598, player, -1, -1, DRUM_SEQ_ARC,
                                      ((u8)p->drum_kit * DRUMS_PER_KIT) + drum);
        NNS_SndPlayerSetVolume(scene + 0x2598, target_021fef80[(u8)p->volume[RHYTHM_TRACK]]);
        SndPlayerSetTrackPan(scene + 0x2598, 0xFFFF, target_021fef78[(u8)p->pan[RHYTHM_TRACK]]);
        tempo = GetCurrentSoundSelectionByte(scene);
        if (tempo == -1U) {
            bpm = 120;
        } else {
            bpm = (tempo * 10) + 60;
        }
        NNS_SndPlayerSetTempoRatio(scene + 0x2598, (u16)_s32_div_f(bpm << 8, 120));
        SetControlVisibility(scene + 0xE424, 1);
        SetSpriteAnimationIndex(scene + 0xE4EC, 0x14E);
    }
}
