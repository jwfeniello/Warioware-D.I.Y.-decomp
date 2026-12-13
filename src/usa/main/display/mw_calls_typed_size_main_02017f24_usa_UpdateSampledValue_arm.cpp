/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadTrackedNote main_02017f24_usa_UpdateSampledValue
#define GetRingBufferEntry target_02018080
/* NAMES END */
typedef unsigned char u8;

/* CMic's note tracker (see ResetChannelContainerFields, 0x02017e5c); only
 * the ring of modes is read here. */
struct NoteTracker {
  u8 note, pad[3];                  /* 0x00 */
  unsigned frames;                  /* 0x04 */
  unsigned char silent : 1, noteAfterSilence : 1, noteStarted : 1; /* 0x08 */
  char pad2[43];
  char modes[32];                   /* 0x34 the ring of modes */
  unsigned modeCount;               /* 0x54 its entries */
};
/* The entry `age` steps back from the newest of a ring (0 the newest). */
extern "C" u8 *GetRingBufferEntry(void *ring, unsigned age);

/* Reads the note of a note tracker after `count` frames: clears the
 * frame count and the flags, then looks at the newest `count` modes. The
 * note is the newest mode; if that is 0 but a note was pushed while
 * silent, the first nonzero mode among the next ones (as many as frames
 * were pushed since the last read) is used. No nonzero mode, or fewer
 * than `count`: note 0 and silent. noteStarted is set when a note is
 * found after silence. */
extern "C" void ReadTrackedNote(NoteTracker *tracker, unsigned count) {
  unsigned modes[32];
  unsigned frames = tracker->frames;
  unsigned wasSilent = tracker->silent, noteAfterSilence = tracker->noteAfterSilence;
  tracker->frames = 0;
  tracker->silent = 0;
  tracker->noteAfterSilence = 0;
  tracker->noteStarted = 0;
  if (tracker->modeCount < count) {
    tracker->note = 0;
    tracker->silent = 1;
    return;
  }
  int found = 0;
  for (unsigned i = 0; i < count; ++i) {
    modes[i] = *GetRingBufferEntry(tracker->modes, i);
    if (modes[i])
      ++found;
  }
  if (!found) {
    tracker->note = 0;
    tracker->silent = 1;
    return;
  }
  if (modes[0]) {
    tracker->note = modes[0];
    tracker->silent = 0;
  } else {
    tracker->silent = 1;
    tracker->note = 0;
    if (noteAfterSilence)
      for (unsigned i = 1; i < (frames <= count ? frames : count); ++i) {
        if (modes[i]) {
          tracker->note = modes[i];
          break;
        }
      }
  }
  if (tracker->note && wasSilent)
    tracker->noteStarted = 1;
}
