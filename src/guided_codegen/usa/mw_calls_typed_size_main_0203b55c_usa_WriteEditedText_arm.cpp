/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteEditedText_0203b55c main_0203b55c_usa_WriteEditedText
#define ValidateTextEditorLines target_0203cd60
#define IsBlankChar target_0203ce5c
#define GetUtf8SequenceLength target_020011ec
/* NAMES END */
typedef unsigned char u8;
struct Editor {
  u8 pad[0xb4d8];
  int length;
  int other;
  u8 text[36][3], backup[36][3], alternate[36][3];
  u8 gap[2], flag;
};
extern "C" {
int ValidateTextEditorLines(Editor *), IsBlankChar(Editor *, u8 *),
    GetUtf8SequenceLength(u8 *);
}

extern "C" void WriteEditedText_0203b55c(Editor *s, u8 *out,
                                                  int allowLong) {
  if (!s->flag && ValidateTextEditorLines(s)) {
    for (int i = 0; i < 36; ++i)
      for (int j = 0; j < 3; ++j)
        s->alternate[i][j] = s->backup[i][j];
  }
  for (int i = 0; i < s->length; ++i) {
    if (!s->alternate[i][0]) {
      s->alternate[i][0] = 32;
      s->alternate[i][1] = 0;
      s->alternate[i][2] = 0;
    }
  }
  for (int i = s->length - 1; i >= 0; --i) {
    if (!IsBlankChar(s, s->alternate[i]))
      break;
    for (int j = 0; j < 3; ++j)
      s->alternate[i][j] = 0;
  }
  for (int i = 0; i < s->length; ++i) {
    int count = GetUtf8SequenceLength(s->alternate[i]);
    if (!allowLong && count >= 3)
      continue;
    if (count == 0) {
      *out = 0;
      break;
    }
    for (int j = 0; j < count; ++j)
      *out++ = s->alternate[i][j];
  }
  *out = 0;
}
