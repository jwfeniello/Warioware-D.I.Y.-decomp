/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayMicrogameSound main_02033f14_usa_narrow_args
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define SndPlayerSetTrackPan target_0208c3d0_a2397056289
/* NAMES END */
#include "wwdiy/microgame_engine.h"
typedef int s32;

/* (handle, player, bank, priority, sequence archive, index in the archive) */
s32 NNS_SndArcPlayerStartSeqArcEx(s32, s32, s32, s32, s32, s32);

#define PAN_MIN (-0x80)
#define PAN_MAX 0x7F
#define ALL_TRACKS 0xFFFF          /* track bit mask */

/* Display slot 17 (playSound): plays sound `sound`, sequence `sound` of
 * sequence archive 7, on sound player 7, panned by the x position of its
 * source: (x + 32) / 2 - 64, clamped to -128..127. */
void PlayMicrogameSound(MicrogameDisplay *display, s32 sound, s32 x) {
    extern void SndPlayerSetTrackPan(void **, s32, s32);
    s32 index;
    s32 archive;
    s32 pan;

    pan = ((s32) (x + DISPLAY_SCREEN_OFFSET) >> 1) - 0x40;
    if (pan < PAN_MIN) {
        pan = PAN_MIN;
    }
    archive = DISPLAY_SOUND_ARCHIVE;
    index = sound;
    if (pan > PAN_MAX) {
        pan = PAN_MAX;
    }
    NNS_SndArcPlayerStartSeqArcEx((s32) display->soundPlayer, DISPLAY_SOUND_PLAYER, -1, -1, archive, index);
    SndPlayerSetTrackPan((void **) display->soundPlayer, ALL_TRACKS, pan);
}
