/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructStaffRoll ov011_021de508_usa_recovered_types
#define __cxa_vec_ctor target_020b5f70
#define DestructSprite target_02012898
#define ConstructDisplayContainerB target_0200feb4
#define ConstructSpriteB target_02011758
#define ConstructSceneBase target_02035084
#define ConstructSoundPlayer target_02005b54
#define DestructTilemap target_02008c44
#define ConstructStaffCaption target_021de4e0
#define ConstructTilemap target_02008c18
#define vtable_CStaff_021e5e98 target_021e5e98
#define vtable_CStaff target_021e5ef8
#define vtable_CStaff_021e5f68 target_021e5f68
#define ConstructDisplayFade target_02011f90
#define ConstructTask target_0200138c
#define ClearStepSequence target_02001c34
/* NAMES END */
#include "wwdiy/staff_roll.h"

/* The vtables: data_ov011_021e5bd4 the table ConstructSceneBase sets the
 * base's from; 021e5e98 the scene's, 021e5ef8 its control's and 021e5f68
 * its virtual base's. */
extern int target_021e5bd4;
extern int vtable_CStaff_021e5e98;
extern int vtable_CStaff;
extern int vtable_CStaff_021e5f68;
int DestructSprite(void *);
void *ConstructSoundPlayer(void *);
void *DestructTilemap(void *);
void *ConstructDisplayContainerB(void *);
void *ConstructSpriteB(void *);
void *ConstructDisplayFade(void *);
void *ConstructSceneBase(void *, void *);
void *ConstructStaffCaption(void *);
void ConstructTask(void *);
void ClearStepSequence(void *);
void ConstructTilemap(void *);
void __cxa_vec_ctor(void *, int, int, void *, void *);

#define TILEMAP_SIZE 0x14

/* The constructor of CStaff (scene mode 32, 0x150F4 bytes): builds the
 * virtual base, the scene base and the members, and sets the starting
 * values: no touch (-1), speed 1.0, a perfect run so far. The sprites are
 * set up later (func_ov011_021df8cc). */
StaffRoll *ConstructStaffRoll(StaffRoll *scene) {
    StaffRoll *at;
    int i;
    int zero;
    int k;

    ConstructTask(&scene->virtualBaseVtable);
    ConstructSceneBase(scene, &target_021e5bd4);
    scene->base.vtable = &vtable_CStaff_021e5e98;
    scene->virtualBaseVtable = &vtable_CStaff_021e5f68;
    scene->base.control.vtable = &vtable_CStaff;
    __cxa_vec_ctor(scene->boardOff, STAFF_COLORS, TILEMAP_SIZE, ConstructTilemap, DestructTilemap);
    __cxa_vec_ctor(scene->boardOn, STAFF_COLORS, TILEMAP_SIZE, ConstructTilemap, DestructTilemap);
    ConstructDisplayContainerB(&scene->pauseButtonList);
    __cxa_vec_ctor(&scene->pauseButton, 1, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->targetList);
    __cxa_vec_ctor(scene->targetSprites, STAFF_TARGET_SPRITES, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->effectList);
    __cxa_vec_ctor(scene->sparks, STAFF_SPARKS + STAFF_PARTICLES, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->fallerList);
    __cxa_vec_ctor(scene->fallerSprites, STAFF_FALLERS, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->trailList);
    __cxa_vec_ctor(scene->trailSprites, STAFF_TRAILS, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->digitList);
    __cxa_vec_ctor(scene->digits, STAFF_DIGITS, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->stageList);
    __cxa_vec_ctor(scene->stageSprites, STAFF_STAGE_SPRITES, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->boardObjectList);
    __cxa_vec_ctor(scene->boardObjects, 8, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->pauseList);
    __cxa_vec_ctor(scene->pauseSprites, STAFF_PAUSE_SPRITES, sizeof(MenuSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayFade(&scene->fade);
    ConstructStaffCaption(&scene->captions[0]);
    ConstructStaffCaption(&scene->captions[1]);
    ClearStepSequence(&scene->sequence);
    ConstructSoundPlayer(scene->sounds[0]);
    ConstructSoundPlayer(scene->sounds[1]);
    i = 0;
    scene->sprites.files[0] = 0;
    scene->sprites.files[1] = 0;
    scene->sprites.cells = 0;
    scene->sprites.animations = 0;
    scene->targetCount = 0;
    scene->section = 0;
    scene->unknown14968 = 0;
    scene->score = 0;
    scene->streak = 0;
    scene->perfect = 1;
    scene->nextSpark = 0;
    scene->nextTrail = 0;
    scene->touchX = -1;
    scene->touchY = -1;
    scene->fontFile = 0;
    zero = 0;
    do {
        at = STAFF_ELEMENT(scene, explosions, i);
        at->explosions[0].active = zero;
        at->explosions[0].x = zero;
        at->explosions[0].y = zero;
        i += 1;
        at->explosions[0].frames = zero;
    } while (i < STAFF_EXPLOSIONS);
    zero = 0;
    /* particles[i].active = 0, written as the retail code adds it up:
     * scene + i * 0x18 + 0x14000, then + 0xC00 (0x14C00 = particles). */
    do {
        unsigned char *high = (unsigned char *)STAFF_ELEMENT(scene, particles, zero) + 0x14000;
        zero += 1;
        high[0xC00] = 0;
    } while (zero < STAFF_PARTICLES);
    scene->inputLocked = 0;
    scene->guardedSection = 0;
    scene->scroll = 0;
    scene->frontLayer = 0;
    scene->color = 0;
    scene->nextColor = 0;
    scene->colorFade = 0;
    scene->speed = STAFF_SPEED_NORMAL;
    scene->revealLimit = 0;
    scene->revealIndex = 0;
    scene->unknown150A4 = 0;
    scene->hangActive = 0;
    scene->hangReturning = 0;
    scene->hangFrames = 0;
    return scene;
}
