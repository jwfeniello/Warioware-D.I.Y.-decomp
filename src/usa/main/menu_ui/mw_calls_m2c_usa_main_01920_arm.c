/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowBalloonMessage main_02044bc4_usa_m2c
#define SlideBalloonSpeakers main_02044d28_usa_m2c
#define LoadMessageWindowThunk main_02043688_usa_m2c
#define IsBalloonMoving main_02044aac_usa_m2c
#define StartBalloonTextScroll main_02044db0_usa_m2c
#define RunLeftSpeakerCommand target_02045294
#define RunRightSpeakerCommand target_020454a4
#define LoadMessageWindow target_02043694
#define SetBalloonText target_02044b0c
#define ResetBalloonPen target_02045c58
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "wwdiy/menu_ui.h"

void LoadMessageWindow();
void SetBalloonText();
void RunLeftSpeakerCommand();
void RunRightSpeakerCommand();
void ResetBalloonPen();
extern int gMessageBank;
int GetMessageString();

/* Makes the tutorial balloon say message `entry`. */
void ShowBalloonMessage(TutorialBalloon *balloon, int entry) {
    balloon->entry = entry;
    balloon->nextEntry = BALLOON_NO_ENTRY;
    SetBalloonText(balloon, GetMessageString(&gMessageBank, balloon->entry));
}

/* Slides the left and / or the right speaker in (`enter`) or out. */
void SlideBalloonSpeakers(TutorialBalloon *balloon, int enter, int left, int right) {
    if (enter != 0) {
        if (left != 0) {
            RunLeftSpeakerCommand(balloon, BALLOON_SPEAKER_ENTER);
        }
        if (right == 0) {
            return;
        }
        RunRightSpeakerCommand(balloon, BALLOON_SPEAKER_ENTER);
        return;
    }
    if (left != 0) {
        RunLeftSpeakerCommand(balloon, BALLOON_SPEAKER_LEAVE);
    }
    if (right == 0) {
        return;
    }
    RunRightSpeakerCommand(balloon, BALLOON_SPEAKER_LEAVE);
}

/* Loads the message window (called by InitSceneMessageWindow). */
void LoadMessageWindowThunk(void) {
    LoadMessageWindow();
}

/* Whether the balloon is still opening or closing; the typing waits then. */
int IsBalloonMoving(TutorialBalloon *balloon) {
    int moving;
    int opening;
    unsigned int open;

    moving = 1;
    opening = 0;
    open = BALLOON_BITS(balloon)->open;
    if ((open != 0) && (balloon->width < (int)balloon->fullWidth)) {
        opening = 1;
    }
    if ((opening == 0) && ((open != 0) || (balloon->width <= 0))) {
        moving = 0;
    }
    return moving;
}

/* A new text while one is shown: if the pen has left the start of the
 * first line, scrolls the old text away first (BalloonBits.scrolling). */
void StartBalloonTextScroll(TutorialBalloon *balloon) {
    if ((balloon->penX <= balloon->penStartX) && (balloon->penY <= 0)) {
        return;
    }
    balloon->flags = (unsigned char)(balloon->flags | 8); /* scrolling */
    balloon->scrollFrames = 0;
    ResetBalloonPen(balloon);
    balloon->penY = 0;
}
