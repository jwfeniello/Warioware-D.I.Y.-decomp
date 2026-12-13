/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCompanyRoomGraphics ov004_021dff88_usa_LoadMenuBackgroundAssets
#define LoadCharacterGraphicsFile target_020088e0
#define LoadTileResourceAt target_02008fac
#define LoadSceneResourceDefault target_02007a58
#define GetSpriteShapeSizeIndex target_02007eb0
#define CheckFileExistsWhenIdle target_0200604c
#define StartScreenFadeOnce target_02005f30
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetMessageWindowText target_02043ae4
#define AllocateTileBuffer target_02008d08
#define ReloadBackgroundPalettes target_02009b8c
#define LoadBackgroundGraphicsFromHeader target_02008154
#define CopyTilemapRectangle target_0200906c
#define CallLoadCanvasTextScreen target_02043688
#define OpenMessageWindow target_02043aa0
#define DrawLobbyDoors target_021e42a4
#define gSaveManager target_021a2d24
#define LoadCanvasCharFileWithFormat target_01ff8540
#define LoadTwoResources target_0200136c
#define SetSceneLayerParams target_02008ddc
#define CopyTilemap target_02008fe0
#define ResetBackgroundLayers target_02009b20
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef unsigned u32;
typedef unsigned short u16;
#include "wwdiy/company.h"
extern "C" {
extern u8 target_020ca010[];
extern u8 gMessageBank[];
extern u8 gSaveManager[];
extern u8 target_021f0db8[]; /* Menu/Company: the folder of the files below */
extern u8 target_021f0dc8[]; /* CompanyBHomeT.NCLR */
extern u8 target_021f0ddc[]; /* CompanyBHomeB.NCLR */
extern u8 target_021f0df0[]; /* CompanyBHomeT.NCGR.P */
extern u8 target_021f0e08[]; /* CompanyBHomeBEntrance1.NCGR.P */
extern u8 target_021f0e28[]; /* CompanyBHomeBEntrance0.NCGR.P */
extern u8 target_021f0e48[]; /* CompanyBTutT.NCLR */
extern u8 target_021f0e5c[]; /* CompanyBTutB.NCLR */
extern u8 target_021f0e70[]; /* CompanyBTutT.NCGR.P */
extern u8 target_021f0e84[]; /* CompanyBTutB.NCGR.P */
extern u8 target_021f0e98[]; /* CompanyBBeitT.NCLR */
extern u8 target_021f0eac[]; /* CompanyBBeitB.NCLR */
extern u8 target_021f0ec0[]; /* CompanyBBeitT.NCGR.P */
extern u8 target_021f0ed8[]; /* CompanyBBeitB.NCGR.P */
extern u8 target_021f0ef0[]; /* CompanyBBeitTImg.NCGR.P */
extern u8 target_021f0f08[]; /* CompanyBDojoT.NCLR */
extern u8 target_021f0f1c[]; /* CompanyBDojoB.NCLR */
extern u8 target_021f0f30[]; /* CompanyBDojoTBack.NCGR.P */
extern u8 target_021f0f4c[]; /* CompanyBDojoT.NCGR.P */
extern u8 target_021f0f64[]; /* CompanyBDojoB.NCGR.P */
extern u8 target_021f0f7c[]; /* CompanyBDojoBStart.NCGR.P */
extern u8 target_021f0f98[]; /* CompanyBDojoTHint.NCGR.P */
extern u8 target_021f0fb4[]; /* CompanyBDojoBResult0.NCGR.P */
extern u8 target_021f0fd0[]; /* CompanyBDojoBJudge.NCGR.P */
extern u8 *target_021ed2d8[];  /* room 9 characters, per technique */
extern u8 *target_021ed358[];  /* room 9 palette, per technique */
extern u8 gCompanyDoor, gCompanyLesson;
extern short gCompanyEntry;
int GetSpriteShapeSizeIndex(int);
u8 *GetMessageString(u8 *, int);
void LoadCanvasCharFileWithFormat(CanvasSurface *, u8 *, int, int);
void LoadTwoResources(u8 *);
void StartScreenFadeOnce(u8 *, int);
void CheckFileExistsWhenIdle(u8 *, int);
void LoadSceneResourceDefault(void *, u8 *, int);
void LoadBackgroundGraphicsFromHeader(int);
void LoadCharacterGraphicsFile(int, u8 *, int, int);
void AllocateTileBuffer(BgLayer *, int);
void SetSceneLayerParams(BgLayer *, int, int);
void LoadTileResourceAt(BgLayer *, int, CompanyTilemap *);
void CopyTilemap(BgLayer *, int, int, CompanyTilemap *);
void CopyTilemapRectangle(BgLayer *, int, int, int, int, CompanyTilemap *, int, int);
void ResetBackgroundLayers(BgLayer *);
u8 *ReloadBackgroundPalettes(BgLayer *);
void CallLoadCanvasTextScreen(void *);
void OpenMessageWindow(void *, int);
void SetMessageWindowText(void *, u8 *);
void DrawLobbyDoors(CompanyScene *, int);
}

/* SaveRecord.progressFlags[7] (0x2B23): picks the lobby's entrance
 * graphics (CompanyBHomeBEntrance1 when set, Entrance0 otherwise) and
 * whether DrawLobbyDoors draws the third door. */
#define SAVE_ENTRANCE_FLAG 0x2B23
/* The "new lesson/step" messages. */
#define MESSAGE_SELECT_LESSON COMPANY_MESSAGE(0x188)
#define MESSAGE_NEW_LESSON COMPANY_MESSAGE(0x189)
#define MESSAGE_SELECT_STEP COMPANY_MESSAGE(0x195)
#define MESSAGE_NEW_STEP COMPANY_MESSAGE(0x196)
#define STEP_LIST_ROWS 6           /* list rows drawn, from stepTilemaps[2] */

/* Loads the graphics of `room` (enum CompanyRoom) from Menu/Company: the
 * palettes and characters of both screens, which BGs are shown, the
 * room's tilemaps, and for some rooms the message window's text ("new
 * lesson" or "new step" while one is left) or sprite priorities; then
 * starts the room's music (CheckFileExistsWhenIdle, probably) and screen
 * fade. */
extern "C" void LoadCompanyRoomGraphics(CompanyScene *s, int room) {
  PaletteBuffer *palettes = gPalettes;
  BgLayer *layers = gBgLayers;
  u8 *state = gSaveManager;
  s32 pageIndex;
  s32 row;
  u32 rowHeight;

  LoadBackgroundGraphicsFromHeader(0x14);
  LoadBackgroundGraphicsFromHeader(0x24);
  ResetBackgroundLayers(&layers[0]);
  ReloadBackgroundPalettes(&layers[0]);
  LoadTwoResources(target_021f0db8);
  switch (room) {
  case COMPANY_ROOM_LOBBY:
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x24)], target_021f0dc8,
                    0);
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x14)], target_021f0ddc,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0df0, 0, 1);
    if (state[SAVE_ENTRANCE_FLAG] != 0) {
      LoadCharacterGraphicsFile(0x17, target_021f0e08, 0, 1);
    } else {
      LoadCharacterGraphicsFile(0x17, target_021f0e28, 0, 1);
    }
    SetSceneLayerParams(&layers[3], 1, 1);
    ReloadBackgroundPalettes(&layers[0]);
    layers[6].visible = 1;
    layers[4].visible = 1;
    layers[3].visible = 1;
    LoadTileResourceAt(&layers[4], 0, &s->lobbyTilemaps[0]);
    if (state[SAVE_ENTRANCE_FLAG] != 0) {
      LoadTileResourceAt(&layers[3], 0, &s->lobbyTilemaps[2]);
    } else {
      LoadTileResourceAt(&layers[3], 0, &s->lobbyTilemaps[1]);
    }
    DrawLobbyDoors(s, gCompanyDoor);
    CheckFileExistsWhenIdle(target_020ca010, 0xD);
    StartScreenFadeOnce(target_020ca010, 0x152);
    return;
  case COMPANY_ROOM_CLASS:
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x24)], target_021f0e48,
                    0);
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x14)], target_021f0e5c,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0e70, 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0e84, 0, 1);
    LoadCharacterGraphicsFile(0x15, target_021f0e84, 0, 1);
    layers[6].visible = 1;
    layers[4].visible = 1;
    layers[0].visible = 1;
    layers[1].visible = 1;
    LoadTileResourceAt(&layers[4], 0, &s->classTilemaps[0]);
    LoadTileResourceAt(&layers[0], 0, &s->classTilemaps[1]);
    CheckFileExistsWhenIdle(target_020ca010, 0xE);
    StartScreenFadeOnce(target_020ca010, 0x153);
    return;
  case COMPANY_ROOM_LESSONS:
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x24)], target_021f0e48,
                    0);
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x14)], target_021f0e5c,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0e70, 0, 1);
    LoadCharacterGraphicsFile(0x25, target_021f0e70, 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0e84, 0, 1);
    layers[6].visible = 1;
    layers[5].visible = 1;
    layers[4].visible = 1;
    layers[0].visible = 1;
    LoadTileResourceAt(&layers[4], 0, &s->lessonTilemaps[0]);
    if ((s->lessonProgress[1] == 0) && (s->lessonProgress[2] == 0)) {
      pageIndex = 2;
    } else if (s->lessonProgress[2] == 0) {
      pageIndex = 3;
    } else {
      pageIndex = 4;
    }
    LoadTileResourceAt(&layers[0], 0, &s->lessonTilemaps[pageIndex]);
    CallLoadCanvasTextScreen(s->base.messageWindow);
    OpenMessageWindow(s->base.messageWindow, 0x18);
    if ((u32)s->lessonProgress[2] <= COMPANY_LESSON_2_STEPS) {
      SetMessageWindowText(s->base.messageWindow, GetMessageString(gMessageBank, MESSAGE_NEW_LESSON));
    } else {
      SetMessageWindowText(s->base.messageWindow, GetMessageString(gMessageBank, MESSAGE_SELECT_LESSON));
    }
    CheckFileExistsWhenIdle(target_020ca010, 0xE);
    StartScreenFadeOnce(target_020ca010, 0x153);
    return;
  case COMPANY_ROOM_JOBS:
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x24)], target_021f0e98,
                    0);
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x14)], target_021f0eac,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0ec0, 0, 1);
    LoadCharacterGraphicsFile(0x25, target_021f0ec0, 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0ed8, 0, 1);
    LoadCharacterGraphicsFile(0x16, target_021f0ed8, 0, 1);
    LoadCharacterGraphicsFile(0x15, target_021f0ed8, 0, 1);
    LoadCanvasCharFileWithFormat(&s->jobThumbnails, target_021f0ef0, 0, 1);
    layers[6].visible = 1;
    layers[5].visible = 1;
    layers[4].visible = 1;
    layers[2].visible = 1;
    layers[0].visible = 1;
    layers[1].visible = 1;
    CopyTilemap(&layers[5], 0, 0, &s->jobTilemaps[1]);
    LoadTileResourceAt(&layers[4], 0, &s->jobTilemaps[0]);
    LoadTileResourceAt(&layers[2], 0, &s->jobTilemaps[3]);
    CheckFileExistsWhenIdle(target_020ca010, 0x10);
    StartScreenFadeOnce(target_020ca010, 0x155);
    s->jobDetailSprites[0].attributes = (u16)((s->jobDetailSprites[0].attributes & ~SCENE_SPRITE_PRIORITY_MASK) | COMPANY_SPRITE_PRIORITY_2);
    s->jobDetailSprites[1].attributes = (u16)((s->jobDetailSprites[1].attributes & ~SCENE_SPRITE_PRIORITY_MASK) | COMPANY_SPRITE_PRIORITY_2);
    return;
  case COMPANY_ROOM_STEPS:
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x24)], target_021f0e48,
                    0);
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x14)], target_021f0e5c,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0e70, 0, 1);
    LoadCharacterGraphicsFile(0x25, target_021f0e70, 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0e84, 0, 1);
    LoadCharacterGraphicsFile(0x16, target_021f0e84, 0, 1);
    LoadCharacterGraphicsFile(0x15, target_021f0e84, 0, 1);
    layers[6].visible = 1;
    layers[5].visible = 1;
    layers[4].visible = 1;
    layers[2].visible = 1;
    layers[0].visible = 1;
    layers[1].visible = 1;
    CopyTilemapRectangle(&layers[5], 0, 0, 0x1FU, 0xDU, &s->stepTilemaps[1], 0,
                    gCompanyLesson * 0xD);
    LoadTileResourceAt(&layers[4], 0, &s->stepTilemaps[0]);
    LoadTileResourceAt(&layers[2], 0, &s->stepTilemaps[3]);
    row = 0;
    do {
      rowHeight = (u32)s->stepTilemaps[2].height >> 1;
      CopyTilemapRectangle(&layers[0], 0, row * rowHeight, (u32)s->stepTilemaps[2].width,
                      rowHeight, &s->stepTilemaps[2], 0, 0);
      row += 1;
    } while (row < STEP_LIST_ROWS);
    CallLoadCanvasTextScreen(s->base.messageWindow);
    OpenMessageWindow(s->base.messageWindow, 0x18);
    switch (gCompanyLesson) {
    case 0:
      if ((u32)s->lessonProgress[0] <= COMPANY_LESSON_0_STEPS) {
        SetMessageWindowText(s->base.messageWindow, GetMessageString(gMessageBank, MESSAGE_NEW_STEP));
      } else {
        SetMessageWindowText(s->base.messageWindow, GetMessageString(gMessageBank, MESSAGE_SELECT_STEP));
      }
      break;
    case 1:
      if ((u32)s->lessonProgress[1] <= COMPANY_LESSON_1_STEPS) {
        SetMessageWindowText(s->base.messageWindow, GetMessageString(gMessageBank, MESSAGE_NEW_STEP));
      } else {
        SetMessageWindowText(s->base.messageWindow, GetMessageString(gMessageBank, MESSAGE_SELECT_STEP));
      }
      break;
    case 2:
      if ((u32)s->lessonProgress[2] <= COMPANY_LESSON_2_STEPS) {
        SetMessageWindowText(s->base.messageWindow, GetMessageString(gMessageBank, MESSAGE_NEW_STEP));
      } else {
        SetMessageWindowText(s->base.messageWindow, GetMessageString(gMessageBank, MESSAGE_SELECT_STEP));
      }
      break;
    }
    CheckFileExistsWhenIdle(target_020ca010, 0xE);
    StartScreenFadeOnce(target_020ca010, 0x153);
    return;
  case COMPANY_ROOM_DOJO:
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x24)], target_021f0f08,
                    0);
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x14)], target_021f0f1c,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0f30, 0, 1);
    LoadCharacterGraphicsFile(0x25, target_021f0f4c, 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0f64, 0, 1);
    layers[4].visible = 1;
    layers[5].visible = 1;
    layers[0].visible = 1;
    LoadTileResourceAt(&layers[4], 0, &s->dojoTilemaps[0]);
    LoadTileResourceAt(&layers[0], 0, &s->dojoTilemaps[1]);
    CheckFileExistsWhenIdle(target_020ca010, 0x11);
    StartScreenFadeOnce(target_020ca010, 0x156);
    return;
  case COMPANY_ROOM_PROBLEM:
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x24)], target_021f0f08,
                    0);
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x14)], target_021f0f1c,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0f30, 0, 1);
    LoadCharacterGraphicsFile(0x25, target_021f0f4c, 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0f64, 0, 1);
    LoadCharacterGraphicsFile(0x16, target_021f0f7c, 0, 1);
    LoadCharacterGraphicsFile(0x17, target_021f0f7c, 0, 1);
    AllocateTileBuffer(&layers[2], 3U);
    AllocateTileBuffer(&layers[3], 3U);
    ReloadBackgroundPalettes(&layers[0]);
    layers[4].visible = 1;
    layers[5].visible = 1;
    layers[0].visible = 1;
    layers[2].visible = 1;
    layers[3].visible = 1;
    LoadTileResourceAt(&layers[4], 0, &s->problemTilemaps[0]);
    LoadTileResourceAt(&layers[5], 0, &s->tilemaps2E58[9]);
    LoadTileResourceAt(&layers[0], 0, &s->problemTilemaps[1]);
    LoadTileResourceAt(&layers[3], 0, &s->problemTilemaps[2]);
    LoadTileResourceAt(&layers[2], 0, &s->problemTilemaps[3]);
    CheckFileExistsWhenIdle(target_020ca010, 0x11);
    StartScreenFadeOnce(target_020ca010, 0x156);
    s->problemSprites[2].attributes = (u16)((s->problemSprites[2].attributes & ~SCENE_SPRITE_PRIORITY_MASK) | COMPANY_SPRITE_PRIORITY_2);
    s->problemSprites[3].attributes = (u16)((s->problemSprites[3].attributes & ~SCENE_SPRITE_PRIORITY_MASK) | COMPANY_SPRITE_PRIORITY_2);
    s->problemSprites[4].attributes = (u16)((s->problemSprites[4].attributes & ~SCENE_SPRITE_PRIORITY_MASK) | COMPANY_SPRITE_PRIORITY_2);
    s->problemSprites[5].attributes = (u16)((s->problemSprites[5].attributes & ~SCENE_SPRITE_PRIORITY_MASK) | COMPANY_SPRITE_PRIORITY_2);
    s->problemSprites[7].attributes = (u16)((s->problemSprites[7].attributes & ~SCENE_SPRITE_PRIORITY_MASK) | COMPANY_SPRITE_PRIORITY_2);
    return;
  case COMPANY_ROOM_HINT:
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x24)], target_021f0f08,
                    0);
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x14)], target_021f0f1c,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0f98, 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0f64, 0, 1);
    layers[4].visible = 1;
    layers[0].visible = 1;
    LoadTileResourceAt(&layers[4], 0, &s->hintTilemaps[0]);
    LoadTileResourceAt(&layers[0], 0, &s->hintTilemaps[1]);
    CheckFileExistsWhenIdle(target_020ca010, 0x11);
    StartScreenFadeOnce(target_020ca010, 0x156);
    return;
  case COMPANY_ROOM_RESULT:
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x24)], target_021f0f1c,
                    0);
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x14)], target_021f0f1c,
                    0);
    LoadCharacterGraphicsFile(0x24, target_021f0fb4, 0, 1);
    LoadCharacterGraphicsFile(0x25, target_021f0fd0, 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0fb4, 0, 1);
    LoadCharacterGraphicsFile(0x16, target_021f0fd0, 0, 1);
    LoadCharacterGraphicsFile(0x15, target_021f0fb4, 0, 1);
    layers[4].visible = 1;
    layers[5].visible = 1;
    layers[0].visible = 1;
    layers[2].visible = 1;
    layers[1].visible = 1;
    LoadTileResourceAt(&layers[5], 0, &s->resultTilemaps[0]);
    LoadTileResourceAt(&layers[2], 0, &s->resultTilemaps[7]);
    CheckFileExistsWhenIdle(target_020ca010, 0x11);
    StartScreenFadeOnce(target_020ca010, 0x158);
    return;
  case COMPANY_ROOM_9:
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x24)], target_021f0f08,
                    0);
    LoadSceneResourceDefault(&palettes[GetSpriteShapeSizeIndex(0x14)], target_021f0f1c,
                    0);
    LoadSceneResourceDefault(s->palettes[2], target_021ed358[gCompanyEntry], 0);
    LoadCharacterGraphicsFile(0x24, target_021f0f4c, 0, 1);
    LoadCharacterGraphicsFile(0x25, target_021ed2d8[gCompanyEntry], 0, 1);
    LoadCharacterGraphicsFile(0x14, target_021f0f64, 0, 1);
    AllocateTileBuffer(&layers[0], 3U);
    AllocateTileBuffer(&layers[2], 3U);
    ReloadBackgroundPalettes(&layers[0]);
    layers[4].visible = 1;
    layers[5].visible = 1;
    layers[0].visible = 1;
    layers[2].visible = 1;
    LoadTileResourceAt(&layers[4], 0, &s->tilemaps3074[0]);
    CheckFileExistsWhenIdle(target_020ca010, 0x11);
    StartScreenFadeOnce(target_020ca010, 0x15D);
    return;
  }
}