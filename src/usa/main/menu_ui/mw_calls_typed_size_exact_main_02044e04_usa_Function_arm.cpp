/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunBalloonTag main_02044e04_usa_Function
#define SetControlVisibility target_0200ea20
#define RunLeftSpeakerCommand target_02045294
#define RunRightSpeakerCommand target_020454a4
#define RunBalloonMoveTag target_0204585c
#define RunBalloonCommand target_020456c8
#define str_Teacher_NCLR target_020c2218
#define ResetBalloonPen target_02045c58
#define UploadSpriteFrame target_02045a08
#define LoadPaletteFileToBuffer target_02007a6c
#define str_Menu_Misc_020c21b0 target_020c21b0
#define RunBalloonTag_data_020b8104 target_020b8104
#define SetRomDirectory target_0200136c
#define StartBalloonTextScroll target_02044db0
#define CenterSingleBalloonLine target_02045c94
#define MeasureMessageWidth target_02042fa0
#define GetDisplayObjectY target_0200eeec
#define LinearInterpolate target_0200c4b8
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

/* list.receiver and list.callbackA4 as C++ types, for the call. */
struct Listener {
  virtual void Notify(void *);
};
typedef void (Listener::*Callback)(void *);
struct Owner {
  u8 pad0[0x58];
  Listener *self; /* 0x58 list.receiver */
  u8 pad1[0xa4 - 0x5c];
  Callback cb; /* 0xa4 list.callbackA4 */
};

extern "C" {
extern u8 str_Menu_Misc_020c21b0[];
/* The speakers' palettes (16 colours each from colour 0x10). */
extern u8 str_Teacher_NCLR[];
extern s16 RunBalloonTag_data_020b8104[];
extern u8 target_0219f010[];
void SetRomDirectory(void *);
void StartBalloonTextScroll(TutorialBalloon *);
void CenterSingleBalloonLine(TutorialBalloon *);
void SetControlVisibility(void *, int);
u32 MeasureMessageWidth(const char *, int);
void ResetBalloonPen(TutorialBalloon *);
int RunLeftSpeakerCommand(TutorialBalloon *, int);
int RunRightSpeakerCommand(TutorialBalloon *, int);
int RunBalloonCommand(TutorialBalloon *, int);
void RunBalloonMoveTag(TutorialBalloon *, void *, MenuMessageCommand *, int, int);
void UploadSpriteFrame(TutorialBalloon *, int, int);
void LoadPaletteFileToBuffer(void *, void *, int, int, int);
int GetDisplayObjectY(void *);
int LinearInterpolate(int, int, int, int, int);
void PlaySoundEffect(void *, int);

/* Runs one message tag in the tutorial balloon (enum BalloonTag). The
 * speaker commands that finish at once set command->more so that reading
 * goes on in the same frame. */
void RunBalloonTag(TutorialBalloon *balloon, MenuMessageCommand *command) {
  SetRomDirectory(str_Menu_Misc_020c21b0);
  switch (command->kind) {
  case BALLOON_TAG_CLEAR:
    StartBalloonTextScroll(balloon);
    CenterSingleBalloonLine(balloon);
    break;
  case BALLOON_TAG_WAIT_PRESS:
    balloon->flags |= 0x10; /* BalloonBits.paused */
    SetControlVisibility(&balloon->nextIcon, 1);
    break;
  case BALLOON_TAG_DELAY:
    balloon->delay = command->value & 0xff;
    break;
  case BALLOON_TAG_SPEED:
    balloon->speed = command->value;
    break;
  case BALLOON_TAG_CENTER: {
    /* Centre the text up to the next tag that takes time. */
    u32 width = MeasureMessageWidth(balloon->text.text + balloon->position, 1);
    ResetBalloonPen(balloon);
    balloon->penStartX -= 2;
    u32 space = balloon->fullWidth * 8 - 0x10;
    if (width < space)
      balloon->penStartX = balloon->penStartX + (s16)((space - width) / 2);
    balloon->penX = balloon->penStartX;
    break;
  }
  case BALLOON_TAG_SHOW_PANEL: {
    SetControlVisibility(&balloon->panel, command->value != 0);
    if (MENU_CONTROL_BITS(&balloon->panel)->visible) {
      RunLeftSpeakerCommand(balloon, BALLOON_SPEAKER_SHOW);
      RunRightSpeakerCommand(balloon, BALLOON_SPEAKER_SHOW);
      RunBalloonCommand(balloon, BALLOON_SHOW);
    } else {
      RunLeftSpeakerCommand(balloon, BALLOON_SPEAKER_HIDE);
      RunRightSpeakerCommand(balloon, BALLOON_SPEAKER_HIDE);
      RunBalloonCommand(balloon, BALLOON_HIDE);
    }
    break;
  }
  case BALLOON_TAG_MOVE_PANEL:
    RunBalloonMoveTag(balloon, &balloon->panel, command, 0, 0);
    break;
  case BALLOON_TAG_SPEAKER: {
    /* The old speaker's mouth closes; the new one's frame is shown and its
     * palette loaded on both screens. */
    balloon->speakerFrames[balloon->speaker] &= ~1;
    UploadSpriteFrame(balloon, balloon->speaker, balloon->speakerFrames[balloon->speaker]);
    {
      s32 speaker = command->value;
      balloon->speaker = speaker;
      UploadSpriteFrame(balloon, speaker & 0xff, balloon->speakerFrames[speaker & 0xff]);
    }
    ResetBalloonPen(balloon);
    LoadPaletteFileToBuffer(&gSubObjPalette, str_Teacher_NCLR, 0x190, (balloon->speaker << 5) + 0x10, 0xe);
    LoadPaletteFileToBuffer(&gMainObjPalette, str_Teacher_NCLR, 0x190, (balloon->speaker << 5) + 0x10, 0xe);
    break;
  }
  case BALLOON_TAG_BOTH_SPEAKERS:
    if (RunLeftSpeakerCommand(balloon, command->value & 0xff))
      command->more = 1;
    if (RunRightSpeakerCommand(balloon, command->value & 0xff))
      command->more = 1;
    break;
  case BALLOON_TAG_LEFT_SPEAKER:
    if (RunLeftSpeakerCommand(balloon, command->value & 0xff))
      command->more = 1;
    break;
  case BALLOON_TAG_MOVE_LEFT:
    RunBalloonMoveTag(balloon, &balloon->leftSpeaker, command, BALLOON_SPEAKER_X, BALLOON_SPEAKER_Y);
    break;
  case BALLOON_TAG_RIGHT_SPEAKER:
    if (RunRightSpeakerCommand(balloon, command->value & 0xff))
      command->more = 1;
    break;
  case BALLOON_TAG_MOVE_RIGHT:
    RunBalloonMoveTag(balloon, &balloon->rightSpeaker, command, BALLOON_SPEAKER_X, BALLOON_SPEAKER_Y);
    break;
  case BALLOON_TAG_BALLOON:
    if (RunBalloonCommand(balloon, command->value & 0xff))
      command->more = 1;
    break;
  case BALLOON_TAG_MOVE_BALLOON: {
    int y = LinearInterpolate(GetDisplayObjectY(&balloon->panel), BALLOON_PANEL_Y_MIN, BALLOON_PANEL_Y_MAX,
                              BALLOON_Y_MIN, BALLOON_Y_MAX);
    RunBalloonMoveTag(balloon, &balloon->balloon, command, 0, (s16)y);
    break;
  }
  case BALLOON_TAG_POINTER: {
    int on = command->value != 0;
    SetControlVisibility(&balloon->sprite918, on);
    SetControlVisibility(&balloon->pointer, on);
    break;
  }
  case BALLOON_TAG_NEXT_ENTRY:
    if (balloon->entry >= 0)
      balloon->nextEntry = balloon->entry + 1;
    break;
  case BALLOON_TAG_CALLBACK:
  case BALLOON_TAG_CALLBACK_2:
  case BALLOON_TAG_CALLBACK_3: {
    Owner *w = (Owner *)balloon;
    if (w->self == 0 || w->cb == 0)
      break;
    (w->self->*w->cb)(balloon);
    break;
  }
  case BALLOON_TAG_SOUND:
    if ((u32)command->value < BALLOON_SOUNDS)
      PlaySoundEffect(balloon->list.sound, RunBalloonTag_data_020b8104[command->value]);
    break;
  case BALLOON_TAG_FLAG:
    target_0219f010[0xd3] = command->value != 0;
    break;
  }
}
}
