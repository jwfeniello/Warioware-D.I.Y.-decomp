/* The microphone input: class CMic (0x30 bytes, main 0x020176e8, vtable
 * 0x020c0904) with a pitch detector and a tracker that turns the detected
 * notes into a steady one. The Music Editor sings notes in with it, the
 * factory settings test the microphone with it. Main 0x02017ab4-0x0201856c.
 *
 * C and C++ compatible, plain C types only. */
#ifndef WWDIY_MIC_INPUT_H
#define WWDIY_MIC_INPUT_H

#define MIC_INPUT_CAT2(a, b) a##b
#define MIC_INPUT_CAT(a, b) MIC_INPUT_CAT2(a, b)
#define MIC_INPUT_FIELD(type, field, offset) \
    typedef char MIC_INPUT_CAT(mic_input_check_, __LINE__)[ \
        ((unsigned long)&((type *)0)->field == (offset)) ? 1 : -1]

/* A ring of the last 32 bytes (GetRingBufferEntry). */
#define BYTE_RING_SIZE 32
typedef struct ByteRing {
    unsigned char bytes[BYTE_RING_SIZE];
    unsigned count;                /* 0x20 entries, at most 32 */
    unsigned next;                 /* 0x24 index the next byte goes to */
} ByteRing;

/* PushTrackedNote (0x02017e8c) adds each frame's note, ReadTrackedNote
 * (0x02017f24) reads the current one. */
typedef struct NoteTracker {
    unsigned char note;            /* 0x00 current note, 0 none */
    unsigned frames;               /* 0x04 notes pushed since the last read */
    unsigned char silent : 1;      /* 0x08 bit 0 no note */
    unsigned char noteAfterSilence : 1; /* bit 1 a note was pushed while silent */
    unsigned char noteStarted : 1; /* bit 2 the last read found a note after silence */
    ByteRing notes;                /* 0x0C the detected notes */
    ByteRing modes;                /* 0x34 the most frequent of the last 8 notes, per push */
} NoteTracker;
MIC_INPUT_FIELD(NoteTracker, notes, 0x0C);
MIC_INPUT_FIELD(NoteTracker, modes, 0x34);

typedef struct MicInput {
    void *vtable;
    unsigned char pad4[0x30 - 0x04];             /* CMic: the sample buffer */
    unsigned char pitchDetector[0xFB8 - 0x30];   /* 0x30 InitPitchDetector, DetectPitch */
    int pitch;                     /* 0xFB8 the note DetectPitch found */
    unsigned char padFBC[0xFD4 - 0xFBC];
    NoteTracker tracker;           /* 0xFD4 */
    int frames;                    /* 0x1030 updates since the start (UpdateMicPitchLevel) */
    unsigned char enabled : 1;     /* 0x1034 bit 0 sampling runs */
} MicInput;
MIC_INPUT_FIELD(MicInput, pitch, 0xFB8);
MIC_INPUT_FIELD(MicInput, tracker, 0xFD4);
MIC_INPUT_FIELD(MicInput, frames, 0x1030);
typedef char mic_input_size_check[sizeof(MicInput) == 0x1038 ? 1 : -1];

#endif
