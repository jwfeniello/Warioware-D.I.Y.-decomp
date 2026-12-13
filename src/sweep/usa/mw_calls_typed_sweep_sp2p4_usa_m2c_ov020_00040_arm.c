/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTouchPanelTouched ov020_021e1980_usa_m2c_sweep_sp2p4_byte
#define SetPlayMusicTempo ov020_021e41c4_usa_m2c_sweep_sp2p4_natural
#define _s32_div_f target_020b3f68
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define GetTouchHistoryEntry target_02005950
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* The touch panel state (data_020c97d8, the touch history of the graphics
 * editor): the latest sample at +0x808 and, at +0x814, 1 when samples are
 * read from the history instead. */
typedef struct TouchSample {
    unsigned short pad[2];
    unsigned short touching;     /* 0x4 */
} TouchSample;
typedef struct TouchPanel {
    unsigned char pad[0x808];
    TouchSample latest;          /* 0x808 */
    unsigned char pad80E[0x814 - 0x80E];
    int useHistory;              /* 0x814 */
} TouchPanel;

/* NitroSystem: tempo ratio 0x100 = normal; pitch in 1/64 semitones. */
#define PITCH_SEMITONE 64
#define PITCH_RANGE (6 * PITCH_SEMITONE)   /* half an octave per doubling of the tempo */
#define ALL_TRACKS 0xFFFF

void NNS_SndPlayerSetTrackPitch();
void NNS_SndPlayerSetTempoRatio();
int _s32_div_f();
TouchSample *GetTouchHistoryEntry();

/* True when the stylus is down: the latest sample's `touching`, or that of
 * history entry 0 when the panel reads from its history. */
/* Older version, not used by the build: the current source of this function is src/typed/usa/mw_calls_typed_ov020_usa_0_1_arm.c. */
int IsTouchPanelTouched(TouchPanel *panel) {
    TouchSample *sample;

    if (panel->useHistory != 1) {
        sample = &panel->latest;
    } else {
        sample = GetTouchHistoryEntry(panel, 0);
    }
    if (sample->touching != 0) {
        return 1;
    }
    return 0;
}

/* Makes both music players follow gPlayTempo: tempo ratio tempo / 120, and
 * all tracks pitched up by 6 semitones per 120 bpm above 120, rounded down
 * to whole semitones. */
void SetPlayMusicTempo(MicrogamePlay *play) {
    NNS_SndPlayerSetTempoRatio(play->music, (unsigned short) _s32_div_f(gPlayTempo << 8, PLAY_TEMPO_BASE));
    NNS_SndPlayerSetTrackPitch(play->music, ALL_TRACKS,
        (_s32_div_f(gPlayTempo * PITCH_RANGE, PLAY_TEMPO_BASE) - PITCH_RANGE) & ~(PITCH_SEMITONE - 1));
    NNS_SndPlayerSetTempoRatio(play->music2, (unsigned short) _s32_div_f(gPlayTempo << 8, PLAY_TEMPO_BASE));
    NNS_SndPlayerSetTrackPitch(play->music2, ALL_TRACKS,
        (_s32_div_f(gPlayTempo * PITCH_RANGE, PLAY_TEMPO_BASE) - PITCH_RANGE) & ~(PITCH_SEMITONE - 1));
}
