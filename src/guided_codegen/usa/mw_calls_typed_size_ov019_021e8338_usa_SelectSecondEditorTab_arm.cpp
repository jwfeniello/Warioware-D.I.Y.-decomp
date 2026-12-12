/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSecondEditorTab ov019_021e8338_usa_SelectSecondEditorTab
#define SetEntryAnimation target_02011960
#define SetAnimationTotalDuration target_0200ac00
#define AnimatePromptTextFromTable target_02037cf8
#define RefreshEditorObjectToolbar target_021fd5b0
#define PlaySoundEffect target_02005ba4
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
void AnimatePromptTextFromTable(u8 *, u8 *, int, int), SetEntryAnimation(u8 *, int, int),
    SetAnimationTotalDuration(u8 *), RefreshEditorObjectToolbar(u8 *, int, int, int),
    PlaySoundEffect(u8 *, int), ResetEditorIdleTimer(u8 *);
}

extern "C" void SelectSecondEditorTab(u8 *s, u8 *w) {
  if (*(int *)(s + 0x2b744) == 1)
    return;
  if (w)
    AnimatePromptTextFromTable(s, w, 0, 0);
  *(int *)(s + 0x2b744) = 1;
  SetEntryAnimation(s + 0x5028, 0, *(int *)(s + 0x2b744) == 0);
  SetEntryAnimation(s + 0x5198, 0, *(int *)(s + 0x2b744) == 1);
  if (!w) {
    SetAnimationTotalDuration(s + 0x50f0);
    SetAnimationTotalDuration(s + 0x5260);
  }
  RefreshEditorObjectToolbar(s, 0, 0, 0);
  if (w)
    PlaySoundEffect(s + 0x29d8, 13);
  ResetEditorIdleTimer(s);
}
