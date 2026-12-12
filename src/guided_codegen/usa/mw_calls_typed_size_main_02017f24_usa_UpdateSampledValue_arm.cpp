/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSampledValue main_02017f24_usa_UpdateSampledValue
#define GetRingBufferEntry target_02018080
/* NAMES END */
typedef unsigned char u8;
struct State {
  u8 value, pad[3];
  unsigned count;
  unsigned char empty : 1, reuse : 1, changed : 1;
  char pad2[43], entries[32];
  unsigned capacity;
};
extern "C" u8 *GetRingBufferEntry(void *, unsigned);

extern "C" void UpdateSampledValue(State *s, unsigned count) {
  unsigned values[32];
  unsigned old = s->count;
  unsigned empty = s->empty, reuse = s->reuse;
  s->count = 0;
  s->empty = 0;
  s->reuse = 0;
  s->changed = 0;
  if (s->capacity < count) {
    s->value = 0;
    s->empty = 1;
    return;
  }
  int present = 0;
  for (unsigned i = 0; i < count; ++i) {
    values[i] = *GetRingBufferEntry(s->entries, i);
    if (values[i])
      ++present;
  }
  if (!present) {
    s->value = 0;
    s->empty = 1;
    return;
  }
  if (values[0]) {
    s->value = values[0];
    s->empty = 0;
  } else {
    s->empty = 1;
    s->value = 0;
    if (reuse)
      for (unsigned i = 1; i < (old <= count ? old : count); ++i) {
        if (values[i]) {
          s->value = values[i];
          break;
        }
      }
  }
  if (s->value && empty)
    s->changed = 1;
}
