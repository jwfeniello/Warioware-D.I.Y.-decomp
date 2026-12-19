/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructCompanyScene ov004_021dee3c_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructCompanyScene ov004_021df458_usa_m2c_consensus_sweep_sp2p4_byte
#define DeletingDestructCompanyScene ov004_021df8c4_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructDisplayContainer target_02012908
#define ConstructDisplayContainerB target_0200feb4
#define DestructSoundPlayer target_02005b70
#define DestructMotion target_0200cd04
#define ConstructDisplayObjectB target_0200dcd0
#define gSaveManager target_021a2d24
#define GetLessonProgress target_0202a4b4
#define DestructTilemap target_02008c44
#define DestructPalette target_0200794c
#define ConstructPalette target_02007930
#define ConstructTilemap target_02008c18
#define ConstructArrayElements target_020b5f70
#define DestroyArray target_020b6020
#define vtable_CCompany_021ed46c target_021ed46c
#define vtable_CCompany target_021ed4cc
#define vtable_CCompany_021ed53c target_021ed53c
#define DestructSprite target_02012898
#define DestructImageBuffer target_01ff81fc
#define DestructCompanyLabels target_021de560
#define DestructSwingSprite target_021df430
#define ConstructImageBuffer target_01ff81c4
#define ReleaseCompanySceneResources target_021e3f28
#define DestructDisplayContainerBase target_02011b80
#define DestructKeyboard target_0203aa6c
#define DestructMask target_02045da8
#define ConstructSwingSpriteList target_021df3fc
#define DestructSavingWindow target_0203a420
#define ConstructSpriteB target_02011758
#define ConstructDisplayFade target_02011f90
#define ConstructSceneBase target_02035084
#define DestructSceneBase target_0203553c
#define ConstructSavingWindow target_02039e10
#define ConstructKeyboard target_0203a888
#define ConstructMask target_02045d24
#define ConstructCompanyLabels target_021de4e0
#define ConstructSwingSprite target_021dec84
#define ConstructTask target_0200138c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/company.h"

void *DestructPalette(void *);
void *ConstructDisplayObjectB(void *);
void *DestructDisplayContainerBase(void *);
void *DestructDisplayContainer(void *);
void *DestructKeyboard(void *);
void *DestructMask(void *);
void *ConstructSwingSpriteList(void *);
extern int target_021eba04;        /* passed to the base's constructor and destructor (probably a VTT) */
extern int vtable_CCompany_021ed46c;        /* vtable of CompanyScene */
extern int vtable_CCompany;        /* vtable of its control (SceneBase.control) */
extern int vtable_CCompany_021ed53c;        /* vtable of the second base at resourceVtable */
extern int gSaveManager;
int DestructSoundPlayer(void *);
int DestructMotion(void *);
int DestructSprite(void *);
int DestructSavingWindow(void *);
unsigned char GetLessonProgress(void *save, int kind, int lesson);
void *DestructImageBuffer(void *);
void *DestructTilemap(void *);
void *ConstructDisplayContainerB(void *);
void *ConstructSpriteB(void *);
void *ConstructDisplayFade(void *);
void *ConstructSceneBase(void *, void *);
void *DestructSceneBase(void *, void *);
void *ConstructSavingWindow(void *);
void *ConstructKeyboard(void *);
void *ConstructMask(void *);
void *ConstructCompanyLabels(void *);
void *DestructCompanyLabels(void *);
void *ConstructSwingSprite(void *);
void *DestructSwingSprite(void *);
void ConstructImageBuffer(void *);
void ConstructTask(void *);
void OperatorDelete_02002878(void *);
void ConstructPalette(void *);
void ConstructTilemap(void *);
void ConstructArrayElements(void *, int, int, void *, void *);
void DestroyArray(void *, int, int, void *);
void ReleaseCompanySceneResources(void *);

#define SPRITE_SIZE sizeof(CompanySprite)
#define TILEMAP_SIZE sizeof(CompanyTilemap)
#define CONSTRUCT_TILEMAPS(array) \
    ConstructArrayElements((array), sizeof(array) / TILEMAP_SIZE, TILEMAP_SIZE, ConstructTilemap, DestructTilemap)
#define CONSTRUCT_SPRITES(array) \
    ConstructArrayElements((array), sizeof(array) / SPRITE_SIZE, SPRITE_SIZE, ConstructSpriteB, DestructSprite)
#define DESTROY_TILEMAPS(array) DestroyArray((array), sizeof(array) / TILEMAP_SIZE, TILEMAP_SIZE, DestructTilemap)
#define DESTROY_SPRITES(array) DestroyArray((array), sizeof(array) / SPRITE_SIZE, SPRITE_SIZE, DestructSprite)

/* Constructs the company scene: the second base (resourceVtable) first,
 * the scene base, the vtables, then every member in order. Reads the
 * lesson progress from the save: the three game lessons, their sum, and
 * the record and comic lessons (the kinds are SaveKind values). */
void *ConstructCompanyScene(CompanyScene *scene) {
    ConstructTask(&scene->resourceVtable);
    ConstructSceneBase(scene, &target_021eba04);
    scene->base.vtable = &vtable_CCompany_021ed46c;
    scene->resourceVtable = &vtable_CCompany_021ed53c;
    scene->base.control.vtable = &vtable_CCompany;
    CONSTRUCT_TILEMAPS(scene->lobbyTilemaps);
    CONSTRUCT_TILEMAPS(scene->jobTilemaps);
    CONSTRUCT_TILEMAPS(scene->classTilemaps);
    CONSTRUCT_TILEMAPS(scene->lessonTilemaps);
    CONSTRUCT_TILEMAPS(scene->stepTilemaps);
    CONSTRUCT_TILEMAPS(scene->dojoTilemaps);
    CONSTRUCT_TILEMAPS(scene->problemTilemaps);
    CONSTRUCT_TILEMAPS(scene->tilemaps2E58);
    CONSTRUCT_TILEMAPS(scene->hintTilemaps);
    CONSTRUCT_TILEMAPS(scene->resultTilemaps);
    CONSTRUCT_TILEMAPS(scene->tilemaps3074);
    ConstructTilemap(&scene->windowTilemap1);
    ConstructTilemap(&scene->windowTilemap2);
    ConstructImageBuffer(&scene->jobThumbnails);
    ConstructImageBuffer(&scene->jobThumbnail);
    ConstructPalette(scene->palettes[0]);
    ConstructPalette(scene->palettes[1]);
    ConstructPalette(scene->palettes[2]);
    ConstructCompanyLabels(&scene->labels);
    ConstructSavingWindow(scene->promptSprite);
    ConstructMask(&scene->speechWindow);
    ConstructKeyboard(&scene->keyboard);
    ConstructDisplayContainerB(&scene->lists[COMPANY_GROUP_LOBBY]);
    ConstructSwingSpriteList(&scene->lists[COMPANY_GROUP_ZOOM]);
    ConstructDisplayContainerB(&scene->lists[COMPANY_GROUP_JOBS]);
    ConstructDisplayContainerB(&scene->lists[COMPANY_GROUP_JOB_LIST]);
    ConstructDisplayContainerB(&scene->lists[COMPANY_GROUP_JOB_DETAIL]);
    ConstructDisplayContainerB(&scene->lists[COMPANY_GROUP_CLASS]);
    ConstructDisplayContainerB(&scene->lists[COMPANY_GROUP_LESSONS]);
    ConstructDisplayContainerB(&scene->lists[COMPANY_GROUP_LIST]);
    ConstructDisplayContainerB(&scene->lists[COMPANY_GROUP_8]);
    ConstructDisplayContainerB(&scene->lists[COMPANY_GROUP_STEPS]);
    ConstructDisplayContainerB(&scene->lists[COMPANY_GROUP_DOJO]);
    ConstructDisplayContainerB(&scene->lists[COMPANY_GROUP_PROBLEM]);
    ConstructDisplayContainerB(&scene->lists[COMPANY_GROUP_12]);
    ConstructDisplayContainerB(&scene->lists[COMPANY_GROUP_HINT]);
    CONSTRUCT_SPRITES(scene->lobbySprites);
    ConstructArrayElements(scene->zoomSprites, 2, sizeof(CompanySwingSprite), ConstructSwingSprite, DestructSwingSprite);
    CONSTRUCT_SPRITES(scene->jobSprites);
    CONSTRUCT_SPRITES(scene->jobListSprites);
    CONSTRUCT_SPRITES(scene->jobDetailSprites);
    CONSTRUCT_SPRITES(scene->classSprites);
    CONSTRUCT_SPRITES(scene->lessonSprites);
    CONSTRUCT_SPRITES(scene->listSprites);
    CONSTRUCT_SPRITES(scene->sprites19BC0);
    CONSTRUCT_SPRITES(scene->stepSprites);
    CONSTRUCT_SPRITES(scene->dojoSprites);
    CONSTRUCT_SPRITES(scene->problemSprites);
    CONSTRUCT_SPRITES(scene->sprites22A10);
    CONSTRUCT_SPRITES(scene->hintSprites);
    ConstructDisplayFade(&scene->fade);
    ConstructDisplayObjectB(&scene->widgets[0]);
    ConstructDisplayObjectB(&scene->widgets[1]);
    ConstructDisplayObjectB(&scene->widgets[2]);
    ConstructDisplayObjectB(&scene->widgets[3]);
    ConstructDisplayObjectB(&scene->widgets[4]);
    scene->spriteFiles.files[0] = 0;
    scene->spriteFiles.files[1] = 0;
    scene->spriteFiles.cells = 0;
    scene->spriteFiles.animations = 0;
    scene->lessonProgress[0] = GetLessonProgress(&gSaveManager, COMPANY_LESSON_GAMES, 0);
    scene->lessonProgress[1] = GetLessonProgress(&gSaveManager, COMPANY_LESSON_GAMES, 1);
    scene->lessonProgress[2] = GetLessonProgress(&gSaveManager, COMPANY_LESSON_GAMES, 2);
    scene->recordProgress = GetLessonProgress(&gSaveManager, COMPANY_LESSON_RECORDS, 0);
    scene->comicProgress = GetLessonProgress(&gSaveManager, COMPANY_LESSON_COMICS, 0);
    scene->stepsCleared = (signed char) (scene->lessonProgress[2] + (scene->lessonProgress[0] + scene->lessonProgress[1]));
    scene->unknown2B4A = 0;
    scene->notice = 0;
    scene->startState = 0;
    return scene;
}

/* The members' destruction, in reverse order of construction; shared by
 * the two destructors below. */
#define DESTROY_MEMBERS(scene) \
    scene->base.vtable = &vtable_CCompany_021ed46c; \
    scene->resourceVtable = &vtable_CCompany_021ed53c; \
    scene->base.control.vtable = &vtable_CCompany; \
    ReleaseCompanySceneResources(scene); \
    DestructSoundPlayer(scene->widgets[4].sound); \
    DestructMotion(scene->widgets[4].motion); \
    DestructSoundPlayer(scene->widgets[3].sound); \
    DestructMotion(scene->widgets[3].motion); \
    DestructSoundPlayer(scene->widgets[2].sound); \
    DestructMotion(scene->widgets[2].motion); \
    DestructSoundPlayer(scene->widgets[1].sound); \
    DestructMotion(scene->widgets[1].motion); \
    DestructSoundPlayer(scene->widgets[0].sound); \
    DestructMotion(scene->widgets[0].motion); \
    DestructSoundPlayer(scene->fade.sound); \
    DestructMotion(scene->fade.motion); \
    DESTROY_SPRITES(scene->hintSprites); \
    DESTROY_SPRITES(scene->sprites22A10); \
    DESTROY_SPRITES(scene->problemSprites); \
    DESTROY_SPRITES(scene->dojoSprites); \
    DESTROY_SPRITES(scene->stepSprites); \
    DESTROY_SPRITES(scene->sprites19BC0); \
    DESTROY_SPRITES(scene->listSprites); \
    DESTROY_SPRITES(scene->lessonSprites); \
    DESTROY_SPRITES(scene->classSprites); \
    DESTROY_SPRITES(scene->jobDetailSprites); \
    DESTROY_SPRITES(scene->jobListSprites); \
    DESTROY_SPRITES(scene->jobSprites); \
    DestroyArray(scene->zoomSprites, 2, sizeof(CompanySwingSprite), DestructSwingSprite); \
    DESTROY_SPRITES(scene->lobbySprites); \
    DestructDisplayContainer(&scene->lists[COMPANY_GROUP_HINT]); \
    DestructDisplayContainer(&scene->lists[COMPANY_GROUP_12]); \
    DestructDisplayContainer(&scene->lists[COMPANY_GROUP_PROBLEM]); \
    DestructDisplayContainer(&scene->lists[COMPANY_GROUP_DOJO]); \
    DestructDisplayContainer(&scene->lists[COMPANY_GROUP_STEPS]); \
    DestructDisplayContainer(&scene->lists[COMPANY_GROUP_8]); \
    DestructDisplayContainer(&scene->lists[COMPANY_GROUP_LIST]); \
    DestructDisplayContainer(&scene->lists[COMPANY_GROUP_LESSONS]); \
    DestructDisplayContainer(&scene->lists[COMPANY_GROUP_CLASS]); \
    DestructDisplayContainer(&scene->lists[COMPANY_GROUP_JOB_DETAIL]); \
    DestructDisplayContainer(&scene->lists[COMPANY_GROUP_JOB_LIST]); \
    DestructDisplayContainer(&scene->lists[COMPANY_GROUP_JOBS]); \
    DestructDisplayContainerBase(&scene->lists[COMPANY_GROUP_ZOOM]); \
    DestructDisplayContainer(&scene->lists[COMPANY_GROUP_LOBBY]); \
    DestructKeyboard(&scene->keyboard); \
    DestructMask(&scene->speechWindow); \
    DestructSavingWindow(scene->promptSprite); \
    DestructCompanyLabels(&scene->labels); \
    DestructPalette(scene->palettes[2]); \
    DestructPalette(scene->palettes[1]); \
    DestructPalette(scene->palettes[0]); \
    DestructImageBuffer(&scene->jobThumbnail); \
    DestructImageBuffer(&scene->jobThumbnails); \
    DestructTilemap(&scene->windowTilemap2); \
    DestructTilemap(&scene->windowTilemap1); \
    DESTROY_TILEMAPS(scene->tilemaps3074); \
    DESTROY_TILEMAPS(scene->resultTilemaps); \
    DESTROY_TILEMAPS(scene->hintTilemaps); \
    DESTROY_TILEMAPS(scene->tilemaps2E58); \
    DESTROY_TILEMAPS(scene->problemTilemaps); \
    DESTROY_TILEMAPS(scene->dojoTilemaps); \
    DESTROY_TILEMAPS(scene->stepTilemaps); \
    DESTROY_TILEMAPS(scene->lessonTilemaps); \
    DESTROY_TILEMAPS(scene->classTilemaps); \
    DESTROY_TILEMAPS(scene->jobTilemaps); \
    DESTROY_TILEMAPS(scene->lobbyTilemaps); \
    DestructSceneBase(scene, &target_021eba04)

/* Destroys the company scene: releases its resources
 * (ReleaseCompanySceneResources), then destroys the members and the base.
 * DestructCompanyLabels is the labels' destructor. */
void *DestructCompanyScene(CompanyScene *scene) {
    DESTROY_MEMBERS(scene);
    return scene;
}

/* The same, then frees the scene. */
void *DeletingDestructCompanyScene(CompanyScene *scene) {
    DESTROY_MEMBERS(scene);
    OperatorDelete_02002878(scene);
    return scene;
}
