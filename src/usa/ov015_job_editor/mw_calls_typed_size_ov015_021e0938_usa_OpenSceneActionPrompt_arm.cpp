/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SaveJobAndLeave ov015_021e0938_usa_OpenSceneActionPrompt
#define gSaveManagerHigh target_021cad24
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define gSaveRecord2000 target_021a4d24
#define ShowPromptPlain target_020386ec
#define SetSpriteAnimationIndex target_0200aa2c
#define StartSaveJob target_0203a2dc
#define PlaySoundEffect target_02005ba4
#define gSaveManager target_021a2d24
/* NAMES END */
#include "generated/member_callback.h"
#include "wwdiy/job_editor.h"
#include "wwdiy/save.h"
extern "C" {
extern MemberCallbackRecord gNoCallback;
extern MemberCallbackRecord gJobEditorCallbacks[];
extern u8 gMessageBank[];
int GetMessageString(u8 *bank, int message);
void SizePromptToText(JobEditor *, u8 *frame, int message, int, int, int, int, int);
/* Byte 0xD3 is set while the job is being saved; meaning unknown. */
extern u8 target_0219f010[];
/* gSaveManager + 0x2000: byte 0xD72 is SaveRecord byte 0x2D72, which gets
 * the job's index (probably the last job saved). */
extern u8 gSaveRecord2000[];
extern SaveManagerHigh gSaveManagerHigh;
int target_021e13b8(JobEditor *);
void ShowPromptPlain(JobEditor *, MenuPromptSprite *, MemberCallbackRecord),
    SetSpriteAnimationIndex(u8 *, int), StartSaveJob(MenuPromptSprite *, int),
    PlaySoundEffect(u8 *, int);
}

/* The saving animation of the saving sprite. */
#define SAVING_ANIMATION 34

/* JOB_CB_SAVE_AND_LEAVE, the yes of "Save?" on the way out: shows the
 * saving message (PickJobSavingMessage) with the saving sprite,
 * records the job in the save record and marks the save as running; when
 * the animation ends JOB_CB_SAVE_DONE_LEAVE finishes and leaves. */
extern "C" void SaveJobAndLeave(JobEditor *editor) {
  int message = GetMessageString(gMessageBank, target_021e13b8(editor));
  SizePromptToText(editor, editor->promptFrame, message, JOB_PROMPT_ARGS);
  ShowPromptPlain(editor, &editor->savingSprite, gNoCallback);
  /* gSaveManagerHigh + 0xb48: SaveManager.selection[0], the job. */
  gSaveRecord2000[0xd72] = *(int *)((u8 *)&gSaveManagerHigh + 0xb48);
  SetSpriteAnimationIndex(editor->savingSprite.sprite.image, SAVING_ANIMATION);
  MemberCallbackRecord done = gJobEditorCallbacks[JOB_CB_SAVE_DONE_LEAVE];
  done.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&editor->savingSprite.sprite.done = done;
  StartSaveJob(&editor->savingSprite, 4);
  PlaySoundEffect(editor->sound, JOB_SOUND_SAVING);
  target_0219f010[0xd3] = 1;
}
