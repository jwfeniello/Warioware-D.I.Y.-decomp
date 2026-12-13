/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetNoteTracker main_02017e5c_usa_ast
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

/* A ring of the last 32 bytes (PushRingBufferByte, GetRingBufferEntry). */
typedef struct ByteRing {
    u8 bytes[32];
    u32 count;                     /* 0x20 entries, at most 32 */
    u32 next;                      /* 0x24 index the next byte goes to */
} ByteRing;

/* CMic's note tracker (CMic + 0xFD4): AdvanceSampleRingBuffer pushes each
 * frame's detected note, UpdateSampledValue reads the current one. */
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

/* Empties a note tracker's ring of notes and sets it silent. The ring of
 * modes keeps its contents. */
void ResetNoteTracker(NoteTracker *tracker)
{
  tracker->notes.next = 0;
  tracker->notes.count = 0;
  tracker->note = 0;
  tracker->frames = 0;
  tracker->silent = 1;
  tracker->noteStarted = 0;
}
