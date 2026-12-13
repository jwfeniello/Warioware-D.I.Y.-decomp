/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunLeftSpeakerCommand main_02045294_usa_animation_case
#define SetControlVisibility target_0200ea20
#define gBalloonCallbacks target_020c210c
#define StartWidgetMotionDefault target_0200d75c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define UploadSpriteFrame target_02045a08
#define UpdateAnimationTimer target_0200d814
#define PushWidgetKeyframes target_0200d91c
#define SetWidgetPosition target_0200e560
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned short ushort;
/* The balloon's callback table (data_020c210c): the speakers' ends of
 * movement ([0], [2] left; [3], [4] right). */
extern SceneCallback gBalloonCallbacks[];
extern void StartWidgetMotionDefault();
extern void UpdateAnimationTimer();
extern void PushWidgetKeyframes();
extern void SetWidgetPosition();
extern void SetControlVisibility();
extern void MoveWidgetToAbsolutePositionAlt();
extern void UploadSpriteFrame();

/* Runs a BalloonSpeakerCommand on the left speaker: hide or show it
 * (returns 1: done at once), slide it in from x 96 to
 * BALLOON_SPEAKER_X or back out in BALLOON_SPEAKER_MOVE_FRAMES frames
 * (`delay` covers the move), pick its frame pair, or start a hop or
 * keyframes on its motion. Returns 0 for the commands that take time.
 * The right speaker's version is AnimatePanelGuideSpriteRight. */
int RunLeftSpeakerCommand(TutorialBalloon *balloon, int command, int unused3, int unused4)

{
  uint frame;
  int done;

  done = 0;
  switch(command) {
  case BALLOON_SPEAKER_HIDE:
    SetControlVisibility(&balloon->leftSpeaker,0);
    done = 1;
    break;
  case BALLOON_SPEAKER_SHOW:
    SetControlVisibility(&balloon->leftSpeaker,1);
    done = 1;
    break;
  case BALLOON_SPEAKER_ENTER:
    balloon->delay = BALLOON_SPEAKER_MOVE_FRAMES;
    SetControlVisibility(&balloon->leftSpeaker,1);
    balloon->leftSpeaker.x = 0x60;
    balloon->leftSpeaker.y = BALLOON_SPEAKER_Y;
    SetWidgetPosition(&balloon->leftSpeaker,0,0);
    MoveWidgetToAbsolutePositionAlt(&balloon->leftSpeaker,BALLOON_SPEAKER_X,BALLOON_SPEAKER_Y,(ushort)balloon->delay,
                  '');
    balloon->leftSpeaker.motionFlags = balloon->leftSpeaker.motionFlags & ~0x2u;
    balloon->leftSpeaker.done = gBalloonCallbacks[0];
    break;
  case BALLOON_SPEAKER_LEAVE:
    balloon->delay = BALLOON_SPEAKER_MOVE_FRAMES;
    MoveWidgetToAbsolutePositionAlt(&balloon->leftSpeaker,0x60,BALLOON_SPEAKER_Y,(ushort)balloon->delay,
                  '');
    balloon->leftSpeaker.motionFlags = balloon->leftSpeaker.motionFlags & ~0x2u;
    balloon->leftSpeaker.done = gBalloonCallbacks[2];
    break;
  case BALLOON_SPEAKER_FACE_0:
    frame = balloon->speakerFrames[0] & 1;
    balloon->speakerFrames[0] = (char)frame;
    UploadSpriteFrame(balloon,0,frame);
    break;
  case BALLOON_SPEAKER_FACE_2:
{int value=(balloon->speakerFrames[0] & 1) + 2;balloon->speakerFrames[0]=value;
    UploadSpriteFrame(balloon,0,balloon->speakerFrames[0]);
}
    break;
  case BALLOON_SPEAKER_HOP:
    balloon->delay = BALLOON_SPEAKER_MOVE_FRAMES;
    UpdateAnimationTimer(balloon->leftSpeaker.motion);
    StartWidgetMotionDefault(balloon->leftSpeaker.motion,0,-1,0,balloon->leftSpeaker.motionY,'');
    StartWidgetMotionDefault(balloon->leftSpeaker.motion,(ushort)balloon->delay,-1,0,0,'')
    ;
    balloon->leftSpeaker.motionFlags = balloon->leftSpeaker.motionFlags & ~2u;
    break;
  case BALLOON_SPEAKER_KEYFRAMES:
    PushWidgetKeyframes(balloon->leftSpeaker.motion,2);
  }
  return done;
}
