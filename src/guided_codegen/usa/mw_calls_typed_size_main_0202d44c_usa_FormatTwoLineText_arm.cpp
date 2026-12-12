/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FormatTwoLineText main_0202d44c_usa_FormatTwoLineText
#define GetUtf8SequenceLength target_020011ec
#define strncpy target_020ab4f0
/* NAMES END */
extern "C" {
int GetUtf8SequenceLength(const unsigned char *);
void *strncpy(void *, const void *, unsigned);
}

extern "C" void FormatTwoLineText(const unsigned char *text,
                                                    char *out) {
  int leadA = 0;
  bool seenA = false;
  int leadB = 0;
  int trailA = 0;
  int trailB = 0;
  int lenA = 0;
  int lenB = 0;
  bool seenB = false;
  const unsigned char *p = text;
  for (int i = 0; i < 18; i++) {
    if (*p == ' ') {
      trailA++;
      if (!seenA)
        leadA++;
    } else if (!*p) {
      lenA += 18 - i;
      trailA += 18 - i;
      break;
    } else {
      seenA = 1;
      trailA = 0;
    }
    lenA += GetUtf8SequenceLength(p);
    p += GetUtf8SequenceLength(p);
  }
  for (int i = 0; i < 18; i++) {
    if (*p == ' ') {
      trailB++;
      if (!seenB)
        leadB++;
    } else if (!*p) {
      lenB += 18 - i;
      trailB += 18 - i;
      break;
    } else {
      seenB = 1;
      trailB = 0;
    }
    lenB += GetUtf8SequenceLength(p);
    p += GetUtf8SequenceLength(p);
  }
  if (leadA < leadB && seenA)
    leadB = leadA;
  else if (leadA > leadB && seenB)
    leadA = leadB;
  int a = lenA - leadA - trailA, b = lenB - leadB - trailB;
  if (a < 0)
    a = 0;
  if (b < 0)
    b = 0;
  strncpy(out, text + leadA, a);
  out[a] = 10;
  strncpy(out + a + 1, text + lenA + leadB, b);
  out[a + 1 + b] = 0;
}
