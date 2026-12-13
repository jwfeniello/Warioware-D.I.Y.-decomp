/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_ov020_021e773c ov020_021e773c_usa_member_profile
#define gPlaySteps target_021e77e0
/* NAMES END */
/* The scene as C++ sees it for member pointers: the control (the receiver
 * of every callback) is a base class at +0x38. */
struct PlaySceneHead { char padding[56]; };
struct PlayControl { int state; };
struct PlaySceneClass : PlaySceneHead, PlayControl { int state; };
typedef void (PlaySceneClass::*PlayStepMethod)();
typedef void (PlayControl::*PlayControlMethod)();

/* data_ov020_021e77e0, the step table (8-byte entries, enum PlayStep in
 * wwdiy/microgame_play.h); only the entries used here are named. Arrays
 * instead of these padded structs compile differently. */
struct PlayStepTable {
  char steps0[7 * 8];
  PlayStepMethod continueButton;        /* PLAY_STEP_CONTINUE_BUTTON (7) */
  char steps8[2 * 8];
  PlayStepMethod quitButton;            /* PLAY_STEP_QUIT_BUTTON (10) */
  char steps11[3 * 8];
  PlayStepMethod retryButton;           /* PLAY_STEP_RETRY_BUTTON (14) */
  char steps15[1 * 8];
  PlayStepMethod pauseQuitButton;       /* PLAY_STEP_PAUSE_QUIT_BUTTON (16) */
};
extern "C" PlayStepTable gPlaySteps;
/* The button tables AttachSpriteWidgetToVector builds the panels' buttons
 * from: 0x40-byte entries with the press handler at +0x18.
 * data_ov020_021e790c: the score panel's retry and quit buttons. */
struct ScoreButtonInfos {
  char retry0[24];
  PlayControlMethod retryPress;         /* entry 0 + 0x18 */
  char retry20[0x40 - 0x20 + 0x18];
  PlayControlMethod quitPress;          /* entry 1 + 0x18 */
};
extern "C" ScoreButtonInfos target_021e790c;
/* data_ov020_021e7a94: the pause menu's items (one without a handler,
 * continue, quit). */
struct PauseMenuInfos {
  char item0[0x40 + 0x18];
  PlayControlMethod continuePress;      /* entry 1 + 0x18 */
  char continue20[0x40 - 0x20 + 0x18];
  PlayControlMethod quitPress;          /* entry 2 + 0x18 */
};
extern "C" PauseMenuInfos target_021e7a94;

/* Static initializer of ov020: copies four step table entries into the
 * button tables as press handlers, converted to members of the control
 * (the conversion lowers the stored this adjustment by 2 * 0x38). */
extern "C" void __sinit_ov020_021e773c() {
    target_021e7a94.continuePress = static_cast<PlayControlMethod>(gPlaySteps.continueButton);
    target_021e7a94.quitPress = static_cast<PlayControlMethod>(gPlaySteps.pauseQuitButton);
    target_021e790c.retryPress = static_cast<PlayControlMethod>(gPlaySteps.retryButton);
    target_021e790c.quitPress = static_cast<PlayControlMethod>(gPlaySteps.quitButton);
}
