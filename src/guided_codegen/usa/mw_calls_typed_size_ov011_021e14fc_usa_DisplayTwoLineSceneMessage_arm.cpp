/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplayTwoLineSceneMessage ov011_021e14fc_usa_DisplayTwoLineSceneMessage
#define SetControlVisibility target_0200ea20
#define strcpy target_020ab428
#define GetUtf8SequenceLength target_020011ec
#define BuildTextGlyphs target_020123a0
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gMessageBank[];
char *GetMessageString(u8 *, int), *strcpy(char *, const char *);
int GetUtf8SequenceLength(const char *);
void SetControlVisibility(u8 *, int),
    BuildTextGlyphs(u8 *, int, int, int, int, int, int, int, int, char *, int,
                    u8 *, int, int, int);
}

extern "C" void DisplayTwoLineSceneMessage(u8 *s, int id) {
  char first[256], second[256];
  char *text = GetMessageString(gMessageBank, id);
  strcpy(first, text);
  second[0] = 0;
  int pos = 0;
  for (;;) {
    if (!*text)
      break;
    if (*text == 10) {
      first[pos] = 0;
      strcpy(second, text + 1);
    }
    pos += GetUtf8SequenceLength(text);
    text += GetUtf8SequenceLength(text);
  }
  BuildTextGlyphs(s + 0x14790, *(int *)(s + 0x24d0), 0, 50, 6, 0, 32, 16, 16,
                  first, 0, s + 0x24dc, 12, 2, 2);
  SetControlVisibility(s + 0x14790, 1);
  s[0x14949] = 1;
  if (!second[0]) {
    *(short *)(s + 0x147a4) = 128;
    *(short *)(s + 0x147a6) = 93;
    SetControlVisibility(s + 0x1486c, 0);
    s[0x1494a] = 0;
  } else {
    *(short *)(s + 0x147a4) = 128;
    *(short *)(s + 0x147a6) = 80;
    BuildTextGlyphs(s + 0x1486c, *(int *)(s + 0x24d0), 0, 70, 6, 0, 32, 16, 16,
                    second, 0, s + 0x24dc, 12, 2, 2);
    *(short *)(s + 0x14880) = 128;
    *(short *)(s + 0x14882) = 106;
    SetControlVisibility(s + 0x1486c, 1);
    s[0x1494a] = 1;
  }
}
