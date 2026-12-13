/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunRightSpeakerCommand main_020454a4_usa_animation_coordinates
#define SetControlVisibility target_0200ea20
#define gBalloonCallbacks target_020c210c
#define PushShownMotionKeyframe target_0200d75c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define UploadSpriteFrame target_02045a08
#define ClearMotion target_0200d814
#define SetMotionBob target_0200d91c
#define SetMotionOffset target_0200e560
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
extern void PushShownMotionKeyframe();
extern void ClearMotion();
extern void SetMotionBob();
extern void SetMotionOffset();
extern void SetControlVisibility();
extern void MoveWidgetToAbsolutePositionAlt();
extern void UploadSpriteFrame();

/* Runs a BalloonSpeakerCommand on the right speaker: hide or show it
 * (returns 1: done at once), slide it in from x 160 to
 * BALLOON_SPEAKER_X or back out in BALLOON_SPEAKER_MOVE_FRAMES frames
 * (`delay` covers the move), pick its frame pair, or start a hop or
 * keyframes on its motion. Returns 0 for the commands that take time.
 * The left speaker's version is AnimatePanelGuideSpriteLeft. */
int RunRightSpeakerCommand(TutorialBalloon *balloon, int command)

{
  uint frame;
  int done;

  done = 0;
  switch(command) {
  case BALLOON_SPEAKER_HIDE:
    SetControlVisibility(&balloon->rightSpeaker,0);
    done = 1;
    break;
  case BALLOON_SPEAKER_SHOW:
    SetControlVisibility(&balloon->rightSpeaker,1);
    done = 1;
    break;
  case BALLOON_SPEAKER_ENTER:
    balloon->delay = BALLOON_SPEAKER_MOVE_FRAMES;
    SetControlVisibility(&balloon->rightSpeaker,1);
    balloon->rightSpeaker.x = 0xa0;
    balloon->rightSpeaker.y = BALLOON_SPEAKER_Y;
    SetMotionOffset(&balloon->rightSpeaker,0,0);
    MoveWidgetToAbsolutePositionAlt(&balloon->rightSpeaker,BALLOON_SPEAKER_X,BALLOON_SPEAKER_Y,(ushort)balloon->delay,
                  '');
    balloon->rightSpeaker.motionFlags = balloon->rightSpeaker.motionFlags & ~0x2u;
    balloon->rightSpeaker.done = gBalloonCallbacks[3];
    break;
  case BALLOON_SPEAKER_LEAVE:
    balloon->delay = BALLOON_SPEAKER_MOVE_FRAMES;
    MoveWidgetToAbsolutePositionAlt(&balloon->rightSpeaker,0xa0,BALLOON_SPEAKER_Y,(ushort)balloon->delay,
                  '');
    balloon->rightSpeaker.motionFlags = balloon->rightSpeaker.motionFlags & ~0x2u;
    balloon->rightSpeaker.done = gBalloonCallbacks[4];
    break;
  case BALLOON_SPEAKER_FACE_0:
    frame = balloon->speakerFrames[1] & 1;
    balloon->speakerFrames[1] = (char)frame;
    UploadSpriteFrame(balloon,1,frame);
    break;
  case BALLOON_SPEAKER_FACE_2:
{int value=(balloon->speakerFrames[1] & 1) + 2;balloon->speakerFrames[1]=value;
    UploadSpriteFrame(balloon,1,balloon->speakerFrames[1]);
}
    break;
  case BALLOON_SPEAKER_HOP:
    balloon->delay = BALLOON_SPEAKER_MOVE_FRAMES;
    ClearMotion(balloon->rightSpeaker.motion);
    PushShownMotionKeyframe(balloon->rightSpeaker.motion,0,-1,0,balloon->rightSpeaker.motionY,'');
    PushShownMotionKeyframe(balloon->rightSpeaker.motion,(ushort)balloon->delay,-1,0,0,'')
    ;
    balloon->rightSpeaker.motionFlags = balloon->rightSpeaker.motionFlags & ~2u;
    break;
  case BALLOON_SPEAKER_KEYFRAMES:
    SetMotionBob(balloon->rightSpeaker.motion,2);
  }
  return done;
}
