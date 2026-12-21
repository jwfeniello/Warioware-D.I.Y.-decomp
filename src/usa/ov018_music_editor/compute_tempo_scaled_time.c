typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

/* _s32_div_f is declared with a third argument here: the retail call passes
 * the divisor's factor on in r2. target_020b3f68 is the same function. */
s32  _s32_div_f(s32, s32, s32);
s32 target_020b3f68(s32, s32);
u8 GetShownSongTempo(ArrangementScene *);

/* Scales the playback position by the tempo: position / ((tempo + 6) *
 * 341), then divided by 60. tempo + 6 is the BPM / 10, so this probably
 * converts the position to time. The last quotient is left in r0 for the
 * caller although the function is declared void. */
void ComputeTempoScaledTime(ArrangementScene *scene) {
    s32 tempo6;

    tempo6 = GetShownSongTempo(scene) + 6;
    target_020b3f68(_s32_div_f(scene->timing.position, tempo6 * 0x155, tempo6), 60);
}
