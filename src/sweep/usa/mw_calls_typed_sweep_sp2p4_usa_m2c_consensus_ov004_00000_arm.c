/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructCompanyScene ov004_021dee3c_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructCompanyScene ov004_021df458_usa_m2c_consensus_sweep_sp2p4_byte
#define DeletingDestructCompanyScene ov004_021df8c4_usa_m2c_consensus_sweep_sp2p4_byte
#define DestructWidgetList_02012908 target_02012908
#define ConstructMenuControlBaseB target_0200feb4
#define DestroySoundHandle target_02005b70
#define DestroyMemberAt20 target_0200cd04
#define ConstructWidget_0200dcd0 target_0200dcd0
#define gSaveManager target_021a2d24
#define GetLessonProgress target_0202a4b4
#define DestructTilemap target_02008c44
#define DestructPaletteResource target_0200794c
#define ConstructPaletteResource target_02007930
#define ConstructTilemap target_02008c18
#define ConstructArrayElements target_020b5f70
#define DestroyArray target_020b6020
#define DestructWidget_02012898 target_02012898
#define DestructImageBuffer target_01ff81fc
#define DestructCompanyLabels target_021de560
#define DestructWidget_021df430 target_021df430
#define ConstructImageBuffer target_01ff81c4
#define ReleaseCompanySceneResources target_021e3f28
#define DestructWidgetList_02011b80 target_02011b80
#define DestructMenuWidget target_0203aa6c
#define DestroySceneObject target_02045da8
#define ConstructWithVtable_021df3fc target_021df3fc
#define DestructWidget_0203a420 target_0203a420
#define ConstructWidgetList_02011758 target_02011758
#define ConstructListControl target_02011f90
#define ConstructSceneBase target_02035084
#define DestructSceneBase target_0203553c
#define ConstructPromptSprite target_02039e10
#define ConstructKeyboard target_0203a888
#define ConstructMask target_02045d24
#define ConstructCompanyLabels target_021de4e0
#define ConstructSwingSprite target_021dec84
#define ConstructResourceHandle target_0200138c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/company.h"

void *DestructPaletteResource(void *);
void *ConstructWidget_0200dcd0(void *);
void *DestructWidgetList_02011b80(void *);
void *DestructWidgetList_02012908(void *);
void *DestructMenuWidget(void *);
void *DestroySceneObject(void *);
void *ConstructWithVtable_021df3fc(void *);
extern int target_021eba04;        /* passed to the base's constructor and destructor (probably a VTT) */
extern int target_021ed46c;        /* vtable of CompanyScene */
extern int target_021ed4cc;        /* vtable of its control (SceneBase.control) */
extern int target_021ed53c;        /* vtable of the second base at resourceVtable */
extern int gSaveManager;
int DestroySoundHandle(void *);
int DestroyMemberAt20(void *);
int DestructWidget_02012898(void *);
int DestructWidget_0203a420(void *);
unsigned char GetLessonProgress(void *save, int kind, int lesson);
void *DestructImageBuffer(void *);
void *DestructTilemap(void *);
void *ConstructMenuControlBaseB(void *);
void *ConstructWidgetList_02011758(void *);
void *ConstructListControl(void *);
void *ConstructSceneBase(void *, void *);
void *DestructSceneBase(void *, void *);
void *ConstructPromptSprite(void *);
void *ConstructKeyboard(void *);
void *ConstructMask(void *);
void *ConstructCompanyLabels(void *);
void *DestructCompanyLabels(void *);
void *ConstructSwingSprite(void *);
void *DestructWidget_021df430(void *);
void ConstructImageBuffer(void *);
void ConstructResourceHandle(void *);
void OperatorDelete_02002878(void *);
void ConstructPaletteResource(void *);
void ConstructTilemap(void *);
void ConstructArrayElements(void *, int, int, void *, void *);
void DestroyArray(void *, int, int, void *);
void ReleaseCompanySceneResources(void *);

#define SPRITE_SIZE sizeof(CompanySprite)
#define TILEMAP_SIZE sizeof(CompanyTilemap)
#define CONSTRUCT_TILEMAPS(array) \
    ConstructArrayElements((array), sizeof(array) / TILEMAP_SIZE, TILEMAP_SIZE, ConstructTilemap, DestructTilemap)
#define CONSTRUCT_SPRITES(array) \
    ConstructArrayElements((array), sizeof(array) / SPRITE_SIZE, SPRITE_SIZE, ConstructWidgetList_02011758, DestructWidget_02012898)
#define DESTROY_TILEMAPS(array) DestroyArray((array), sizeof(array) / TILEMAP_SIZE, TILEMAP_SIZE, DestructTilemap)
#define DESTROY_SPRITES(array) DestroyArray((array), sizeof(array) / SPRITE_SIZE, SPRITE_SIZE, DestructWidget_02012898)

/* Constructs the company scene: the second base (resourceVtable) first,
 * the scene base, the vtables, then every member in order. Reads the
 * lesson progress from the save: the three game lessons, their sum, and
 * the record and comic lessons (the kinds are SaveKind values). */
void *ConstructCompanyScene(CompanyScene *scene) {
    ConstructResourceHandle(&scene->resourceVtable);
    ConstructSceneBase(scene, &target_021eba04);
    scene->base.vtable = &target_021ed46c;
    scene->resourceVtable = &target_021ed53c;
    scene->base.control.vtable = &target_021ed4cc;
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
    ConstructPaletteResource(scene->palettes[0]);
    ConstructPaletteResource(scene->palettes[1]);
    ConstructPaletteResource(scene->palettes[2]);
    ConstructCompanyLabels(&scene->labels);
    ConstructPromptSprite(scene->promptSprite);
    ConstructMask(&scene->speechWindow);
    ConstructKeyboard(&scene->keyboard);
    ConstructMenuControlBaseB(&scene->lists[COMPANY_GROUP_LOBBY]);
    ConstructWithVtable_021df3fc(&scene->lists[COMPANY_GROUP_ZOOM]);
    ConstructMenuControlBaseB(&scene->lists[COMPANY_GROUP_JOBS]);
    ConstructMenuControlBaseB(&scene->lists[COMPANY_GROUP_JOB_LIST]);
    ConstructMenuControlBaseB(&scene->lists[COMPANY_GROUP_JOB_DETAIL]);
    ConstructMenuControlBaseB(&scene->lists[COMPANY_GROUP_CLASS]);
    ConstructMenuControlBaseB(&scene->lists[COMPANY_GROUP_LESSONS]);
    ConstructMenuControlBaseB(&scene->lists[COMPANY_GROUP_LIST]);
    ConstructMenuControlBaseB(&scene->lists[COMPANY_GROUP_8]);
    ConstructMenuControlBaseB(&scene->lists[COMPANY_GROUP_STEPS]);
    ConstructMenuControlBaseB(&scene->lists[COMPANY_GROUP_DOJO]);
    ConstructMenuControlBaseB(&scene->lists[COMPANY_GROUP_PROBLEM]);
    ConstructMenuControlBaseB(&scene->lists[COMPANY_GROUP_12]);
    ConstructMenuControlBaseB(&scene->lists[COMPANY_GROUP_HINT]);
    CONSTRUCT_SPRITES(scene->lobbySprites);
    ConstructArrayElements(scene->zoomSprites, 2, sizeof(CompanySwingSprite), ConstructSwingSprite, DestructWidget_021df430);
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
    ConstructListControl(&scene->fade);
    ConstructWidget_0200dcd0(&scene->widgets[0]);
    ConstructWidget_0200dcd0(&scene->widgets[1]);
    ConstructWidget_0200dcd0(&scene->widgets[2]);
    ConstructWidget_0200dcd0(&scene->widgets[3]);
    ConstructWidget_0200dcd0(&scene->widgets[4]);
    scene->spriteFiles.files[0] = 0;
    scene->spriteFiles.files[1] = 0;
    scene->spriteFiles.palette = 0;
    scene->spriteFiles.characters = 0;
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
    scene->base.vtable = &target_021ed46c; \
    scene->resourceVtable = &target_021ed53c; \
    scene->base.control.vtable = &target_021ed4cc; \
    ReleaseCompanySceneResources(scene); \
    DestroySoundHandle(scene->widgets[4].sound); \
    DestroyMemberAt20(scene->widgets[4].motion); \
    DestroySoundHandle(scene->widgets[3].sound); \
    DestroyMemberAt20(scene->widgets[3].motion); \
    DestroySoundHandle(scene->widgets[2].sound); \
    DestroyMemberAt20(scene->widgets[2].motion); \
    DestroySoundHandle(scene->widgets[1].sound); \
    DestroyMemberAt20(scene->widgets[1].motion); \
    DestroySoundHandle(scene->widgets[0].sound); \
    DestroyMemberAt20(scene->widgets[0].motion); \
    DestroySoundHandle(scene->fade.sound); \
    DestroyMemberAt20(scene->fade.motion); \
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
    DestroyArray(scene->zoomSprites, 2, sizeof(CompanySwingSprite), DestructWidget_021df430); \
    DESTROY_SPRITES(scene->lobbySprites); \
    DestructWidgetList_02012908(&scene->lists[COMPANY_GROUP_HINT]); \
    DestructWidgetList_02012908(&scene->lists[COMPANY_GROUP_12]); \
    DestructWidgetList_02012908(&scene->lists[COMPANY_GROUP_PROBLEM]); \
    DestructWidgetList_02012908(&scene->lists[COMPANY_GROUP_DOJO]); \
    DestructWidgetList_02012908(&scene->lists[COMPANY_GROUP_STEPS]); \
    DestructWidgetList_02012908(&scene->lists[COMPANY_GROUP_8]); \
    DestructWidgetList_02012908(&scene->lists[COMPANY_GROUP_LIST]); \
    DestructWidgetList_02012908(&scene->lists[COMPANY_GROUP_LESSONS]); \
    DestructWidgetList_02012908(&scene->lists[COMPANY_GROUP_CLASS]); \
    DestructWidgetList_02012908(&scene->lists[COMPANY_GROUP_JOB_DETAIL]); \
    DestructWidgetList_02012908(&scene->lists[COMPANY_GROUP_JOB_LIST]); \
    DestructWidgetList_02012908(&scene->lists[COMPANY_GROUP_JOBS]); \
    DestructWidgetList_02011b80(&scene->lists[COMPANY_GROUP_ZOOM]); \
    DestructWidgetList_02012908(&scene->lists[COMPANY_GROUP_LOBBY]); \
    DestructMenuWidget(&scene->keyboard); \
    DestroySceneObject(&scene->speechWindow); \
    DestructWidget_0203a420(scene->promptSprite); \
    DestructCompanyLabels(&scene->labels); \
    DestructPaletteResource(scene->palettes[2]); \
    DestructPaletteResource(scene->palettes[1]); \
    DestructPaletteResource(scene->palettes[0]); \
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
