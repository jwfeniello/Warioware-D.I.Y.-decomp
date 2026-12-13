/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructStaffRoll ov011_021de508_usa_recovered_types
#define ConstructArrayElements target_020b5f70
#define DestructWidget_02012898 target_02012898
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define ConstructSceneBase target_02035084
#define InitSoundHandle target_02005b54
#define DestructTilemap target_02008c44
#define ConstructStaffCaption target_021de4e0
#define ConstructTilemap target_02008c18
#define ConstructListControl target_02011f90
#define ConstructResourceHandle target_0200138c
#define ClearSequenceCounter target_02001c34
/* NAMES END */
#include "wwdiy/staff_roll.h"

/* The vtables: data_ov011_021e5bd4 the table ConstructSceneBase sets the
 * base's from; 021e5e98 the scene's, 021e5ef8 its control's and 021e5f68
 * its virtual base's. */
extern int target_021e5bd4;
extern int target_021e5e98;
extern int target_021e5ef8;
extern int target_021e5f68;
int DestructWidget_02012898(void *);
void *InitSoundHandle(void *);
void *DestructTilemap(void *);
void *ConstructMenuControlBaseB(void *);
void *ConstructWidgetList_02011758(void *);
void *ConstructListControl(void *);
void *ConstructSceneBase(void *, void *);
void *ConstructStaffCaption(void *);
void ConstructResourceHandle(void *);
void ClearSequenceCounter(void *);
void ConstructTilemap(void *);
void ConstructArrayElements(void *, int, int, void *, void *);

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

    ConstructResourceHandle(&scene->virtualBaseVtable);
    ConstructSceneBase(scene, &target_021e5bd4);
    scene->base.vtable = &target_021e5e98;
    scene->virtualBaseVtable = &target_021e5f68;
    scene->base.control.vtable = &target_021e5ef8;
    ConstructArrayElements(scene->boardOff, STAFF_COLORS, TILEMAP_SIZE, ConstructTilemap, DestructTilemap);
    ConstructArrayElements(scene->boardOn, STAFF_COLORS, TILEMAP_SIZE, ConstructTilemap, DestructTilemap);
    ConstructMenuControlBaseB(&scene->pauseButtonList);
    ConstructArrayElements(&scene->pauseButton, 1, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->targetList);
    ConstructArrayElements(scene->targetSprites, STAFF_TARGET_SPRITES, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->effectList);
    ConstructArrayElements(scene->sparks, STAFF_SPARKS + STAFF_PARTICLES, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->fallerList);
    ConstructArrayElements(scene->fallerSprites, STAFF_FALLERS, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->trailList);
    ConstructArrayElements(scene->trailSprites, STAFF_TRAILS, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->digitList);
    ConstructArrayElements(scene->digits, STAFF_DIGITS, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->stageList);
    ConstructArrayElements(scene->stageSprites, STAFF_STAGE_SPRITES, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->boardObjectList);
    ConstructArrayElements(scene->boardObjects, 8, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->pauseList);
    ConstructArrayElements(scene->pauseSprites, STAFF_PAUSE_SPRITES, sizeof(MenuSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructListControl(&scene->fade);
    ConstructStaffCaption(&scene->captions[0]);
    ConstructStaffCaption(&scene->captions[1]);
    ClearSequenceCounter(&scene->sequence);
    InitSoundHandle(scene->sounds[0]);
    InitSoundHandle(scene->sounds[1]);
    i = 0;
    scene->sprites.files[0] = 0;
    scene->sprites.files[1] = 0;
    scene->sprites.palette = 0;
    scene->sprites.characters = 0;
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
