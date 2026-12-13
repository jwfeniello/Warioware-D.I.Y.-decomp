/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckTransferEntryAndOpenPrompt ov005_021f19d4_usa_CheckTransferEntryAndOpenPrompt
#define gNoCallback target_020bfc00
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define GetActiveTransferEntry target_021f0910
#define IsTransferWidgetInactive target_02202b90
#define TryOpenTransferPrompt target_022005a0
#define GetTransferTimeRemaining target_021efc98
#define DrawTransferTimeRemaining target_021f0680
#define SetTransferSlotEnabled target_0220185c
/* NAMES END */
typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gNoCallback, target_02205740;
int MarkTransferPromptRequestAndCheckIdle(u8 *), GetActiveTransferEntry(u8 *), IsTransferWidgetInactive(u8 *),
    TryOpenTransferPrompt(u8 *, Callback, Callback);
void GetTransferTimeRemaining(u8 *, int *, int *, int *, int),
    DrawTransferTimeRemaining(u8 *, int), SetTransferSlotEnabled(u8 *, int, int, int);
}

extern "C" void CheckTransferEntryAndOpenPrompt(u8 *s) {
  if (!MarkTransferPromptRequestAndCheckIdle(s))
    return;
  int entry = GetActiveTransferEntry(s);
  if (entry) {
    int a = 0, b = 0, c = 0;
    GetTransferTimeRemaining(s, &a, &b, &c, entry);
    DrawTransferTimeRemaining(s, entry);
    if (IsTransferWidgetInactive(s) && a <= 0 && b <= 0 && c <= 0)
      SetTransferSlotEnabled(s, 19, 0, 0);
  }
  TryOpenTransferPrompt(s, target_02205740, gNoCallback);
}
