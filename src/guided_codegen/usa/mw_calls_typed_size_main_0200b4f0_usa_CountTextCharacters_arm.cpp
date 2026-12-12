/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountTextCharacters main_0200b4f0_usa_CountTextCharacters
#define GetUtf8SequenceLength target_020011ec
#define SkipTextControlCode_0200b544 target_0200b544
#define strncpy target_020ab4f0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
int GetUtf8SequenceLength(const u8 *);
void SkipTextControlCode_0200b544(const u8 **);
void *strncpy(void *, const void *, unsigned);
}

extern "C" int CountTextCharacters(const u8 *text) {
  int count = 0;
  while (*(const signed char *)text) {
    SkipTextControlCode_0200b544(&text);
    text += GetUtf8SequenceLength(text);
    count++;
  }
  return count;
}
