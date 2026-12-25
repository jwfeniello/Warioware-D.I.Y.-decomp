#include "wwdiy/play_stage.h"
#include "wwdiy/scene.h"
#include "wwdiy/staff_roll.h"

typedef unsigned char u8;
typedef unsigned int u32;

/* The scene as the receiver of its callbacks: its control base, at 0x38. The
 * conversion to it tests for null. */
struct SceneHead {
  u8 pad[0x38];
};
struct SceneControlBase {
  u8 entry;
};
struct StaffRollScene : SceneHead, SceneControlBase {};
#define RECEIVER(roll) static_cast<SceneControlBase *>((StaffRollScene *)(roll))

/* The first virtual functions of the sprites; 4 sends one an event. */
struct SpriteVirtuals {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void onEvent(int event);
};

/* OAM attribute 2 of a sprite. */
struct SpriteAttributes {
  u16 character : 12, palette : 4;
};

extern "C" {
void FreeStaffRollResources(StaffRoll *);
void InitializeScenePromptControls(StaffRoll *);
void ResetScreenSettings(ScreenSettings *);
void ApplyDisplaySettings(ScreenSettings *);
void SetRomDirectory(void *path);
void LoadMessageBank(void *bank, int index);
int GetPaletteIndexForTarget(int target);
int LoadPaletteFile(PaletteBuffer *, void *path, int offset);
void LoadCharacterGraphicsFile(int target, void *path, int offset, int compressed);
void LoadObjCharFile(int target, void *path, int offset, int compressed);
void ResetBackgroundLayers(BgLayer *);
void SetTilemapFormatAndSize(BgLayer *, int, int);
void FillTilemapRange(BgLayer *, int);
void LoadScreenTilemap(void *map, void *path, int, int);
u32 LoadCellBankFile(void *cells, void *path, int offset);
u32 LoadAnimationBankFile(void *animations, void *path, int offset);
void AttachSpriteWidgetToVector(MenuList *, MenuSprite *, void *layout, int count, void *receiver,
                                int cells, int animations, int);
void AddDisplayChild(void *parent, void *child);
void SetControlVisibility(void *control, int visible);
void SetSpriteAnimationIndex(void *image, short animation);
void StartDisplayFade(SceneFade *, int, int frames, int, int);
u32 LoadFile(void *path, int flags);
void NNS_G2dFontInitAuto(void *font, u32 file);
void CopyWholeTilemap(BgLayer *, int, void *tilemap);
void SetSpriteAnimParams(MenuSprite *, int cells, int animations, int);
void SetupStaffSection(StaffRoll *);
void AdvanceStepSequence(StaffSequence *, int time);
void InitFallingSceneParticles(StaffRoll *);
void UpdateFallingSceneParticles(StaffRoll *);
void LoadScreenSoundGroup(void *sound, int group);
void PlayMusicOnce(void *sound, int music);

extern u8 str_Common_ov011[], str_OrderFont16_NFTR_ov011[], str_Menu_Staff[], str_StaffrollB_NCLR[],
    str_StaffrollO_NCLR[], str_StaffrollB_NCGR_P[], str_StaffCopyRightsB_NCGR_P[],
    str_StaffBoardB_NCGR[], str_StaffEarthB_NCGR[], str_StaffrollO_NCGR_P[], str_StaffTitle_NSCR[],
    str_StaffBoard_NSCR[], str_StaffEarth_NSCR[], str_Staffroll_NCER[], str_Staffroll_NANR[];
/* The layout tables of the scene's lists. */
extern u8 gStaffPauseButtonLayout[], gStaffTargetLayout[], gStaffDigitLayout[], gStaffStageLayout[],
    gStaffBoardObjectLayout[], gStaffPauseLayout[];
/* The backgrounds' files, by enum StaffColor: Staff{Black,Blue,Red}Off.NSCR and
 * ...On.NSCR. */
extern char *SetupStaffRoll_data_021e5b7c[], *SetupStaffRoll_data_021e5b88[];
extern u8 gMessageBank[];
extern SceneCallback gNoCallback;
}

/* A word of a screen's settings that wwdiy/scene.h does not name. */
#define SCREEN_WORD(screen, offset) (*(int *)((u8 *)&gScreens[screen] + (offset)))
#define LOAD_PALETTE(target, path) LoadPaletteFile(&PaletteFor(target), path, 0)

static inline PaletteBuffer &PaletteFor(int target) {
  return gPalettes[GetPaletteIndexForTarget(target)];
}

static inline void SetAnimation(MenuSprite *sprite, int animation) {
  SetSpriteAnimationIndex(sprite->image, animation);
}

static inline void SetPalette(MenuSprite *sprite, int palette) {
  ((SpriteAttributes *)&sprite->attributes)->palette = palette;
}

/* Builds the staff roll: loads the pictures, font and messages, attaches the
 * stage, creature, trail and caption sprites, hides those that come later and
 * starts the first section. */
extern "C" void SetupStaffRoll(StaffRoll *roll) {
  FreeStaffRollResources(roll);
  InitializeScenePromptControls(roll);
  SetRomDirectory(str_Common_ov011);
  roll->fontFile = (void *)LoadFile(str_OrderFont16_NFTR_ov011, 0);
  NNS_G2dFontInitAuto(roll->font, (u32)roll->fontFile);
  LoadMessageBank(gMessageBank, STAFF_MESSAGE_BANK);
  ResetScreenSettings(gScreens);
  gScreens[SCREEN_MAIN].bg0ScreenSize = 2;
  gScreens[SCREEN_SUB].bg0ScreenSize = 2;
  SCREEN_WORD(SCREEN_MAIN, 0x34) = 2;
  SCREEN_WORD(SCREEN_SUB, 0x34) = 2;
  gScreens[SCREEN_MAIN].bg0CharBase = 1;
  gScreens[SCREEN_MAIN].bg1CharBase = 2;
  gScreens[SCREEN_MAIN].bg2CharBase = 1;
  gScreens[SCREEN_SUB].bg0CharBase = 1;
  gScreens[SCREEN_SUB].bg1CharBase = 2;
  gScreens[SCREEN_SUB].bg2CharBase = 1;
  gScreens[SCREEN_SUB].bg3CharBase = 4;
  gScreens[SCREEN_MAIN].bgPriority[0] = 2;
  SCREEN_WORD(SCREEN_MAIN, 0x68) = 0;
  gScreens[SCREEN_MAIN].bgPriority[2] = 3;
  gScreens[SCREEN_SUB].bgPriority[0] = 2;
  SCREEN_WORD(SCREEN_SUB, 0x68) = 1;
  gScreens[SCREEN_SUB].bgPriority[2] = 3;
  SCREEN_WORD(SCREEN_SUB, 0x70) = 0;
  gScreens[SCREEN_MAIN].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_OBJ;
  gScreens[SCREEN_SUB].layers = SCREEN_LAYER_BG0 | 0x02 | SCREEN_LAYER_BG3 | SCREEN_LAYER_OBJ;
  ApplyDisplaySettings(gScreens);
  SetRomDirectory(str_Menu_Staff);

  LOAD_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, str_StaffrollB_NCLR);
  LOAD_PALETTE(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_StaffrollB_NCLR);
  LOAD_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, str_StaffrollO_NCLR);
  LOAD_PALETTE(GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, str_StaffrollO_NCLR);

  LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, str_StaffrollB_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 1, str_StaffCopyRightsB_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_StaffrollB_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1, str_StaffBoardB_NCGR, 0, 0);
  LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, str_StaffEarthB_NCGR, 0, 0);
  LoadObjCharFile(GRAPHICS_MAIN_ENGINE, str_StaffrollO_NCGR_P, 0, 1);
  LoadObjCharFile(GRAPHICS_SUB_ENGINE, str_StaffrollO_NCGR_P, 0, 1);

  for (int i = 0; i < STAFF_COLORS; i++) {
    LoadScreenTilemap(roll->boardOff[i], SetupStaffRoll_data_021e5b7c[i], 0, 0);
    LoadScreenTilemap(roll->boardOn[i], SetupStaffRoll_data_021e5b88[i], 0, 0);
  }

  ResetBackgroundLayers(gBgLayers);
  gBgLayers[0].visible = 1;
  gBgLayers[1].visible = 1;
  gBgLayers[2].visible = 1;
  gBgLayers[3].visible = 1;
  gBgLayers[4].visible = 1;
  gBgLayers[5].visible = 1;
  gBgLayers[6].visible = 1;
  gBgLayers[7].visible = 1;
  FillTilemapRange(&gMainBg1, 0);
  FillTilemapRange(&gMainBg2, 0);
  FillTilemapRange(&gMainBg3, 0);
  FillTilemapRange(&gSubBg0, 0);
  FillTilemapRange(&gSubBg1, 0);
  FillTilemapRange(&gSubBg2, 0);
  SetTilemapFormatAndSize(gBgLayers, 2, 0);
  SetTilemapFormatAndSize(&gSubBg0, 2, 0);
  SetTilemapFormatAndSize(&gMainBg2, 2, 0);
  SetTilemapFormatAndSize(&gSubBg2, 2, 0);
  CopyWholeTilemap(gBgLayers, 0, roll->boardOff);
  CopyWholeTilemap(&gSubBg0, 0, roll->boardOff);
  CopyWholeTilemap(&gMainBg2, 0, roll->boardOff[1]);
  CopyWholeTilemap(&gSubBg2, 0, roll->boardOff[1]);
  LoadScreenTilemap(&gMainBg1, str_StaffTitle_NSCR, 0, 0);
  LoadScreenTilemap(&gSubBg1, str_StaffBoard_NSCR, 0, 0);
  LoadScreenTilemap(&gSubBg3, str_StaffEarth_NSCR, 0, 0);

  roll->sprites.files[0] = (void *)LoadCellBankFile(&roll->sprites.cells, str_Staffroll_NCER, 0);
  roll->sprites.files[1] = (void *)LoadAnimationBankFile(&roll->sprites.animations, str_Staffroll_NANR, 0);

  AttachSpriteWidgetToVector(&roll->pauseButtonList, &roll->pauseButton, gStaffPauseButtonLayout, 1,
                             RECEIVER(roll), roll->sprites.cells, roll->sprites.animations, 0);
  AttachSpriteWidgetToVector(&roll->targetList, roll->targetSprites, gStaffTargetLayout,
                             STAFF_TARGET_SPRITES, RECEIVER(roll), roll->sprites.cells,
                             roll->sprites.animations, 0);
  AttachSpriteWidgetToVector(&roll->digitList, roll->digits, gStaffDigitLayout, STAFF_DIGITS,
                             RECEIVER(roll), roll->sprites.cells, roll->sprites.animations, 0);
  AttachSpriteWidgetToVector(&roll->stageList, roll->stageSprites, gStaffStageLayout, STAFF_STAGE_SPRITES,
                             RECEIVER(roll), roll->sprites.cells, roll->sprites.animations, 0);
  AttachSpriteWidgetToVector(&roll->boardObjectList, roll->boardObjects, gStaffBoardObjectLayout, 8,
                             RECEIVER(roll), roll->sprites.cells, roll->sprites.animations, 0);
  AttachSpriteWidgetToVector(&roll->pauseList, roll->pauseSprites, gStaffPauseLayout, STAFF_PAUSE_SPRITES,
                             RECEIVER(roll), roll->sprites.cells, roll->sprites.animations, 0);

  /* The sprites the effects use in turn, out of sight until then (burstSprites
   * follow the sparks). */
  for (int i = 0; i < STAFF_SPARKS + STAFF_PARTICLES; i++) {
    SetSpriteAnimParams(&roll->sparks[i], roll->sprites.cells, roll->sprites.animations, 0);
    SetAnimation(&roll->sparks[i], STAFF_ANIM_SPARK);
    roll->sparks[i].target = GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ;
    roll->sparks[i].x = -32;
    roll->sparks[i].y = -32;
    SetControlVisibility(&roll->sparks[i], 0);
    AddDisplayChild(&roll->effectList, &roll->sparks[i]);
  }
  for (int i = 0; i < STAFF_FALLERS; i++) {
    SetSpriteAnimParams(&roll->fallerSprites[i], roll->sprites.cells, roll->sprites.animations, 0);
    roll->fallerSprites[i].target = GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ;
    AddDisplayChild(&roll->fallerList, &roll->fallerSprites[i]);
  }
  for (int i = 0; i < STAFF_TRAILS; i++) {
    SetSpriteAnimParams(&roll->trailSprites[i], roll->sprites.cells, roll->sprites.animations, 0);
    roll->trailSprites[i].target = GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ;
    SetControlVisibility(&roll->trailSprites[i], 0);
    AddDisplayChild(&roll->trailList, &roll->trailSprites[i]);
  }
  AddDisplayChild(&roll->base.control, &roll->captions[0]);
  AddDisplayChild(&roll->base.control, &roll->captions[1]);
  AddDisplayChild(&roll->base.control, &roll->boardObjectList);
  AddDisplayChild(&roll->base.control, &roll->fallerList);
  AddDisplayChild(&roll->base.control, &roll->pauseButtonList);
  AddDisplayChild(&roll->base.control, &roll->targetList);
  AddDisplayChild(&roll->base.control, &roll->digitList);
  AddDisplayChild(&roll->base.control, &roll->effectList);
  AddDisplayChild(&roll->base.control, &roll->stageList);
  AddDisplayChild(&roll->base.control, &roll->trailList);
  AddDisplayChild(&roll->base.control, &roll->pauseList);
  AddDisplayChild(&roll->base.control, &roll->fade);

  roll->fade.receiver = RECEIVER(roll);
  roll->fade.flag21 = 1;

  for (int i = 0; i < STAFF_TARGETS; i++) {
    SetControlVisibility(&roll->targetSprites[STAFF_CREATURE(i)], 0);
    SetControlVisibility(&roll->targetSprites[STAFF_PLATE(i)], 0);
    SetControlVisibility(&roll->targetSprites[STAFF_NAME(i)], 0);
  }
  for (int i = 0; i < 8; i++)
    SetControlVisibility(&roll->boardObjects[i], 0);

  SetControlVisibility(&roll->captions[0], 0);
  SetControlVisibility(&roll->captions[1], 0);
  SetControlVisibility(&roll->stageSprites[STAFF_STAGE_BOARD], 1);
  ((SpriteVirtuals *)&roll->stageSprites[STAFF_STAGE_BOARD])->onEvent(0xa000);
  SetControlVisibility(&roll->stageSprites[STAFF_STAGE_BOARD_LEFT], 0);
  SetControlVisibility(&roll->stageSprites[STAFF_STAGE_BOARD_RIGHT], 0);
  SetControlVisibility(&roll->stageSprites[STAFF_STAGE_HANGER_SUB], 0);
  SetControlVisibility(&roll->stageSprites[STAFF_STAGE_HANGER_MAIN], 0);
  SetControlVisibility(&roll->stageSprites[STAFF_STAGE_HANGER_HIT_SUB], 0);
  SetControlVisibility(&roll->stageSprites[STAFF_STAGE_HANGER_HIT_MAIN], 0);
  SetControlVisibility(&roll->pauseList, 0);

  roll->paused = 0;
  roll->section = 0;
  SetupStaffSection(roll);
  roll->sequence.next = 0;
  AdvanceStepSequence(&roll->sequence, STAFF_FRAME_TIME(roll));
  InitFallingSceneParticles(roll);
  UpdateFallingSceneParticles(roll);

  roll->earthScroll = 0x30000;
  gScreens[SCREEN_SUB].bgScroll[3][1] = roll->earthScroll >> 12;
  LoadScreenSoundGroup(&gSound, 0x3f);
  PlayMusicOnce(&gSound, 0x242);
  StartDisplayFade(&roll->fade, 1, 0x10, 1, 1);
  roll->fade.done = gNoCallback;
  for (int i = 0; i < STAFF_TARGETS; i++)
    SetPalette(&roll->targetSprites[STAFF_NAME(i)], STAFF_NAME_PALETTE);
}
