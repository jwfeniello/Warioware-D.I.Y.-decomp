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
