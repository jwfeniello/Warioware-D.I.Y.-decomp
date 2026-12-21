#include "wwdiy/event_script.h"
#include "wwdiy/system.h"

void ReplaceSceneMode(void *manager, int mode);
void RequestSceneMode(void *manager, int mode);
void ReturnToPreviousScene(void *manager);
void PlayMusicOnce(SoundSystem *, int music);
void StopMusic(SoundSystem *, int frames);
void LoadScreenSoundGroup(SoundSystem *, int group);
void SetEntryAnimation(MenuSprite *, int animation, int frame);
void CancelPromptWindow();
void LoadEventScene();
void UnloadEventScene();
void target_0204f580(); /* DrawEventObjectFrame */

#define EVENT_MUSIC_GROUP 15
#define EVENT_MUSIC 0x154
#define MUSIC_STOP_FRAMES 16

/* Shows an object's animation and frame on its sprites: the marked object's
 * first sprite always shows frame 1, the effect starts over. */
void DrawEventObjectFrame(EventObject *object) {
    MenuSprite *shade;
    MenuSprite *picture;
    MenuSprite *effect;
    int frame;

    shade = object->sprites[EVENT_SPRITE_SHADE];
    if (shade != 0) {
        if (object->marked != 0) {
            frame = 1;
        } else {
            frame = object->frame;
        }
        SetEntryAnimation(shade, object->animation, frame);
    }
    picture = object->sprites[EVENT_SPRITE_PICTURE];
    if (picture != 0) {
        SetEntryAnimation(picture, object->animation, object->frame);
    }
    effect = object->sprites[EVENT_SPRITE_EFFECT];
    if (effect == 0) {
        return;
    }
    SetEntryAnimation(effect, 0, 0);
}

/* Virtual slot 15 of the tutorial stage: loads and starts its music. */
void StartEventMusic(void) {
    LoadScreenSoundGroup(&gSound, EVENT_MUSIC_GROUP);
    PlayMusicOnce(&gSound, EVENT_MUSIC);
}

/* Leaves the tutorial stage for the screen below it (the fade's done
 * callback, EVENT_CB_LEAVE_AFTER_FADE). */
void LeaveEventScene(EventScene *scene) {
    ReturnToPreviousScene(scene->base.manager);
}

/* Virtual slot 12 of the tutorial stage: frees what it loaded. */
void UnloadEventSceneSlot(void) {
    UnloadEventScene();
}

/* Virtual slot 14 of the tutorial stage: stops its music in 16 frames. */
void StopEventMusic(void) {
    StopMusic(&gSound, MUSIC_STOP_FRAMES);
}

/* Virtual slot 2 of the tutorial stage: load. */
void LoadEventSceneSlot(void) {
    LoadEventScene();
}

/* SCRIPT_OP_REQUEST_SCENE on the tutorial stage: opens the screen (enum
 * SceneMode in the script object's id) on top of it. */
void RequestSceneFromEvent(EventScene *scene, MenuSprite *script) {
    RequestSceneMode(scene->base.manager, script->id);
}

/* SCRIPT_OP_REPLACE_SCENE on the tutorial stage: changes to the screen in
 * the script object's id. */
void ReplaceSceneFromEvent(EventScene *scene, MenuSprite *script) {
    ReplaceSceneMode(scene->base.manager, script->id);
}

/* Sets an object's frame (0-1) and shows it; returns the frame it has. */
int SetEventObjectFrame(EventObject *object, int frame) {
    if ((frame >= 0) && (frame < EVENT_OBJECT_FRAMES)) {
        object->frame = frame;
        target_0204f580();
    }
    return object->frame;
}

/* EVENT_CB_SAVED: the progress is saved, closes the saving window. */
void CloseEventSavingWindow(void) {
    CancelPromptWindow();
}

/* Virtual slot 13 of the tutorial stage: loads it again. */
void ReloadEventScene(void) {
    LoadEventScene();
}

/* Sets an object's animation (0-2) and shows it; returns the one it has. */
int SetEventObjectAnimation(EventObject *object, int animation) {
    if ((animation >= 0) && (animation < EVENT_OBJECT_ANIMATIONS)) {
        object->animation = animation;
        target_0204f580();
    }
    return object->animation;
}
