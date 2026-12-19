/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMicrogamePlayBase ov020_021de4e0_usa_ConstructSceneRecordScreen
#define ConstructSpriteB target_02011758
#define ConstructPlayLabel target_021de8a0
#define ConstructDisplayContainerB target_0200feb4
#define ConstructPaletteResource target_02007930
#define ConstructArrayElements target_020b5f70
#define ConstructImageBuffer target_01ff81c4
#define InitSoundHandle target_02005b54
#define ConstructTilemap target_02008c18
#define DestructSprite target_02012898
#define ConstructShelfMedia target_0203d4f4
#define DestructShelfMedia target_0203d6e4
#define gPlayControlVtable target_021e7cbc
#define ConstructSceneBase target_02035084
#define ConstructMicrogameRuntime_01ff9bc0 target_01ff9bc0
#define ConstructDisplayFade target_02011f90
#define ConstructMicrogameDisplay target_02033220
#define ResetRecordBuffer_021e4de0 target_021e4de0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_play.h"

extern "C" {
extern u8 gPlayControlVtable[]; /* the control's vtable */
void ConstructSceneBase(MicrogamePlay *, u8 *vtables);
void ConstructArrayElements(void *, int count, int size, void (*construct)(void *),
                            void (*destruct)(void *));
void ConstructImageBuffer(CanvasSurface *), ConstructMicrogameRuntime_01ff9bc0(MicrogameRuntime *),
    InitSoundHandle(void *), ConstructPaletteResource(void *), ConstructTilemap(void *),
    ConstructDisplayContainerB(void *), ConstructSpriteB(void *), ConstructDisplayFade(SceneFade *),
    DestructSprite(void *), ConstructMicrogameDisplay(void *), ConstructShelfMedia(void *),
    DestructShelfMedia(void *), ConstructPlayLabel(PlayLabel *),
    ResetRecordBuffer_021e4de0(PlayRoundList *);
}

/* thread's `state` (an OSThread's, at + 0x64): 2 is terminated. */
#define PLAY_THREAD_STATE(play) (*(int *)((play)->thread + 0x64))
#define THREAD_TERMINATED 2

/* The base-object constructor of the play scene, run by a subclass's
 * constructor with its table of vtables (DestructMicrogameRuntimeSceneBase is
 * its counterpart): constructs the base class with the rest of the table,
 * sets the scene's, the virtual base's (found through vtable[-3]) and the
 * control's vtables, constructs every member in order and clears the
 * session state. */
extern "C" MicrogamePlay *ConstructMicrogamePlayBase(MicrogamePlay *play, u8 *vtables) {
    ConstructSceneBase(play, vtables + 4);
    *(int **)play = *(int **)vtables;
    int *vtable = *(int **)play;
    *(int *)((u8 *)play + vtable[-3]) = *(int *)(vtables + 28);
    *(u8 **)play->control = gPlayControlVtable;
    ConstructImageBuffer(&play->surfaces[0]);
    ConstructImageBuffer(&play->surfaces[1]);
    ConstructImageBuffer(&play->surfaces[2]);
    ConstructImageBuffer(&play->surfaces[3]);
    ConstructPaletteResource(play->resources[0]);
    ConstructPaletteResource(play->resources[1]);
    ConstructPaletteResource(play->resources[2]);
    ConstructPaletteResource(play->resources[3]);
    ConstructPaletteResource(play->resources[4]);
    ConstructPaletteResource(play->resources[5]);
    ConstructTilemap(play->bgResources[0]);
    ConstructTilemap(play->bgResources[1]);
    ConstructTilemap(play->bgResources[2]);
    ConstructDisplayContainerB(&play->list262C);
    ConstructDisplayContainerB(&play->stepList);
    ConstructSpriteB(&play->widget27DC);
    ConstructSpriteB(&play->countdown);
    ConstructSpriteB(&play->commandText);
    ConstructDisplayContainerB(&play->list2C2C);
    ConstructArrayElements(play->widgets2D04, 40, sizeof(PlayWidget), ConstructSpriteB,
                           DestructSprite);
    ConstructDisplayContainerB(&play->pauseMenu);
    ConstructArrayElements(play->pauseMenuItems, 3, sizeof(PlayWidget), ConstructSpriteB,
                           DestructSprite);
    ConstructDisplayContainerB(&play->gameOverPanel);
    ConstructDisplayContainerB(&play->scorePanel);
    ConstructArrayElements(play->scoreButtons, 2, sizeof(PlayWidget), ConstructSpriteB,
                           DestructSprite);
    ConstructDisplayContainerB(&play->openingList);
    ConstructSpriteB(&play->openingPictures[0]);
    ConstructSpriteB(&play->openingPictures[1]);
    ConstructSpriteB(&play->openingPictures[2]);
    ConstructSpriteB(&play->openingPictures[3]);
    ConstructSpriteB(&play->openingPictures[4]);
    ConstructArrayElements(play->cartridges, 48, sizeof(PlayButton), ConstructShelfMedia,
                           DestructShelfMedia);
    ConstructArrayElements(play->roundButtons, 8, sizeof(PlayButton), ConstructShelfMedia,
                           DestructShelfMedia);
    ConstructPlayLabel(&play->labels[0]);
    ConstructPlayLabel(&play->labels[1]);
    ConstructPlayLabel(&play->labels[2]);
    ConstructPlayLabel(&play->labels[3]);
    ConstructPlayLabel(&play->labels[4]);
    ConstructPlayLabel(&play->labels[5]);
    ConstructPlayLabel(&play->labels[6]);
    ConstructPlayLabel(&play->labels[7]);
    ConstructPlayLabel(&play->labels[8]);
    ConstructPlayLabel(&play->labels[9]);
    ConstructPlayLabel(&play->labels[10]);
    ConstructPlayLabel(&play->labels[11]);
    ConstructSpriteB(&play->pauseButton);
    ConstructDisplayFade(&play->fade);
    ConstructMicrogameRuntime_01ff9bc0(&play->runtime);
    ConstructMicrogameDisplay(play->display);
    ResetRecordBuffer_021e4de0(&play->rounds);
    InitSoundHandle(play->effectSounds);
    InitSoundHandle(play->music);
    InitSoundHandle(play->music2);
    /* Word by word, as the retail code does. */
    play->sprites[0].files[0] = 0;
    play->sprites[0].files[1] = 0;
    play->sprites[0].cells = 0;
    play->sprites[0].animations = 0;
    play->sprites[1].files[0] = 0;
    play->sprites[1].files[1] = 0;
    play->sprites[1].cells = 0;
    play->sprites[1].animations = 0;
    play->sprites[2].files[0] = 0;
    play->sprites[2].files[1] = 0;
    play->sprites[2].cells = 0;
    play->sprites[2].animations = 0;
    play->sprites[3].files[0] = 0;
    play->sprites[3].files[1] = 0;
    play->sprites[3].cells = 0;
    play->sprites[3].animations = 0;
    play->paused = 0;
    play->savedLayers[0] = 0;
    play->savedLayers[1] = 0;
    play->time = 0;
    play->previousTime = 0;
    play->loadTime = 0;
    play->unknown411F0 = 0;
    play->lives = 0;
    play->gamesPlayed = 0;
    play->level = 0;
    play->playLength = 0;
    play->paletteCycleTime = 0;
    play->newHighScore = 0;
    play->gamesInLevel = 0;
    play->roundButtonCount = 0;
    play->buffer41214 = 0;
    play->buffer41220 = 0;
    PLAY_THREAD_STATE(play) = THREAD_TERMINATED;
    return play;
}
