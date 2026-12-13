/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LaunchErasePiece ov006_021e0894_usa_point_update
#define PushShownMotionKeyframe target_0200d75c
#define ClearMotion target_0200d814
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "wwdiy/factory_settings.h"

void PushShownMotionKeyframe(unsigned char *motion, unsigned char time, int, int x, int y, int);
void ClearMotion(unsigned char *motion);
void ActivateButtonAndPlaySound(FactoryScene *, FactorySprite *, unsigned char, int, int);

/* Press handler of the erase game's button (FACTORY_STEP_DROP_ERASE_PIECE):
 * locks the button and launches the piece, which moves
 * FACTORY_ERASE_DROP pixels in y over 8 frames; when its animation ends
 * FACTORY_STEP_CHECK_ERASE_DROP checks where it landed. */
void LaunchErasePiece(FactoryScene *scene, FactorySprite *button) {
    unsigned char *motion;

    button->flags |= SCENE_CONTROL_LOCKED;
    ActivateButtonAndPlaySound(scene, button, 0U, 1, 0);
    motion = scene->eraseSprites[1].motion;
    if (motion != 0) {
        ClearMotion(motion);
        PushShownMotionKeyframe(motion, 0U, -1, 0, 0, 2);
        PushShownMotionKeyframe(motion, 8U, -1, 0, FACTORY_ERASE_DROP, 1);
    }
    {
        SceneCallback next = gFactorySteps[FACTORY_STEP_CHECK_ERASE_DROP];
        next.adjust -= SCENE_CALLBACK_ADJUST;
        scene->eraseSprites[1].done = next;
    }
}
