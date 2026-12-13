/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FormatTwoLineText main_0202d44c_usa_FormatTwoLineText
#define GetUtf8SequenceLength target_020011ec
#define strncpy target_020ab4f0
/* NAMES END */
extern "C" {
int GetUtf8SequenceLength(const unsigned char *);
void *strncpy(void *, const void *, unsigned);
}

#define LINE_CHARS 18  // characters per line of `text`

// Turns a two-line text field (two lines of 18 UTF-8 characters, padded with
// spaces; a NUL ends the text early) into "first\nsecond": trailing spaces
// are dropped and both lines lose the same leading indentation, the smaller
// of the two (a line without text does not count).
extern "C" void FormatTwoLineText(const unsigned char *text, char *out) {
  int indentA = 0;
  bool hasTextA = false;
  int indentB = 0;
  int trailingA = 0;
  int trailingB = 0;
  int lenA = 0;
  int lenB = 0;
  bool hasTextB = false;
  const unsigned char *p = text;
  // Measure each line in bytes; past a NUL the missing characters count as
  // trailing spaces of one byte.
  for (int i = 0; i < LINE_CHARS; i++) {
    if (*p == ' ') {
      trailingA++;
      if (!hasTextA)
        indentA++;
    } else if (!*p) {
      lenA += LINE_CHARS - i;
      trailingA += LINE_CHARS - i;
      break;
    } else {
      hasTextA = 1;
      trailingA = 0;
    }
    lenA += GetUtf8SequenceLength(p);
    p += GetUtf8SequenceLength(p);
  }
  for (int i = 0; i < LINE_CHARS; i++) {
    if (*p == ' ') {
      trailingB++;
      if (!hasTextB)
        indentB++;
    } else if (!*p) {
      lenB += LINE_CHARS - i;
      trailingB += LINE_CHARS - i;
      break;
    } else {
      hasTextB = 1;
      trailingB = 0;
    }
    lenB += GetUtf8SequenceLength(p);
    p += GetUtf8SequenceLength(p);
  }
  if (indentA < indentB && hasTextA)
    indentB = indentA;
  else if (indentA > indentB && hasTextB)
    indentA = indentB;
  int sizeA = lenA - indentA - trailingA, sizeB = lenB - indentB - trailingB;
  if (sizeA < 0)
    sizeA = 0;
  if (sizeB < 0)
    sizeB = 0;
  strncpy(out, text + indentA, sizeA);
  out[sizeA] = '\n';
  strncpy(out + sizeA + 1, text + lenA + indentB, sizeB);
  out[sizeA + 1 + sizeB] = 0;
}
