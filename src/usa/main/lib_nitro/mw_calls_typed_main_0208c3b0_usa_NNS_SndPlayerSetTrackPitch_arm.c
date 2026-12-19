/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNS_SndPlayerSetTrackPitch main_0208c3b0_usa_NNS_SndPlayerSetTrackPitch
#define SND_SetTrackPitch target_02095f74
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void SND_SetTrackPitch(int playerNo, u32 trackMask, int pitch);

/* Bends the tracks in `trackMask`, in 1/64 semitones. */
void NNS_SndPlayerSetTrackPitch(volatile SndHandle *handle, u16 trackMask, int pitch) {
    if (handle->player) {
        SND_SetTrackPitch(handle->player->playerNo, trackMask, pitch);
    }
}
