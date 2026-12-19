/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepPlayGameOver ov020_021e269c_usa_ShowRoundScores
#define BuildTextGlyphs target_020123a0
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define StepPlayGameOver_data_021e8074 target_021e8074
#define sprintf target_020ab084
#define SetControlVisibility target_0200ea20
#define MemClear target_020b68d0
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" {
extern unsigned char gMessageBank[];
extern char StepPlayGameOver_data_021e8074[]; /* "%3d" */
char *GetMessageString(unsigned char *, int);
void SetControlVisibility(void *, int), MemClear(char *, int),
    sprintf(char *, char *, int),
    BuildTextGlyphs(void *, int, int, int, int, int, int, int, int, char *, int,
                    void *, int, int, int);
}

/* The session's score as shown: gamesPlayed capped to 999. The code
 * computes it again at every use. */
#define SHOWN_SCORE(play) \
  ((play)->gamesPlayed > PLAY_SHOWN_SCORE_MAX ? PLAY_SHOWN_SCORE_MAX : (play)->gamesPlayed)

/* Message bank entries of the score panel. */
#define MESSAGE_SCORE 20
#define MESSAGE_BEST 21
#define MESSAGE_22 22
#define MESSAGE_RANK_1 23   /* 24, 25 for the next ranks */
/* BuildTextGlyphs colour arguments: the matching row is drawn in
 * COLOUR_MATCH. */
#define COLOUR_MATCH 5
#define COLOUR_NORMAL 9

/* Step PLAY_STEP_GAME_OVER: runs updateGameOver with the time since the
 * outro started until PLAY_GAME_OVER_TICKS after the microgame's start
 * plus its length, at one tick per frame. Then it opens the score panel:
 * the session's score and, when the session has a high score table, the
 * three best scores, the one equal to this score highlighted. Moves on to
 * PLAY_STEP_SCORE_SCREEN and calls onScoreScreen. */
extern "C" void StepPlayGameOver(MicrogamePlayScene *scene) {
  char text[8];
  MicrogamePlay *play = PLAY(scene);
  if (play->paused) {
    scene->whilePaused();
    return;
  }
  int previous = play->time, end = play->playLength + PLAY_GAME_OVER_TICKS;
  play->time += PLAY_TICK;
  scene->updateGameOver(play->time - ((play->playLength + PLAY_ROUND_END_TICKS) << 12));
  if (play->time < (end << 12) || previous >= (end << 12))
    return;
  play->time = 0;
  play->commandText.step = gNoCallback;
  PLAY_SET_CALLBACK(play->stepList.step, PLAY_STEP_SCORE_SCREEN);
  SetControlVisibility(&play->scorePanel, 1);
  BuildTextGlyphs(&play->labels[PLAY_LABEL_SCORE_HEADING], play->sprites[PLAY_SPRITES_TEXT].cells, 640, 2, 15, 0, 16, 32,
                  32, GetMessageString(gMessageBank, MESSAGE_SCORE), 1, play->fontLarge,
                  9, 2, 1);
  BuildTextGlyphs(&play->labels[PLAY_LABEL_7], play->sprites[PLAY_SPRITES_TEXT].cells, 640, 17, 15, 0, 16,
                  16, 16, GetMessageString(gMessageBank, MESSAGE_22), 1,
                  play->fontSmall, 5, 0, 1);
  MemClear(text, 8);
  sprintf(text, StepPlayGameOver_data_021e8074, SHOWN_SCORE(play));
  BuildTextGlyphs(&play->labels[PLAY_LABEL_SCORE], play->sprites[PLAY_SPRITES_TEXT].cells, 640, 10, 15, 0, 16,
                  32, 32, text, 1, play->fontLarge, 5, 1, 1);
  if (gPlayHighScores) {
    /* Which row equals the score, checked from the third up; the first
     * match wins. */
    int third = play->newHighScore && gPlayHighScores[2] == SHOWN_SCORE(play);
    int second = (play->newHighScore && gPlayHighScores[2] != SHOWN_SCORE(play)) &&
                 gPlayHighScores[1] == SHOWN_SCORE(play);
    int first = ((play->newHighScore && gPlayHighScores[2] != SHOWN_SCORE(play)) &&
                 gPlayHighScores[1] != SHOWN_SCORE(play)) &&
                gPlayHighScores[0] == SHOWN_SCORE(play);
    BuildTextGlyphs(&play->labels[PLAY_LABEL_BEST_HEADING], play->sprites[PLAY_SPRITES_TEXT].cells, 640, 13, 15, 0, 32,
                    16, 16, GetMessageString(gMessageBank, MESSAGE_BEST), 1,
                    play->fontSmall, 9, 2, 1);
    BuildTextGlyphs(&play->labels[PLAY_LABEL_RANK_1], play->sprites[PLAY_SPRITES_TEXT].cells, 640, 22, 15, 0, 32,
                    16, 16, GetMessageString(gMessageBank, MESSAGE_RANK_1), 1,
                    play->fontSmall, first ? COLOUR_MATCH : COLOUR_NORMAL, 2, 1);
    BuildTextGlyphs(&play->labels[PLAY_LABEL_RANK_2], play->sprites[PLAY_SPRITES_TEXT].cells, 640, 28, 15, 0, 32,
                    16, 16, GetMessageString(gMessageBank, MESSAGE_RANK_1 + 1), 1,
                    play->fontSmall, second ? COLOUR_MATCH : COLOUR_NORMAL, 2, 1);
    BuildTextGlyphs(&play->labels[PLAY_LABEL_RANK_3], play->sprites[PLAY_SPRITES_TEXT].cells, 640, 34, 15, 0, 32,
                    16, 16, GetMessageString(gMessageBank, MESSAGE_RANK_1 + 2), 1,
                    play->fontSmall, third ? COLOUR_MATCH : COLOUR_NORMAL, 2, 1);
    play->labels[PLAY_LABEL_RANK_1].highlighted = first ? 1 : 0;
    play->labels[PLAY_LABEL_RANK_2].highlighted = second ? 1 : 0;
    play->labels[PLAY_LABEL_RANK_3].highlighted = third ? 1 : 0;
    sprintf(text, StepPlayGameOver_data_021e8074, gPlayHighScores[0]);
    BuildTextGlyphs(&play->labels[PLAY_LABEL_BEST_1], play->sprites[PLAY_SPRITES_TEXT].cells, 640, 2, 15, 0, 32,
                    32, 32, text, 0, play->fontLarge, first ? COLOUR_MATCH : COLOUR_NORMAL, 1, 1);
    sprintf(text, StepPlayGameOver_data_021e8074, gPlayHighScores[1]);
    BuildTextGlyphs(&play->labels[PLAY_LABEL_BEST_2], play->sprites[PLAY_SPRITES_TEXT].cells, 640, 5, 15, 0, 32,
                    32, 32, text, 0, play->fontLarge, second ? COLOUR_MATCH : COLOUR_NORMAL, 1, 1);
    sprintf(text, StepPlayGameOver_data_021e8074, gPlayHighScores[2]);
    BuildTextGlyphs(&play->labels[PLAY_LABEL_BEST_3], play->sprites[PLAY_SPRITES_TEXT].cells, 640, 8, 15, 0, 32,
                    32, 32, text, 0, play->fontLarge, third ? COLOUR_MATCH : COLOUR_NORMAL, 1, 1);
    play->labels[PLAY_LABEL_BEST_1].highlighted = first ? 1 : 0;
    play->labels[PLAY_LABEL_BEST_2].highlighted = second ? 1 : 0;
    play->labels[PLAY_LABEL_BEST_3].highlighted = third ? 1 : 0;
  }
  scene->onScoreScreen();
}
