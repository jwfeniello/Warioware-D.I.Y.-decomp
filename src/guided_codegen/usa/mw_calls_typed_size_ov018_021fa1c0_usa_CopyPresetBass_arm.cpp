/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyPresetBass ov018_021fa1c0_usa_CopyPresetBass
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

extern "C" void CopyPresetBass(Scene *s, Bar *out) {
  for (int bar = 0; bar < (int(unsigned(s->count) >> 2)); ++bar) {
    out[bar].volume[1] = s->basses[s->bass].volume;
    out[bar].inst[1] = s->basses[s->bass].inst;
    for (int i = 0; i < 32; ++i) {
      out[bar].notes[1][i] = s->basses[s->bass].notes[i];
      if (s->basses[s->bass].notes[i] != -1) {
        s8 left = s->lo;
        s8 n = s->basses[s->bass].notes[i];
        if (left > n)
          left = n;
        s->lo = left;
        s->hi = maxNote(s->hi, s->basses[s->bass].notes[i]);
      }
    }
  }
}
