/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PushTrackedNote main_02017e8c_usa_ast
#define PushRingBufferByte target_02017ef0
#define EstimateMode target_020180a4
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

/* A ring of the last 32 bytes (PushRingBufferByte, GetRingBufferEntry). */
typedef struct ByteRing {
    u8 bytes[32];
    u32 count;                     /* 0x20 entries, at most 32 */
    u32 next;                      /* 0x24 index the next byte goes to */
} ByteRing;

/* CMic's note tracker (see ResetChannelContainerFields). */
typedef struct NoteTracker {
    u8 note;                       /* 0x00 current note, 0 none */
    u32 frames;                    /* 0x04 notes pushed since the last read */
    u8 silent : 1;                 /* 0x08 bit 0 no note */
    u8 noteAfterSilence : 1;       /* bit 1 a note was pushed while silent */
    u8 noteStarted : 1;            /* bit 2 the last read found a note after silence */
    ByteRing notes;                /* 0x0C the detected notes */
    ByteRing modes;                /* 0x34 EstimateMode of the last 8 notes, per push */
} NoteTracker;
#define NOTE_FIELD(field, offset)     typedef char note_check_##field[((unsigned long)&((NoteTracker *)0)->field == (offset)) ? 1 : -1]
NOTE_FIELD(notes, 0x0C);
NOTE_FIELD(modes, 0x34);

/* Probably the most common nonzero note of the newest `count` notes, or 0
 * when there are too few notes (0x020180a4, not matched). */
u8 EstimateMode(NoteTracker *tracker, unsigned count);
void PushRingBufferByte(ByteRing *ring, u8 value);

#define MODE_NOTES 8

/* Pushes a frame's detected note (0 none) into the note tracker: into
 * `notes`, then EstimateMode of the last 8 notes into `modes`, and counts
 * the frame. A mode of 0 makes the tracker silent; a note while silent
 * sets noteAfterSilence. */
void PushTrackedNote(NoteTracker *tracker, u8 note)
{
  u8 mode;
  PushRingBufferByte(&tracker->notes, note);
  mode = EstimateMode(tracker, MODE_NOTES);
  PushRingBufferByte(&tracker->modes, mode);
  tracker->frames = tracker->frames + 1;
  if (mode == 0)
  {
    tracker->silent = 1;
    return;
  }
  if (tracker->silent)
  {
    tracker->noteAfterSilence = 1;
  }
}
