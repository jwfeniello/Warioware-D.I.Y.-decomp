/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChooseGeneratorPhrase ov018_021fa498_usa_ChooseGeneratorPhrase
#define NextMicrogameRandomValue target_01ff8024
/* NAMES END */
typedef unsigned char u8;
struct Entry {
  u8 used, genre, flags, pattern;
};
extern "C" {
extern u8 target_01ffe200[];
unsigned NextMicrogameRandomValue(void *);
}

extern "C" int ChooseGeneratorPhrase(u8 *s, int kind,
                                                        u8 genre, u8 flags) {
  int options[64];
  unsigned i;
  i = flags == 4 ? 8 : 0;
  genre |= i;
  switch (s[0x350e]) {
  default:
  case 0:
  case 1:
    flags |= 8;
    break;
  case 2:
    flags |= 16;
    break;
  case 3:
    flags |= 32;
    break;
  case 4:
    flags |= 64;
    break;
  }
  Entry *p = 0;
  int count = 0;
  switch (kind) {
  case 2:
    p = *(Entry **)(s + 0x3568);
    break;
  case 0:
    p = *(Entry **)(s + 0x3564);
    break;
  case 1:
    p = *(Entry **)(s + 0x3568);
    break;
  }
  for (i = 0; p[i].used; ++i)
    if ((flags & p[i].flags) == flags && (genre & p[i].genre))
      options[count++] = i;
  return options[NextMicrogameRandomValue(target_01ffe200) % count];
}
