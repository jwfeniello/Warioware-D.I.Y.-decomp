/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildGeneratorMelodicPhrase ov018_021fa5a8_usa_BuildGeneratorMelodicPhrase
#define GetScaleNotePitch target_021fad88
#define GetScaleDegreeForPitch target_021fadf0
#define gRandom target_01ffe200
#define NextMicrogameRandomValue target_01ff8024
#define ChooseGeneratorChordTone target_021faf94
#define ComputeOctaveShiftTowardPitch target_021fac44
#define FindMatchingGeneratorPhrases target_021fab04
#define FitPitchToEditorRange target_021facec
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;

struct Chord {
    u8 root;
    u8 kind;
    s8 notes[5];
};

struct Fragment {
    u8 count;
    u8 type;
    u8 flags;
    s8 degrees[4];
};

struct Generator {
    u8 pad[0x350e];
    u8 style;          /* 0x350e */
    u8 length;
    u8 mode;
    s8 sequence[8];
    s8 bass;
    s8 low;            /* 0x351a */
    s8 high;           /* 0x351b */
    Chord chords[8];
    u8 count;          /* 0x3554 */
    u8 current;
    s8 notes[8];       /* 0x3556 */
    u8 spare[2];
    Chord *roots;      /* 0x3560 */
    u8 gap[28];
    Fragment *fragments; /* 0x3580 */
};

extern "C" {
extern const s8 target_02200504[][7];
extern u8 gRandom[];
u32 NextMicrogameRandomValue(void *rng);
s8 ChooseGeneratorChordTone(Generator *s, Chord chord, int previous, int last);
int GetScaleDegreeForPitch(Generator *s, int note);
int ComputeOctaveShiftTowardPitch(Generator *s, int note, int target, int range);
int FindMatchingGeneratorPhrases(Generator *s, int *out, int max, u8 root, u8 remaining, s8 degree, int position);
s8 GetScaleNotePitch(Generator *s, int base, int degree);
s8 FitPitchToEditorRange(Generator *s, int previous, int note, int range);
}

#define FRAG(i) (&s->fragments[(i)])
#define OCTAVE(f) ((((f)->degrees[0]) - 1) / 7 * -12)

/* Song generator: composes a phrase of `length` notes over a chord into
 * `notes`. The first note is a chord tone near `previous`. After it, phrases
 * from the table that start on the same scale degree are tried, those that
 * leave the editor's range or the style's scale are dropped, and one of the
 * rest is taken at random, until the phrase is full. At position 4, probably
 * the end of the song, phrases that end on the chord's root count twice. */
extern "C" int BuildGeneratorMelodicPhrase(Generator *s, Chord chord, u32 length, int previous, int position)
{
    int melodic = 0;
    if (s->style == 2 || s->style == 3 || s->style == 4)
        melodic = 1;
    int root = chord.notes[0];
    int base = root;

    int first = ChooseGeneratorChordTone(s, chord, previous, (position == 4 || length == 1) ? 1 : 0);
    if (!melodic)
        first = GetScaleNotePitch(s, first, 1);

    int adjust = 0;
    if (previous != -1) {
        for (int range = 4; range < 12; range += 2) {
            adjust = FitPitchToEditorRange(s, previous, first, range);
            if (adjust != -1)
                break;
        }
    }

    s->notes[0] = (s8)(first + adjust);
    int repeated = 1;
    s->count = 1;
    if (previous != s->notes[0])
        repeated = 0;

    int scale = 1;
    if (melodic)
        base = s->roots->notes[0];
    else
        scale = GetScaleDegreeForPitch(s, root);

    int tonic = root % 12;

    for (;;) {
        if (s->count >= length) break;
        /* frame order as in retail: chosen at sp+0x54, candidates right above it */
        int lists[2 + 128 + 128];
        int *chosen = lists + 2;
        int *candidates = lists + 2 + 128;
        lists[1] = -1; /* retail keeps its -1 constant in the slot just below chosen[] */
        int last = s->notes[s->count - 1];
        int degree = (GetScaleDegreeForPitch(s, last) + 7 - scale) % 7 + 1;
        u8 remaining = (u8)(length - (s->count - 1));
        int total = FindMatchingGeneratorPhrases(s, candidates, 128, chord.root, remaining, (s8)degree, position);
        int shift = ComputeOctaveShiftTowardPitch(s, last, GetScaleNotePitch(s, base, degree), 11);
        int found = 0;

        for (int i = 0; i < total; i++) {
            int index = candidates[i];
            if (repeated && FRAG(index)->type == 0x20)
                continue;
            Fragment *p = FRAG(index);
            int oct = OCTAVE(p);
            int invalid = 0;
            int ends = 0;
            for (int j = 1; j < p->count; j++) {
                int n = oct + (shift + GetScaleNotePitch(s, base, p->degrees[j]));
                u8 d = (u8)((GetScaleDegreeForPitch(s, (s8)n) - 1) % 7);
                if (n < 0 || n > 24 || n < s->high - 17 || n > s->low + 17 ||
                    target_02200504[s->style][d] == -1) {
                    invalid = 1;
                    break;
                }
                p = FRAG(index);
                if (j == p->count - 1 && remaining == p->count && n % 12 == tonic)
                    ends = 1;
            }
            if (!invalid) {
                chosen[found++] = index;
                if (ends && position == 4)
                    chosen[found++] = index;
            }
        }

        if (found != 0) {
            int index = chosen[NextMicrogameRandomValue(gRandom) % (u32)found];
            int oct = OCTAVE(FRAG(index));
            for (int j = 1; j < FRAG(index)->count; j++) {
                int n = oct + (shift + GetScaleNotePitch(s, base, FRAG(index)->degrees[j]));
                s->notes[s->count++] = (s8)n;
            }
            repeated = 0;
            if (s->count >= 2 && s->notes[s->count - 1] == s->notes[s->count - 2])
                repeated = 1;
        } else {
            for (;;) {
        if (s->count >= length) break;
                s->notes[s->count] = s->notes[s->count - 1];
                s->count++;
            }
        }
    }
    return 0;
}
