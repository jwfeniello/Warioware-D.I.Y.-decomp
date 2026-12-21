#include "wwdiy/menu_ui.h"

extern int gPlayerName;        /* gSaveManager.record.playerName */
signed char *ExpandTextMarkers(MenuTextBuffer *, signed char *text);
void *CenterSingleBalloonLine(TutorialBalloon *);
void SetMessageArg(void *, int tag, int text);
void ResetBalloonText(TutorialBalloon *);
void StartBalloonTextScroll(TutorialBalloon *);
void ResetBalloonPen(TutorialBalloon *);

#define MESSAGE_TAG_PLAYER_NAME 12 /* {12} in a text is the player's name */
#define BALLOON_TEXT_COLOR 8

/* Gives the balloon a new text to type from its start: moves a finished
 * text out of the way, or re-opens the balloon if it was still typing, and
 * fills the player's name into the text. */
void SetBalloonText(TutorialBalloon *balloon, int text) {
    unsigned char flags;

    flags = balloon->flags;
    if (((unsigned int)(flags << 0x1D) >> 0x1F) != 0) { /* BalloonBits.done */
        balloon->flags = flags & ~4;
        StartBalloonTextScroll(balloon);
    } else if (balloon->width > 0) {
        balloon->flags = flags & ~4;
        ResetBalloonText(balloon);
    }
    balloon->flags &= ~4;
    SetMessageArg(&balloon->text, MESSAGE_TAG_PLAYER_NAME, (int)&gPlayerName);
    ExpandTextMarkers(&balloon->text, (signed char *)text);
    balloon->position = 0;
    balloon->wait = 0;
    balloon->speed = 1;
    balloon->color = BALLOON_TEXT_COLOR;
    ResetBalloonPen(balloon);
    CenterSingleBalloonLine(balloon);
}
