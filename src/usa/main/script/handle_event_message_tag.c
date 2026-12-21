#include "wwdiy/event_script.h"

extern int gTypeInfoCDisplayObject;
extern int gTypeInfoCTutorialBalloon;
TutorialBalloon *__dynamic_cast();
void ChangeEventObject();
void MoveEventObject();
void ShowEventPicture();

/* MenuMessageCommand.kind once the tag has been handled. */
#define MESSAGE_TAG_DONE 24
/* Argument i (1-3) of a tag; argument 0 is `value`. */
#define TAG_ARGUMENT(command, i) (((unsigned int *)(command)->data)[(i) - 1])

/* EVENT_CB_MESSAGE_TAG: the speech moves the stage. Called by the tutorial
 * balloon for the message tags
 *   19  object, animation, effect: shows, changes or hides an object, or
 *       all of them (EVENT_ALL_OBJECTS)
 *   20  object, x, y, frames: moves it
 *   21  picture, palette: changes the sub screen's background
 * such as "{1:22:0200}First you need a background! {1:19:0c0102}...
 * {1:21:0103}" (message 0x230003). */
void HandleEventMessageTag(EventScene *scene, void *control) {
    int object;
    int i;
    unsigned short kind;
    MenuMessageCommand *command;
    TutorialBalloon *balloon;

    balloon = control;
    if (balloon != 0) {
        balloon = __dynamic_cast(balloon, &gTypeInfoCDisplayObject, &gTypeInfoCTutorialBalloon, DYNAMIC_CAST_NO_HINT);
    }
    if (balloon != 0) {
        kind = balloon->command.kind;
        command = &balloon->command;
        switch (kind) {
        case BALLOON_TAG_CALLBACK:
            command->kind = MESSAGE_TAG_DONE;
            object = command->value;
            if (object == EVENT_ALL_OBJECTS) {
                i = 0;
                do {
                    ChangeEventObject(scene, i, TAG_ARGUMENT(command, 1), TAG_ARGUMENT(command, 2));
                    i += 1;
                } while (i < EVENT_OBJECTS);
                return;
            }
            ChangeEventObject(scene, object, TAG_ARGUMENT(command, 1), TAG_ARGUMENT(command, 2));
            return;
        case BALLOON_TAG_CALLBACK_2:
            command->kind = MESSAGE_TAG_DONE;
            MoveEventObject(scene, command->value, (short)TAG_ARGUMENT(command, 1),
                                    (short)TAG_ARGUMENT(command, 2), (int)(unsigned short)TAG_ARGUMENT(command, 3));
            return;
        case BALLOON_TAG_CALLBACK_3:
            command->kind = MESSAGE_TAG_DONE;
            ShowEventPicture(scene, 1U, (unsigned char)command->value, (unsigned char)TAG_ARGUMENT(command, 1));
            break;
        }
    }
}
