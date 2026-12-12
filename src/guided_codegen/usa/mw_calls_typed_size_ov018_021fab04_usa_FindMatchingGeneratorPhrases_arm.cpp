/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindMatchingGeneratorPhrases ov018_021fab04_usa_FindMatchingGeneratorPhrases
#define NextMicrogameRandomValue target_01ff8024
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
struct Chord {
  u8 flag, mode;
  s8 notes[5];
};
extern "C" {
extern u8 target_01ffe200[];
unsigned NextMicrogameRandomValue(void *);
}

struct Phrase {
  u8 count, kind, flags;
  s8 degree[4];
};
struct Player {
  u8 pad[0x3580];
  Phrase *phrases;
};

extern "C" int FindMatchingGeneratorPhrases(
    Player *s, int *out, int capacity, int chord, unsigned limit, s8 note,
    u8 flag) {
  u8 flags = flag;
  switch (chord) {
  case 32:
    flags |= 32;
    break;
  case 64:
    flags |= 128;
    break;
  case 1:
    flags |= 8;
    break;
  case 2:
    flags |= 16;
    break;
  case 4:
    flags |= 32;
    break;
  case 8:
    flags |= 64;
    break;
  case 16:
    flags |= 128;
    break;
  }
  int count = 0, i = 0;
  int degree = note % 7;
  Phrase *p;
  u8 len;
  for (; s->phrases[i].count && count < capacity; ++i) {
    p = &s->phrases[i];
    if (p->degree[0] % 7 == degree && s->phrases[i].count <= limit &&
        flags == (flags & p->flags))
      out[count++] = i;
  }
  return count;
}
