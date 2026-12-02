typedef unsigned char u8;
struct Editor {
  u8 pad[0xb4d8];
  int length;
  int other;
  u8 text[36][3], backup[36][3], alternate[36][3];
  u8 gap[2], flag;
};
extern "C" {
int target_0203cd60(Editor *), target_0203ce5c(Editor *, u8 *),
    target_020011ec(u8 *);
}

extern "C" void main_0203b55c_usa_WriteEditedText(Editor *s, u8 *out,
                                                  int allowLong) {
  if (!s->flag && target_0203cd60(s)) {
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
    if (!target_0203ce5c(s, s->alternate[i]))
      break;
    for (int j = 0; j < 3; ++j)
      s->alternate[i][j] = 0;
  }
  for (int i = 0; i < s->length; ++i) {
    int count = target_020011ec(s->alternate[i]);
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
