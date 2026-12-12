/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AppendChannelEntry main_0201edc4_usa_AppendChannelEntry
#define RequestChannelState target_0201ef74
/* NAMES END */
typedef unsigned char u8;
extern "C" void RequestChannelState(u8 *, int);
struct State {
  char pad[0x2378];
  int current, entries[16];
};

extern "C" void AppendChannelEntry(u8 *s, int value) {
  State *state = (State *)s;
  for (int i = 0; i < 16; ++i) {
    if (state->entries[i] == 11) {
      state->entries[i] = value;
      if (i + 1 < 16)
        state->entries[i + 1] = 11;
      return;
    }
  }
  RequestChannelState(s, 1);
}
