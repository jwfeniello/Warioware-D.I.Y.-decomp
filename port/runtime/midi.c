// MIDI import into the music editor (overlay 18), and F9 RAM snapshots.
//
// The format is in docs/diy_music_format.md. A pattern is 32 sixteenth-note
// steps: 4 monophonic melodic tracks holding a note slot 0-24 (above the
// instrument's base note) per step, and a rhythm track with up to 4 drum hits
// (ids 0-13) per step. A record is a tempo plus up to 24 patterns.
//
// The import runs on the host between frames, while the game is halted:
//  - song arrangement scene: fills the whole record (*021a2c1c), tempo and
//    length included, after saving an undo snapshot;
//  - note editor scene: fills the pattern being edited (*021a2c50, index
//    *021a2bac) with the first 8 beats.
// Then the editor's own refresh functions redraw it.
#include "ds.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int port_overlay_active[];
extern u64 frame_count;

enum { STEPS = 32, PATTERN = 0x114, MAX_PATTERNS = 24, MAX_NOTES = 65536 };
enum {
    SONG_PTR = 0x021a2c1c,      // record being arranged (7-byte header + patterns)
    EDIT_PTR = 0x021a2c50,      // song whose pattern the note editor shows
    EDIT_INDEX = 0x021a2bac,    // that pattern's index
    VT_NOTE_EDITOR = 0x02207f6c,
    VT_ARRANGEMENT = 0x0220aa30,
};

// Lowest note (slot 0) of each instrument, from the SDAT's SEQARC_INST* sequences.
static const u8 inst_base[48] = {
    43, 55, 55, 55, 55, 55, 55, 55, 55, 48, 55, 31, 55, 55, 48, 55,
    55, 48, 55, 55, 55, 55, 55, 55, 55, 55, 55, 55, 55, 55, 55, 55,
    55, 55, 55, 55, 55, 55, 55, 55, 48, 48, 48, 60, 48, 60, 24, 31,
};

// General MIDI program -> D.I.Y. instrument.
static int gm_to_inst(int prog, double mean_pitch) {
    if (prog < 0) return mean_pitch < 48 ? 11 : 0;        // no program: bass if low, else piano
    if (prog == 6 || prog == 7) return 2;                 // harpsichord, clavinet
    if (prog <= 7) return 0;                              // pianos
    if (prog == 11) return 14;                            // vibraphone
    if (prog == 12 || prog == 13) return 13;              // marimba, xylophone
    if (prog <= 15) return 14;                            // chromatic percussion
    if (prog <= 20) return 1;                             // organs
    if (prog <= 23) return 3;                             // accordion, harmonica
    if (prog <= 25) return 8;                             // acoustic guitars
    if (prog <= 31) return 9;                             // electric guitars
    if (prog <= 37) return 11;                            // basses
    if (prog <= 39) return 43;                            // synth bass
    if (prog == 47) return 15;                            // timpani
    if (prog <= 51) return 12;                            // strings
    if (prog <= 54) return 34;                            // choir, voice
    if (prog <= 55) return 12;
    if (prog <= 63) return 5;                             // brass
    if (prog <= 71) return 6;                             // reeds
    if (prog == 75 || prog == 77 || prog == 79) return 7; // pan flute, shakuhachi, ocarina
    if (prog <= 79) return 4;                             // flutes
    if (prog <= 87) return 40;                            // synth leads
    if (prog <= 95) return 42;                            // pads
    if (prog <= 103) return 16;                           // synth effects
    if (prog == 105) return 10;                           // banjo
    if (prog <= 111) return 8;                            // ethnic plucked
    if (prog <= 119) return 13;                           // percussive
    return 16;
}

// General MIDI percussion key -> drum id (0 kick, 1 snare, 2 closed hat,
// 3 open hat; the rest are best guesses).
static int gm_to_drum(int key) {
    switch (key) {
    case 35: case 36: return 0;
    case 38: case 40: return 1;
    case 42: case 44: return 2;
    case 46: return 3;
    case 49: case 52: case 55: case 57: return 4;
    case 41: case 43: case 45: return 5;
    case 47: case 48: return 6;
    case 50: return 7;
    case 39: return 8;
    case 51: case 53: case 59: return 9;
    case 56: return 10;
    case 54: case 69: case 70: return 11;
    case 37: return 12;
    default: return key >= 60 ? 13 : 2;
    }
}

typedef struct { u32 tick; u8 key, chan, track, vel; } Note;

static Note *notes;
static int note_count;
static int program[16] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
static u32 tempo_us;
// "wwdiy inst <channel> <0-47>" / "wwdiy kit <0-7>" text events (written by
// scripts/diy_music.py) pick exact D.I.Y. instruments.
static int inst_override[16], kit_override;

static u32 varlen(const u8 *d, u32 n, u32 *p) {
    u32 v = 0;
    for (int i = 0; i < 4 && *p < n; ++i) {
        u8 b = d[(*p)++];
        v = v << 7 | (b & 0x7f);
        if (!(b & 0x80)) break;
    }
    return v;
}

static u32 be32(const u8 *p) { return (u32)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }

// Collects note-ons, the first program of each channel and the first tempo.
// Returns the division (ticks per quarter note), or 0.
static int parse_midi(const u8 *d, u32 n) {
    if (n < 14 || memcmp(d, "MThd", 4)) return 0;
    u32 hlen = be32(d + 4);
    int tracks = d[10] << 8 | d[11], division = d[12] << 8 | d[13];
    if (division & 0x8000) return 0;  // SMPTE timing isn't supported
    u32 p = 8 + hlen;
    for (int t = 0; t < tracks && p + 8 <= n; ++t) {
        if (memcmp(d + p, "MTrk", 4)) break;
        u32 len = be32(d + p + 4), q = p + 8, end = p + 8 + len;
        if (end > n) end = n;
        u32 tick = 0;
        u8 status = 0;
        while (q < end) {
            tick += varlen(d, end, &q);
            if (q >= end) break;
            u8 b = d[q];
            if (b & 0x80) { status = b; ++q; }
            if (status == 0xff) {
                if (q >= end) break;
                u8 type = d[q++];
                u32 l = varlen(d, end, &q);
                if (type == 0x51 && l == 3 && !tempo_us && q + 3 <= end) tempo_us = (u32)d[q] << 16 | d[q + 1] << 8 | d[q + 2];
                if (type == 0x01 && l < 64 && q + l <= end) {
                    char text[64];
                    memcpy(text, d + q, l);
                    text[l] = 0;
                    int c, v;
                    if (sscanf(text, "wwdiy inst %d %d", &c, &v) == 2 && c >= 0 && c < 16 && v >= 0 && v < 48) inst_override[c] = v + 1;
                    else if (sscanf(text, "wwdiy kit %d", &v) == 1 && v >= 0 && v < 8) kit_override = v + 1;
                }
                q += l;
                status = 0;
                continue;
            }
            if (status == 0xf0 || status == 0xf7) { q += varlen(d, end, &q); status = 0; continue; }
            int kind = status >> 4, chan = status & 15;
            int args = (kind == 0xc || kind == 0xd) ? 1 : 2;
            if (kind < 8 || q + args > end) break;
            u8 a = d[q], v = args > 1 ? d[q + 1] : 0;
            q += args;
            if (kind == 0x9 && v && note_count < MAX_NOTES)
                notes[note_count++] = (Note){tick, a, (u8)chan, (u8)t, v};
            else if (kind == 0xc && program[chan] < 0)
                program[chan] = a;
        }
        p = end;
    }
    return division;
}

typedef struct { int track, chan, count, poly; double mean; } Voice;

// Builds the record song (header + patterns) from the parsed notes.
// Returns the number of patterns.
static int build_song(u8 *song, int division, char *msg, size_t msgn) {
    double bpm = tempo_us ? 60000000.0 / tempo_us : 120.0;
    int sub = 4;  // grid steps per quarter note
    while (bpm < 60) { bpm *= 2; sub *= 2; }
    while (bpm > 240 && sub > 1) { bpm /= 2; sub /= 2; }
    int t = (int)((bpm - 60) / 10 + 0.5);
    if (t < 0) t = 0;
    if (t > 18) t = 18;

    // Step of every note on the 16th grid.
    u32 last = 0;
    int *step = (int *)malloc(sizeof(int) * (size_t)(note_count ? note_count : 1));
    for (int i = 0; i < note_count; ++i) {
        step[i] = (int)(((u64)notes[i].tick * (u32)sub + (u32)division / 2) / (u32)division);
        if ((u32)step[i] > last) last = (u32)step[i];
    }
    // Start at the first note, rounded down to a bar.
    int first = 1 << 30;
    for (int i = 0; i < note_count; ++i) if (step[i] < first) first = step[i];
    if (first == 1 << 30) first = 0;
    first -= first % 16;
    int length = (int)last - first + 1, patterns = (length + STEPS - 1) / STEPS;
    if (patterns > MAX_PATTERNS) patterns = MAX_PATTERNS;
    if (patterns < 1) patterns = 1;

    // Melodic voices: one per (track, channel), most notes first.
    Voice voices[64];
    int nv = 0;
    for (int i = 0; i < note_count; ++i) {
        if (notes[i].chan == 9) continue;
        int v = 0;
        while (v < nv && !(voices[v].track == notes[i].track && voices[v].chan == notes[i].chan)) ++v;
        if (v == nv) {
            if (nv == 64) continue;
            voices[nv++] = (Voice){notes[i].track, notes[i].chan, 0, 1, 0};
        }
        voices[v].count++;
        voices[v].mean += notes[i].key;
    }
    for (int v = 0; v < nv; ++v) voices[v].mean /= voices[v].count;
    for (int a = 0; a < nv; ++a)
        for (int b = a + 1; b < nv; ++b)
            if (voices[b].count > voices[a].count) { Voice x = voices[a]; voices[a] = voices[b]; voices[b] = x; }
    int used = nv < 4 ? nv : 4;
    for (int a = 0; a < used; ++a)  // the kept voices back in file order
        for (int b = a + 1; b < used; ++b)
            if (voices[b].track < voices[a].track || (voices[b].track == voices[a].track && voices[b].chan < voices[a].chan)) {
                Voice x = voices[a]; voices[a] = voices[b]; voices[b] = x;
            }
    // Spare tracks go to the voices that play chords.
    int share[4] = {1, 1, 1, 1};
    int total = patterns * STEPS;
    for (int v = 0; v < used; ++v) {
        int *per = (int *)calloc((size_t)total, sizeof(int));
        for (int i = 0; i < note_count; ++i) {
            if (notes[i].chan != voices[v].chan || notes[i].track != voices[v].track) continue;
            int s = step[i] - first;
            if (s >= 0 && s < total && ++per[s] > voices[v].poly) voices[v].poly = per[s];
        }
        free(per);
    }
    for (int spare = 4 - used; spare > 0 && used > 0; --spare) {
        int best = -1;
        for (int v = 0; v < used; ++v)
            if (voices[v].poly > share[v] && (best < 0 || voices[v].count > voices[best].count)) best = v;
        if (best < 0) break;
        share[best]++;
    }

    // Track -> (voice, rank within its chords, highest first).
    int track_voice[4] = {-1, -1, -1, -1}, track_rank[4] = {0};
    for (int v = 0, tr = 0; v < used; ++v)
        for (int k = 0; k < share[v] && tr < 4; ++k, ++tr) { track_voice[tr] = v; track_rank[tr] = k; }

    // Blank song: header, then every pattern blank (InitTrackEntries).
    memset(song, 0, 7 + MAX_PATTERNS * PATTERN);
    song[1] = (u8)t;
    song[2] = (u8)patterns;
    song[6] = 24;
    for (int p = 0; p < MAX_PATTERNS; ++p) {
        u8 *pat = song + 7 + p * PATTERN;
        memset(pat, 0xff, 0x100);
        for (int k = 0; k < 5; ++k) { pat[0x100 + k] = 3; pat[0x105 + k] = 2; pat[0x10a + k] = 0; }
        pat[0x110] = p < patterns ? 0 : 1;
        if (kit_override) pat[0x10e] = (u8)(kit_override - 1);
    }

    int dropped = 0, folded = 0;
    for (int tr = 0; tr < 4; ++tr) {
        int v = track_voice[tr];
        if (v < 0) continue;
        int inst = inst_override[voices[v].chan] ? inst_override[voices[v].chan] - 1 : gm_to_inst(program[voices[v].chan], voices[v].mean);
        int base = inst_base[inst];
        // Pick this track's notes: at each step, the rank-th highest note of the voice.
        static int pick[MAX_PATTERNS * STEPS];
        for (int s = 0; s < total; ++s) pick[s] = -1;
        for (int s = 0; s < total; ++s) {
            int keys[16], nk = 0;
            for (int i = 0; i < note_count && nk < 16; ++i)
                if (notes[i].chan == voices[v].chan && notes[i].track == voices[v].track && step[i] - first == s) {
                    int dup = 0;
                    for (int k = 0; k < nk; ++k) dup |= keys[k] == notes[i].key;
                    if (!dup) keys[nk++] = notes[i].key;
                }
            for (int a = 0; a < nk; ++a)
                for (int b = a + 1; b < nk; ++b)
                    if (keys[b] > keys[a]) { int x = keys[a]; keys[a] = keys[b]; keys[b] = x; }
            // The last track of a voice takes the lowest note when there are more notes than tracks.
            int r = track_rank[tr];
            if (r == share[v] - 1 && r > 0 && nk > share[v]) r = nk - 1;
            if (r < nk) pick[s] = keys[r];
            if (track_rank[tr] == share[v] - 1 && nk > share[v]) dropped += nk - share[v];
        }
        // Octave shift that fits the most notes into slots 0-24.
        int best = 0, best_fit = -1;
        for (int o = -48; o <= 48; o += 12) {
            int fit = 0;
            for (int s = 0; s < total; ++s) if (pick[s] >= 0 && pick[s] + o - base >= 0 && pick[s] + o - base <= 24) ++fit;
            if (fit > best_fit || (fit == best_fit && abs(o) < abs(best))) { best_fit = fit; best = o; }
        }
        for (int s = 0; s < total; ++s) {
            if (pick[s] < 0) continue;
            int slot = pick[s] + best - base;
            if (slot < 0 || slot > 24) ++folded;
            while (slot < 0) slot += 12;
            while (slot > 24) slot -= 12;
            song[7 + (s / STEPS) * PATTERN + tr * 32 + s % STEPS] = (u8)slot;
        }
        for (int p = 0; p < patterns; ++p) song[7 + p * PATTERN + 0x10a + tr] = (u8)inst;
    }

    // Drums: up to 4 different hits per step.
    int drum_hits = 0;
    for (int i = 0; i < note_count; ++i) {
        if (notes[i].chan != 9) continue;
        int s = step[i] - first;
        if (s < 0 || s >= total) continue;
        u8 *pat = song + 7 + (s / STEPS) * PATTERN, id = (u8)gm_to_drum(notes[i].key);
        for (int r = 0; r < 4; ++r) {
            u8 *cell = pat + 0x80 + r * 32 + s % STEPS;
            if (*cell == id) break;
            if (*cell == 0xff) { *cell = id; ++drum_hits; break; }
        }
    }
    free(step);
    int tracks = 0;
    for (int tr = 0; tr < 4; ++tr) tracks += track_voice[tr] >= 0;
    snprintf(msg, msgn, "%d BPM (tempo %d), %d pattern(s), %d melodic voice(s) on %d track(s), %d drum hits%s%s",
             60 + 10 * t, t, patterns, nv, tracks, drum_hits, dropped ? ", some chord notes dropped" : "", folded ? ", some notes moved by an octave" : "");
    return patterns;
}

static u32 find_scene(u32 vtable) {
    for (u32 a = 0x02200000; a < 0x023e0000; a += 4)
        if (DS32(a) == vtable) return a;
    return 0;
}

// Imports a MIDI file into the open music editor. Fills msg with the result.
int midi_import(const char *path, char *msg, size_t msgn) {
    FILE *f = fopen(path, "rb");
    if (!f) { snprintf(msg, msgn, "Cannot open %s", path); return 0; }
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (n <= 0 || n > 16 << 20) { fclose(f); snprintf(msg, msgn, "%s is not a MIDI file", path); return 0; }
    u8 *d = (u8 *)malloc((size_t)n);
    size_t got = fread(d, 1, (size_t)n, f);
    fclose(f);
    notes = (Note *)malloc(sizeof(Note) * MAX_NOTES);
    note_count = 0;
    tempo_us = 0;
    kit_override = 0;
    for (int i = 0; i < 16; ++i) program[i] = -1, inst_override[i] = 0;
    int division = parse_midi(d, (u32)got);
    free(d);
    if (!division || !note_count) {
        free(notes);
        snprintf(msg, msgn, "%s: no notes found (not a standard MIDI file?)", path);
        return 0;
    }
    static u8 song[7 + MAX_PATTERNS * PATTERN];
    char info[256];
    int patterns = build_song(song, division, info, sizeof info);
    free(notes);

    if (!port_overlay_active[18]) {
        snprintf(msg, msgn, "Open a song in the music editor first (Make on the record screen, or a microgame's Music), then drop the MIDI file again.");
        return 0;
    }
    // Only data is written here: calling the editor's own redraw functions
    // waits until the live scene object can be told apart from stale copies
    // in freed memory. The editor redraws on the next page scroll or track switch.
    u32 song_ptr = DS32(SONG_PTR), edit_ptr = DS32(EDIT_PTR), index = DS32(EDIT_INDEX);
    port_log("midi: song %08x edit %08x index %u", song_ptr, edit_ptr, index);
    if (song_ptr && edit_ptr == song_ptr) {
        DS8(song_ptr + 1) = song[1];
        DS8(song_ptr + 2) = song[2];
        memcpy(DSPTR(song_ptr + 7), song + 7, MAX_PATTERNS * PATTERN);
        snprintf(msg, msgn, "Imported the whole song (scroll or switch tracks to redraw): %s", info);
        return 1;
    }
    if (edit_ptr && index < MAX_PATTERNS) {
        u32 dst = edit_ptr + 7 + index * PATTERN;
        // One pattern: the first 8 beats, the imported instruments, its own volume and pan.
        memcpy(DSPTR(dst), song + 7, 0x100);
        memcpy(DSPTR(dst + 0x10a), song + 7 + 0x10a, 4);
        snprintf(msg, msgn, "Imported the first 8 beats into this pattern (scroll or switch tracks to redraw)%s: %s",
                 patterns > 1 ? ", the rest of the song didn't fit" : "", info);
        return 1;
    }
    snprintf(msg, msgn, "Couldn't find the song being edited. Open the note editor, then drop the file again.");
    return 0;
}

static void list_scenes(FILE *f, const char *what, u32 vtable) {
    fprintf(f, "%s scenes:", what);
    for (u32 a = 0x02200000; a < 0x023e0000; a += 4)
        if (DS32(a) == vtable) fprintf(f, " %08x", a);
    fprintf(f, "\n");
}

// F9: the DS main RAM and both screens, plus the editor pointers, for offline debugging.
void snapshot_write(const char *dir, const u32 *top, const u32 *bottom) {
    char path[600];
    snprintf(path, sizeof path, "%swwdiy-snapshot-%llu.bin", dir, (unsigned long long)frame_count);
    FILE *f = fopen(path, "wb");
    if (!f) return;
    fwrite(DSPTR(0x02000000), 1, 0x400000, f);
    fwrite(top, 4, 256 * 192, f);
    fwrite(bottom, 4, 256 * 192, f);
    fclose(f);
    snprintf(path, sizeof path, "%swwdiy-snapshot-%llu.txt", dir, (unsigned long long)frame_count);
    f = fopen(path, "w");
    if (!f) return;
    fprintf(f, "frame %llu\noverlays:", (unsigned long long)frame_count);
    for (int i = 0; i < 64; ++i) if (port_overlay_active[i]) fprintf(f, " %d", i);
    fprintf(f, "\nsong %08x edit %08x index %u\n", DS32(SONG_PTR), DS32(EDIT_PTR), DS32(EDIT_INDEX));
    list_scenes(f, "note editor", VT_NOTE_EDITOR);
    list_scenes(f, "arrangement", VT_ARRANGEMENT);
    fclose(f);
    port_log("snapshot written: %s", path);
}
