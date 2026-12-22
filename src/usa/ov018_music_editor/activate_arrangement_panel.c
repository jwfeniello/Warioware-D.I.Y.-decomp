typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"

extern MusicCallback gArrangementCallbacks[]; /* the scene's callback table */
void UpdateSoundPatternHighlights(ArrangementScene *);

/* Button handler: as StartTransitionAndSetCursor_021ef888 with table
 * handler 66 in callbackEC (restarts the animation of the base at 0x38,
 * sets bit 7 of flags58, clears bit 0 of object0C84's motion flags), then
 * refreshes the pattern highlights. */
void ActivateArrangementPanel(ArrangementScene *scene, MusicWidget *button) {
    ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
    StartMotionDelay(&scene->vtable38, 8);
    {
        MusicCallback cb;
        cb.word[0] = gArrangementCallbacks[66].word[0];
        cb.word[1] = gArrangementCallbacks[66].word[1] - 0x70;
        scene->callbackEC = cb;
    }
    scene->flags58 |= 0x80;
    scene->object0C84[0x2C] &= ~1;
    UpdateSoundPatternHighlights(scene);
}
