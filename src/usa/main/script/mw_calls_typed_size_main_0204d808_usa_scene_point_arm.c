/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadEventScene main_0204d808_usa_scene_point
#define SetEventObjectSprites target_0204f4ac
#define ClearVramTile target_020085c0
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
#define FillTilemapRange target_02008e20
#define AddDisplayChild target_02010eb0
#define LoadScreenTilemap target_02009380
#define gEventStageFiles target_020b86a8
#define str_EventB_NCGR_P_020c2d08 target_020c2d08
#define SetRomDirectory target_0200136c
#define LoadPaletteFileForTarget target_02007f08
#define LoadCharacterGraphicsFile target_020088e0
#define StartEventScript target_0204ed34
#define gEventSpriteLayouts target_020b8718
#define str_Menu_EP target_020c2ce8
#define str_EventB_NCLR target_020c2cf0
#define str_EventO_NCLR target_020c2cfc
#define str_EventO_NCGR_P target_020c2d18
#define str_Event_NCER target_020c2d28
#define str_Event_NANR target_020c2d34
#define str_Menu_Misc_020c2d40 target_020c2d40
#define str_MBaseWindow1_NSCR target_020c2d4c
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define ResetBackgroundLayers target_02009b20
#define LoadObjCharFile target_0200aff0
#define SetControlVisibility target_0200ea20
#define AttachSpriteWidgetToVector target_020114b0
#define SetWidgetListVisibility target_020116a4
#define SetSpriteAnimParams target_020118bc
#define InitializeScenePromptControls target_02035678
#define UnloadEventScene target_0204e794
#define gPalettes target_021a0a6c
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
#include "wwdiy/event_script.h"

/* The scene's layers: both screens show BG0, BG1 and the sprites, the main
 * screen BG3 too. */
#define LAYER_BG1 0x02
#define MAIN_LAYERS (SCREEN_LAYER_BG0 | LAYER_BG1 | SCREEN_LAYER_BG3 | SCREEN_LAYER_OBJ)
#define SUB_LAYERS (SCREEN_LAYER_BG0 | LAYER_BG1 | SCREEN_LAYER_OBJ)

extern int gEventStageFiles[];      /* the stage's tilemap files: EventB, Event01, EventT (.NSCR) */
extern SceneCallback gEventSceneCallbacks[];
extern const MenuLayout gEventSpriteLayouts[]; /* the layouts of the 100 pictures */
/* Folder and file names: Menu/EP, EventB.NCLR, EventO.NCLR, EventB.NCGR.P,
 * EventO.NCGR.P, Event.NCER, Event.NANR, Menu/Misc, MBaseWindow1.NSCR. */
extern int str_Menu_EP, str_EventB_NCLR, str_EventO_NCLR, str_EventB_NCGR_P_020c2d08, str_EventO_NCGR_P;
extern int str_Event_NCER, str_Event_NANR, str_Menu_Misc_020c2d40, str_MBaseWindow1_NSCR;

int LoadCellBankFile(void *, void *, int);
int LoadAnimationBankFile(void *, void *, int);
void SetRomDirectory(void *);
void ResetScreenSettings(void *);
void ApplyDisplaySettings(void *);
void LoadPaletteFileForTarget(void *, int, void *, int);
void ClearVramTile(int, int);
void LoadCharacterGraphicsFile(int, void *, int, int);
void FillTilemapRange(BgLayer *, unsigned short);
void LoadScreenTilemap(BgLayer *, int, int, int);
void ResetBackgroundLayers(void *);
void LoadObjCharFile(int, void *, int, int);
void SetControlVisibility(void *, int);
void AddDisplayChild(void *, void *);
void AttachSpriteWidgetToVector(void *, void *, const void *, int, void *, int, int, int);
void SetWidgetListVisibility(void *, int);
void SetSpriteAnimParams(void *, int, int, int);
void InitializeScenePromptControls(EventScene *);
void UnloadEventScene(EventScene *);
void StartEventScript(EventScene *);
void SetEventObjectSprites(EventObject *, signed char, MenuSprite *, MenuSprite *, MenuSprite *);

/* Loads the tutorial stage (CEvent): both screens' layers, the Event
 * graphics, the empty stage, the 100 sprites and which of them make up each
 * of the 91 objects the speech shows, moves and hides; then the scene's
 * list gets the sprites, the prompt window, the saving sprite, the balloon,
 * the mask and the fade, and StartEventScript starts the script.
 * Object i has one picture sprite; only 0-2 (the two actors and the music
 * of the first lesson) also have a second one, and 0-5 and 12-16 have an
 * effect, the last five no picture.
 *
 * The three tests of `scene` are the compiler's null checks of the
 * conversion to the control base class; the copy of the callback goes
 * through a volatile pair to keep the retail order of the loads. */
void LoadEventScene(EventScene *scene) {
    EventScene *listReceiver;
    EventScene *receiver;
    EventScene *savingReceiver;
    EventScene *fadeReceiver;

    UnloadEventScene(scene);
    InitializeScenePromptControls(scene);
    ResetScreenSettings(gScreens);
    *(int *)&gScreens[SCREEN_SUB].pad0[8] = 0;
    gScreens[SCREEN_SUB].layers = SUB_LAYERS;
    gScreens[SCREEN_SUB].unknown64 = 3;
    *(int *)gScreens[SCREEN_SUB].pad68 = 2;
    *(int *)&gScreens[SCREEN_MAIN].pad0[4] = 0;
    gScreens[SCREEN_MAIN].layers = MAIN_LAYERS;
    gScreens[SCREEN_MAIN].bg1CharBase = 3;
    ApplyDisplaySettings(gScreens);
    SetRomDirectory(&str_Menu_EP);
    LoadPaletteFileForTarget(gPalettes, GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_BG, &str_EventB_NCLR, 0);
    LoadPaletteFileForTarget(gPalettes, GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, &str_EventO_NCLR, 0);
    LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_BG, &str_EventB_NCGR_P_020c2d08, 0, 1);
    LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1, &str_EventB_NCGR_P_020c2d08, 0, 1);
    LoadObjCharFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE, &str_EventO_NCGR_P, 0, 1);
    ResetBackgroundLayers(gBgLayers);
    gBgLayers[0].visible = 1;
    gBgLayers[1].visible = 1;
    gBgLayers[2].visible = 1;
    gBgLayers[3].visible = 1;
    gBgLayers[4].visible = 1;
    gBgLayers[5].visible = 1;
    FillTilemapRange(gBgLayers, 0);
    FillTilemapRange(&gMainBg1, 0);
    FillTilemapRange(&gMainBg2, 0);
    FillTilemapRange(&gMainBg3, 0);
    FillTilemapRange(&gSubBg0, 0);
    FillTilemapRange(&gSubBg1, 0);
    LoadScreenTilemap(gBgLayers, gEventStageFiles[0], 0, 0);
    LoadScreenTilemap(&gSubBg0, gEventStageFiles[2], 0, 0);
    scene->spriteSet.files[0] = (void *)LoadCellBankFile(&scene->spriteSet.cells, &str_Event_NCER, 0);
    scene->spriteSet.files[1] = (void *)LoadAnimationBankFile(&scene->spriteSet.animations, &str_Event_NANR, 0);
    SetRomDirectory(&str_Menu_Misc_020c2d40);
    LoadScreenTilemap(&scene->promptFrame, (int)&str_MBaseWindow1_NSCR, 0, 0);
    ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, 0);
    ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 1, 0);
    ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2, 0);
    ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3, 0);
    ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, 0);
    ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1, 0);
    ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2, 0);
    ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, 0);
    ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, 1);
    volatile struct { int function; int adjust; } step;
    int function = gEventSceneCallbacks[EVENT_CB_STEP_SCRIPT].function;
    int adjust = gEventSceneCallbacks[EVENT_CB_STEP_SCRIPT].adjust - SCENE_CALLBACK_ADJUST;
    listReceiver = scene;
    step.function = function;
    step.adjust = adjust;
    scene->base.control.step.function = function;
    scene->base.control.step.adjust = adjust;
    if (scene != 0) {
        listReceiver = (EventScene *)&scene->base.control;
    }
    AttachSpriteWidgetToVector(&scene->spriteList, scene->sprites, gEventSpriteLayouts, EVENT_SPRITES, listReceiver,
                               scene->spriteSet.cells, scene->spriteSet.animations, 0);
    receiver = scene;
    if (scene != 0) {
        receiver = (EventScene *)&scene->base.control;
    }
    scene->spriteList.receiver = receiver;
    SetWidgetListVisibility(&scene->spriteList, 0);
    SetEventObjectSprites(&scene->objects[0], 0, &scene->sprites[0], &scene->sprites[3], &scene->sprites[17]);
    SetEventObjectSprites(&scene->objects[1], 1, &scene->sprites[1], &scene->sprites[4], &scene->sprites[18]);
    SetEventObjectSprites(&scene->objects[2], 2, &scene->sprites[2], &scene->sprites[5], &scene->sprites[19]);
    SetEventObjectSprites(&scene->objects[3], 3, 0, &scene->sprites[6], &scene->sprites[20]);
    SetEventObjectSprites(&scene->objects[4], 4, 0, &scene->sprites[7], &scene->sprites[8]);
    SetEventObjectSprites(&scene->objects[5], 5, 0, &scene->sprites[9], &scene->sprites[10]);
    SetEventObjectSprites(&scene->objects[6], 6, 0, &scene->sprites[11], 0);
    SetEventObjectSprites(&scene->objects[7], 7, 0, &scene->sprites[12], 0);
    SetEventObjectSprites(&scene->objects[8], 8, 0, &scene->sprites[13], 0);
    SetEventObjectSprites(&scene->objects[9], 9, 0, &scene->sprites[14], 0);
    SetEventObjectSprites(&scene->objects[10], 10, 0, &scene->sprites[15], 0);
    SetEventObjectSprites(&scene->objects[11], 11, 0, &scene->sprites[16], 0);
    SetEventObjectSprites(&scene->objects[12], 12, 0, 0, &scene->sprites[21]);
    SetEventObjectSprites(&scene->objects[13], 13, 0, 0, &scene->sprites[22]);
    SetEventObjectSprites(&scene->objects[14], 14, 0, 0, &scene->sprites[23]);
    SetEventObjectSprites(&scene->objects[15], 15, 0, 0, &scene->sprites[24]);
    SetEventObjectSprites(&scene->objects[16], 16, 0, 0, &scene->sprites[25]);
    SetEventObjectSprites(&scene->objects[17], 17, 0, &scene->sprites[26], 0);
    SetEventObjectSprites(&scene->objects[18], 18, 0, &scene->sprites[27], 0);
    SetEventObjectSprites(&scene->objects[19], 19, 0, &scene->sprites[28], 0);
    SetEventObjectSprites(&scene->objects[20], 20, 0, &scene->sprites[29], 0);
    SetEventObjectSprites(&scene->objects[21], 21, 0, &scene->sprites[30], 0);
    SetEventObjectSprites(&scene->objects[22], 22, 0, &scene->sprites[31], 0);
    SetEventObjectSprites(&scene->objects[23], 23, 0, &scene->sprites[32], 0);
    SetEventObjectSprites(&scene->objects[24], 24, 0, &scene->sprites[33], 0);
    SetEventObjectSprites(&scene->objects[25], 25, 0, &scene->sprites[34], 0);
    SetEventObjectSprites(&scene->objects[26], 26, 0, &scene->sprites[35], 0);
    SetEventObjectSprites(&scene->objects[27], 27, 0, &scene->sprites[36], 0);
    SetEventObjectSprites(&scene->objects[28], 28, 0, &scene->sprites[37], 0);
    SetEventObjectSprites(&scene->objects[29], 29, 0, &scene->sprites[38], 0);
    SetEventObjectSprites(&scene->objects[30], 30, 0, &scene->sprites[39], 0);
    SetEventObjectSprites(&scene->objects[31], 31, 0, &scene->sprites[40], 0);
    SetEventObjectSprites(&scene->objects[32], 32, 0, &scene->sprites[41], 0);
    SetEventObjectSprites(&scene->objects[33], 33, 0, &scene->sprites[42], 0);
    SetEventObjectSprites(&scene->objects[34], 34, 0, &scene->sprites[43], 0);
    SetEventObjectSprites(&scene->objects[35], 35, 0, &scene->sprites[44], 0);
    SetEventObjectSprites(&scene->objects[36], 36, 0, &scene->sprites[45], 0);
    SetEventObjectSprites(&scene->objects[37], 37, 0, &scene->sprites[46], 0);
    SetEventObjectSprites(&scene->objects[38], 38, 0, &scene->sprites[47], 0);
    SetEventObjectSprites(&scene->objects[39], 39, 0, &scene->sprites[48], 0);
    SetEventObjectSprites(&scene->objects[40], 40, 0, &scene->sprites[49], 0);
    SetEventObjectSprites(&scene->objects[41], 41, 0, &scene->sprites[50], 0);
    SetEventObjectSprites(&scene->objects[42], 42, 0, &scene->sprites[51], 0);
    SetEventObjectSprites(&scene->objects[43], 43, 0, &scene->sprites[52], 0);
    SetEventObjectSprites(&scene->objects[44], 44, 0, &scene->sprites[53], 0);
    SetEventObjectSprites(&scene->objects[45], 45, 0, &scene->sprites[54], 0);
    SetEventObjectSprites(&scene->objects[46], 46, 0, &scene->sprites[55], 0);
    SetEventObjectSprites(&scene->objects[47], 47, 0, &scene->sprites[56], 0);
    SetEventObjectSprites(&scene->objects[48], 48, 0, &scene->sprites[57], 0);
    SetEventObjectSprites(&scene->objects[49], 49, 0, &scene->sprites[58], 0);
    SetEventObjectSprites(&scene->objects[50], 50, 0, &scene->sprites[59], 0);
    SetEventObjectSprites(&scene->objects[51], 51, 0, &scene->sprites[60], 0);
    SetEventObjectSprites(&scene->objects[52], 52, 0, &scene->sprites[61], 0);
    SetEventObjectSprites(&scene->objects[53], 53, 0, &scene->sprites[62], 0);
    SetEventObjectSprites(&scene->objects[54], 54, 0, &scene->sprites[63], 0);
    SetEventObjectSprites(&scene->objects[55], 55, 0, &scene->sprites[64], 0);
    SetEventObjectSprites(&scene->objects[56], 56, 0, &scene->sprites[65], 0);
    SetEventObjectSprites(&scene->objects[57], 57, 0, &scene->sprites[66], 0);
    SetEventObjectSprites(&scene->objects[58], 58, 0, &scene->sprites[67], 0);
    SetEventObjectSprites(&scene->objects[59], 59, 0, &scene->sprites[68], 0);
    SetEventObjectSprites(&scene->objects[60], 60, 0, &scene->sprites[69], 0);
    SetEventObjectSprites(&scene->objects[61], 61, 0, &scene->sprites[70], 0);
    SetEventObjectSprites(&scene->objects[62], 62, 0, &scene->sprites[71], 0);
    SetEventObjectSprites(&scene->objects[63], 63, 0, &scene->sprites[72], 0);
    SetEventObjectSprites(&scene->objects[64], 64, 0, &scene->sprites[73], 0);
    SetEventObjectSprites(&scene->objects[65], 65, 0, &scene->sprites[74], 0);
    SetEventObjectSprites(&scene->objects[66], 66, 0, &scene->sprites[75], 0);
    SetEventObjectSprites(&scene->objects[67], 67, 0, &scene->sprites[76], 0);
    SetEventObjectSprites(&scene->objects[68], 68, 0, &scene->sprites[77], 0);
    SetEventObjectSprites(&scene->objects[69], 69, 0, &scene->sprites[78], 0);
    SetEventObjectSprites(&scene->objects[70], 70, 0, &scene->sprites[79], 0);
    SetEventObjectSprites(&scene->objects[71], 71, 0, &scene->sprites[80], 0);
    SetEventObjectSprites(&scene->objects[72], 72, 0, &scene->sprites[81], 0);
    SetEventObjectSprites(&scene->objects[73], 73, 0, &scene->sprites[82], 0);
    SetEventObjectSprites(&scene->objects[74], 74, 0, &scene->sprites[83], 0);
    SetEventObjectSprites(&scene->objects[75], 75, 0, &scene->sprites[84], 0);
    SetEventObjectSprites(&scene->objects[76], 76, 0, &scene->sprites[85], 0);
    SetEventObjectSprites(&scene->objects[77], 77, 0, &scene->sprites[86], 0);
    SetEventObjectSprites(&scene->objects[78], 78, 0, &scene->sprites[87], 0);
    SetEventObjectSprites(&scene->objects[79], 79, 0, &scene->sprites[88], 0);
    SetEventObjectSprites(&scene->objects[80], 80, 0, &scene->sprites[89], 0);
    SetEventObjectSprites(&scene->objects[81], 81, 0, &scene->sprites[90], 0);
    SetEventObjectSprites(&scene->objects[82], 82, 0, &scene->sprites[91], 0);
    SetEventObjectSprites(&scene->objects[83], 83, 0, &scene->sprites[92], 0);
    SetEventObjectSprites(&scene->objects[84], 84, 0, &scene->sprites[93], 0);
    SetEventObjectSprites(&scene->objects[85], 85, 0, &scene->sprites[94], 0);
    SetEventObjectSprites(&scene->objects[86], 86, 0, &scene->sprites[95], 0);
    SetEventObjectSprites(&scene->objects[87], 87, 0, &scene->sprites[96], 0);
    SetEventObjectSprites(&scene->objects[88], 88, 0, &scene->sprites[97], 0);
    SetEventObjectSprites(&scene->objects[89], 89, 0, &scene->sprites[98], 0);
    SetEventObjectSprites(&scene->objects[90], 90, 0, &scene->sprites[99], 0);
    SetSpriteAnimParams(&scene->savingSprite, scene->spriteSet.cells, scene->spriteSet.animations, 0);
    scene->savingSprite.sprite.x = 128;
    scene->savingSprite.sprite.y = 116;
    savingReceiver = scene;
    if (scene != 0) {
        savingReceiver = (EventScene *)&scene->base.control;
    }
    scene->savingSprite.sprite.receiver = savingReceiver;
    SetControlVisibility(&scene->savingSprite, 0);
    fadeReceiver = scene;
    if (scene != 0) {
        fadeReceiver = (EventScene *)&scene->base.control;
    }
    scene->fade.receiver = fadeReceiver;
    scene->fade.flag21 = 1;
    AddDisplayChild(&scene->base.control, &scene->spriteList);
    AddDisplayChild(&scene->base.control, &scene->base.promptList);
    AddDisplayChild(&scene->base.control, &scene->savingSprite);
    AddDisplayChild(&scene->base.control, scene->base.panel);
    AddDisplayChild(&scene->base.control, &scene->mask);
    AddDisplayChild(&scene->base.control, &scene->fade);
    StartEventScript(scene);
}
