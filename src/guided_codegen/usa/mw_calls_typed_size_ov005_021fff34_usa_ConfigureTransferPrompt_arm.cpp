/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureTransferPrompt ov005_021fff34_usa_ConfigureTransferPrompt
#define ResetTransferPromptFields target_021fff00
/* NAMES END */
typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
void ResetTransferPromptFields(u8 *);
}

extern "C" void ConfigureTransferPrompt(u8 *s, int active,
                                                           int input,
                                                           Callback cb) {
  ResetTransferPromptFields(s);
  s[0x28e81] = active;
  s[0x28e82] = active && input;
  *(Callback *)(s + 0x28e84) = cb;
}
