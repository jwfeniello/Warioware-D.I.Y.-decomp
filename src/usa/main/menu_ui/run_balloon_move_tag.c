#include "wwdiy/menu_ui.h"

int MoveBalloonControl(TutorialBalloon *, MenuList *, short x, short y, unsigned short frames, unsigned char curve);

/* Arguments 1 and 2 of a tag follow its value. */
#define TAG_ARGUMENT(command, i) (((int *)(command)->data)[(i) - 1])

/* A message tag that moves a part of the balloon (the panel, a speaker or
 * the balloon itself): to its x and y arguments plus (x, y), in as many
 * frames as its third argument says. The text waits that long. */
void RunBalloonMoveTag(TutorialBalloon *balloon, MenuList *control, MenuMessageCommand *command, int x, short y) {
    int frames;

    if ((control != 0) && (command != 0)) {
        frames = TAG_ARGUMENT(command, 2);
        balloon->delay = (int)(unsigned char)frames;
        MoveBalloonControl(balloon, control, (short)(x + (short)command->value), (short)(y + (short)TAG_ARGUMENT(command, 1)),
                           (unsigned short)(int)(unsigned char)frames, 1U);
    }
}
