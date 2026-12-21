#include "wwdiy/nitro_libs.h"

extern void SND_SetTrackPitch(int playerNo, u32 trackMask, int pitch);

/* Bends the tracks in `trackMask`, in 1/64 semitones. */
void NNS_SndPlayerSetTrackPitch(volatile SndHandle *handle, u16 trackMask, int pitch) {
    if (handle->player) {
        SND_SetTrackPitch(handle->player->playerNo, trackMask, pitch);
    }
}
