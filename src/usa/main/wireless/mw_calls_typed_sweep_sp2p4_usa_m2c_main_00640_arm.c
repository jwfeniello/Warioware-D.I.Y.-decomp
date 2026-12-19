/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetSungNote main_02018490_usa_m2c_sweep_sp2p4_byte
#define ReadTrackedNote target_02017f24
/* NAMES END */
#include "wwdiy/mic_input.h"

void ReadTrackedNote(NoteTracker *tracker, unsigned count);

/* The note sung into the microphone, 0 for none: the steady note over the
 * last `count` frames. While the microphone is off, the last one read. */
unsigned char GetSungNote(MicInput *mic, unsigned count)
{
    if (mic->enabled != 0) {
        ReadTrackedNote(&mic->tracker, count);
    }
    return mic->tracker.note;
}
