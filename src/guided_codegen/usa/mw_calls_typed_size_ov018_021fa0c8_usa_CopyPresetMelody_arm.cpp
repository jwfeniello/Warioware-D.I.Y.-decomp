/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyPresetMelody ov018_021fa0c8_usa_CopyPresetMelody
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
struct Preset {
  u8 inst, volume, flags, rhythm;
  s8 notes[32];
};
struct Bar {
  s8 notes[5][32];
  u8 pad[96], volume[5], pad2[5], inst[5], tail[5];
};
struct Scene {
  u8 pad[0x350e], scale, count, mode;
  s8 seq[8], bass, lo, hi;
  u8 gap[104];
  Preset *melodies, *basses;
};
inline s8 minNote(s8 a, s8 b) { return a < b ? a : b; }
inline s8 maxNote(s8 a, s8 b) { return a >= b ? a : b; }

extern "C" void CopyPresetMelody(Scene *s, Bar *out) {
  s->lo = 24;
  s->hi = 0;
  for (int bar = 0; bar < (int(unsigned(s->count) >> 2)); ++bar) {
    out[bar].volume[0] = s->melodies[s->seq[0]].volume;
    out[bar].inst[0] = s->melodies[s->seq[0]].inst;
    for (int i = 0; i < 32; ++i) {
      out[bar].notes[0][i] = s->melodies[s->seq[0]].notes[i];
      if (s->melodies[s->seq[0]].notes[i] != -1) {
        s8 left = s->lo;
        s8 n = s->melodies[s->seq[0]].notes[i];
        if (left > n)
          left = n;
        s->lo = left;
        s->hi = maxNote(s->hi, s->melodies[s->seq[0]].notes[i]);
      }
    }
  }
}
