/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimatePatternPlaybackButton ov018_021f1934_usa_AnimatePatternPlaybackButton
#define StartWidgetMotion target_0200d78c
#define GetArrayElement16 target_02088374
#define SumAnimFrameDurations target_0204f2b4
#define UpdateAnimationTimer target_0200d814
#define AnimatePromptTextFromTable target_02037cf8
#define PlaySoundEffect target_02005ba4
#define DynamicCast target_020b6384
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern u8 target_020c0544[], target_020c0588[];
extern MemberCallbackRecord target_0220a244[];
u8 *DynamicCast(u8 *, u8 *, u8 *, int), *GetArrayElement16(u8 *, int);
int SumAnimFrameDurations(u8 *);
void UpdateAnimationTimer(u8 *),
    StartWidgetMotion(u8 *, unsigned short, short, short, short, int, int),
    AnimatePromptTextFromTable(u8 *, u8 *, int, int), PlaySoundEffect(u8 *, int);
}
/* Editor fields by offset. */
#define ANIMATIONS (*(u8 **)(editor + 0x24d4)) /* animation set indexed by id */

/* Plays the press animation of the pattern playback button `widget`. Which
 * sequence runs depends on the flags at editor 0x209e8 / 0x209e9: animations
 * 405 then 404, 406 then 403, or 407 then 401. Each case also installs a
 * different callback for when the motion ends, animates the prompt text and
 * plays a sound effect. */
extern "C" void AnimatePatternPlaybackButton(u8 *editor, u8 *widget) {
  int end;
  u8 *button = widget;
  if (widget)
    button = DynamicCast(widget, target_020c0544, target_020c0588, -1);
  if (editor[0x209e8]) {
    int t = SumAnimFrameDurations(GetArrayElement16(ANIMATIONS, 405));
    end = t + SumAnimFrameDurations(GetArrayElement16(ANIMATIONS, 404));
    button[44] &= ~1;
    UpdateAnimationTimer(button + 36);
    StartWidgetMotion(button + 36, 0, 405, 0, 0, 0, 1);
    StartWidgetMotion(button + 36, t, 404, 0, 0, 0, 9);
    StartWidgetMotion(button + 36, end, -1, 0, 0, 0, 9);
    MemberCallbackRecord cb = target_0220a244[49];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(button + 164) = cb;
    AnimatePromptTextFromTable(editor, widget, 1, 0);
    PlaySoundEffect(editor + 0x25a0, 17);
  } else if (editor[0x209e9]) {
    int t = SumAnimFrameDurations(GetArrayElement16(ANIMATIONS, 406));
    end = t + SumAnimFrameDurations(GetArrayElement16(ANIMATIONS, 403));
    button[44] &= ~1;
    UpdateAnimationTimer(button + 36);
    StartWidgetMotion(button + 36, 0, 406, 0, 0, 0, 1);
    StartWidgetMotion(button + 36, t, 403, 0, 0, 0, 9);
    StartWidgetMotion(button + 36, end, -1, 0, 0, 0, 9);
    MemberCallbackRecord cb = target_0220a244[48];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(button + 164) = cb;
    AnimatePromptTextFromTable(editor, widget, 2, 0);
    PlaySoundEffect(editor + 0x25a0, 18);
  } else {
    unsigned short t =
        SumAnimFrameDurations(GetArrayElement16(ANIMATIONS, 407));
    button[44] &= ~1;
    UpdateAnimationTimer(button + 36);
    StartWidgetMotion(button + 36, 0, 407, 0, 0, 0, 1);
    StartWidgetMotion(button + 36, t, 401, 0, 0, 0, 9);
    MemberCallbackRecord cb = target_0220a244[47];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(button + 164) = cb;
    AnimatePromptTextFromTable(editor, widget, 0, 0);
    PlaySoundEffect(editor + 0x25a0, 3);
  }
  editor[88] |= 128;
}
