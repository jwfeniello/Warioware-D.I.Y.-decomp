#include "wwdiy/nitro_libs.h"

extern void SND_SetTrackPan(int playerNo, u32 trackMask, int pan);

/* Moves the tracks in `trackMask` left (-128) or right (127). */
void NNS_SndPlayerSetTrackPan(volatile SndHandle *handle, u16 trackMask, int pan) {
    if (handle->player) {
        SND_SetTrackPan(handle->player->playerNo, trackMask, pan);
    }
}
