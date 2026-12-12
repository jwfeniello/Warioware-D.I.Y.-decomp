/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConvertMessageCharacter_0203cba8 main_0203cba8_usa_ConvertMessageCharacter
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gMessageBank[];
u8 *GetMessageString(u8 *, int);
}

extern "C" int ConvertMessageCharacter_0203cba8(u8 *, u8 *ch) {
  u8 *from = GetMessageString(gMessageBank, 35);
  u8 *to = GetMessageString(gMessageBank, 34);
  for (int i = 0; from[i]; i += 3) {
    u8 *entry = from + i;
    if (ch[0] == entry[0] && ch[1] == entry[1] && ch[2] == entry[2]) {
      ch[0] = to[i + 0];
      ch[1] = to[i + 1];
      ch[2] = to[i + 2];
      return 1;
    }
  }
  return 0;
}
