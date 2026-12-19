/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCompanyRoomGraphics ov004_021dff88_usa_LoadMenuBackgroundAssets
#define LoadCharacterGraphicsFile target_020088e0
#define CopyWholeTilemap target_02008fac
#define LoadPaletteFile target_02007a58
#define gSound target_020ca010
#define GetPaletteIndexForTarget target_02007eb0
#define LoadScreenSoundGroup target_0200604c
#define PlayMusicOnce target_02005f30
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetMessageWindowText target_02043ae4
#define str_CompanyBTutB_NCGR_P target_021f0e84
#define str_CompanyBDojoB_NCLR target_021f0f1c
#define str_CompanyBTutT_NCGR_P target_021f0e70
#define str_CompanyBDojoT_NCLR target_021f0f08
#define str_CompanyBDojoB_NCGR_P target_021f0f64
#define AllocateTilemapCells target_02008d08
#define ClearAllBgLayers target_02009b8c
#define str_CompanyBTutT_NCLR target_021f0e48
#define str_CompanyBTutB_NCLR target_021f0e5c
#define str_CompanyBBeitB_NCGR_P target_021f0ed8
#define str_CompanyBDojoT_NCGR_P target_021f0f4c
#define str_CompanyBDojoBResult0_NCGR_P target_021f0fb4
#define str_CompanyBBeitT_NCGR_P target_021f0ec0
#define str_CompanyBDojoTBack_NCGR_P target_021f0f30
#define str_CompanyBDojoBStart_NCGR_P target_021f0f7c
#define str_CompanyBDojoBJudge_NCGR_P target_021f0fd0
#define ClearGraphicsVram target_02008154
#define CopyTilemapRectangle target_0200906c
#define LoadMessageWindowThunk target_02043688
#define OpenMessageWindow target_02043aa0
#define DrawLobbyDoors target_021e42a4
#define gSaveManager target_021a2d24
#define str_Menu_Company target_021f0db8
#define str_CompanyBHomeT_NCLR target_021f0dc8
#define str_CompanyBHomeB_NCLR target_021f0ddc
#define str_CompanyBHomeT_NCGR_P target_021f0df0
#define str_CompanyBHomeBEntrance1_NCGR_P target_021f0e08
#define str_CompanyBHomeBEntrance0_NCGR_P target_021f0e28
#define str_CompanyBBeitT_NCLR target_021f0e98
#define str_CompanyBBeitB_NCLR target_021f0eac
#define str_CompanyBBeitTImg_NCGR_P target_021f0ef0
#define str_CompanyBDojoTHint_NCGR_P target_021f0f98
#define LoadCompanyRoomGraphics_data_021ed2d8 target_021ed2d8
#define LoadCompanyRoomGraphics_data_021ed358 target_021ed358
#define LoadCanvasCharFileWithFormat target_01ff8540
#define SetRomDirectory target_0200136c
#define SetTilemapFormatAndSize target_02008ddc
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
extern u8 gSound[];
extern u8 gMessageBank[];
extern u8 gSaveManager[];
extern u8 str_Menu_Company[]; /* Menu/Company: the folder of the files below */
extern u8 str_CompanyBHomeT_NCLR[]; /* CompanyBHomeT.NCLR */
extern u8 str_CompanyBHomeB_NCLR[]; /* CompanyBHomeB.NCLR */
extern u8 str_CompanyBHomeT_NCGR_P[]; /* CompanyBHomeT.NCGR.P */
extern u8 str_CompanyBHomeBEntrance1_NCGR_P[]; /* CompanyBHomeBEntrance1.NCGR.P */
extern u8 str_CompanyBHomeBEntrance0_NCGR_P[]; /* CompanyBHomeBEntrance0.NCGR.P */
extern u8 str_CompanyBTutT_NCLR[]; /* CompanyBTutT.NCLR */
extern u8 str_CompanyBTutB_NCLR[]; /* CompanyBTutB.NCLR */
extern u8 str_CompanyBTutT_NCGR_P[]; /* CompanyBTutT.NCGR.P */
extern u8 str_CompanyBTutB_NCGR_P[]; /* CompanyBTutB.NCGR.P */
extern u8 str_CompanyBBeitT_NCLR[]; /* CompanyBBeitT.NCLR */
extern u8 str_CompanyBBeitB_NCLR[]; /* CompanyBBeitB.NCLR */
extern u8 str_CompanyBBeitT_NCGR_P[]; /* CompanyBBeitT.NCGR.P */
extern u8 str_CompanyBBeitB_NCGR_P[]; /* CompanyBBeitB.NCGR.P */
extern u8 str_CompanyBBeitTImg_NCGR_P[]; /* CompanyBBeitTImg.NCGR.P */
extern u8 str_CompanyBDojoT_NCLR[]; /* CompanyBDojoT.NCLR */
extern u8 str_CompanyBDojoB_NCLR[]; /* CompanyBDojoB.NCLR */
extern u8 str_CompanyBDojoTBack_NCGR_P[]; /* CompanyBDojoTBack.NCGR.P */
extern u8 str_CompanyBDojoT_NCGR_P[]; /* CompanyBDojoT.NCGR.P */
extern u8 str_CompanyBDojoB_NCGR_P[]; /* CompanyBDojoB.NCGR.P */
extern u8 str_CompanyBDojoBStart_NCGR_P[]; /* CompanyBDojoBStart.NCGR.P */
extern u8 str_CompanyBDojoTHint_NCGR_P[]; /* CompanyBDojoTHint.NCGR.P */
extern u8 str_CompanyBDojoBResult0_NCGR_P[]; /* CompanyBDojoBResult0.NCGR.P */
extern u8 str_CompanyBDojoBJudge_NCGR_P[]; /* CompanyBDojoBJudge.NCGR.P */
extern u8 *LoadCompanyRoomGraphics_data_021ed2d8[];  /* room 9 characters, per technique */
extern u8 *LoadCompanyRoomGraphics_data_021ed358[];  /* room 9 palette, per technique */
extern u8 gCompanyDoor, gCompanyLesson;
extern short gCompanyEntry;
int GetPaletteIndexForTarget(int);
u8 *GetMessageString(u8 *, int);
void LoadCanvasCharFileWithFormat(CanvasSurface *, u8 *, int, int);
void SetRomDirectory(u8 *);
void PlayMusicOnce(u8 *, int);
void LoadScreenSoundGroup(u8 *, int);
void LoadPaletteFile(void *, u8 *, int);
void ClearGraphicsVram(int);
void LoadCharacterGraphicsFile(int, u8 *, int, int);
void AllocateTilemapCells(BgLayer *, int);
void SetTilemapFormatAndSize(BgLayer *, int, int);
void CopyWholeTilemap(BgLayer *, int, CompanyTilemap *);
void CopyTilemap(BgLayer *, int, int, CompanyTilemap *);
void CopyTilemapRectangle(BgLayer *, int, int, int, int, CompanyTilemap *, int, int);
void ResetBackgroundLayers(BgLayer *);
u8 *ClearAllBgLayers(BgLayer *);
void LoadMessageWindowThunk(void *);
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
 * starts the room's music (LoadScreenSoundGroup, probably) and screen
 * fade. */
extern "C" void LoadCompanyRoomGraphics(CompanyScene *s, int room) {
  PaletteBuffer *palettes = gPalettes;
  BgLayer *layers = gBgLayers;
  u8 *state = gSaveManager;
  s32 pageIndex;
  s32 row;
  u32 rowHeight;

  ClearGraphicsVram(0x14);
  ClearGraphicsVram(0x24);
  ResetBackgroundLayers(&layers[0]);
  ClearAllBgLayers(&layers[0]);
  SetRomDirectory(str_Menu_Company);
  switch (room) {
  case COMPANY_ROOM_LOBBY:
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x24)], str_CompanyBHomeT_NCLR,
                    0);
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x14)], str_CompanyBHomeB_NCLR,
                    0);
    LoadCharacterGraphicsFile(0x24, str_CompanyBHomeT_NCGR_P, 0, 1);
    if (state[SAVE_ENTRANCE_FLAG] != 0) {
      LoadCharacterGraphicsFile(0x17, str_CompanyBHomeBEntrance1_NCGR_P, 0, 1);
    } else {
      LoadCharacterGraphicsFile(0x17, str_CompanyBHomeBEntrance0_NCGR_P, 0, 1);
    }
    SetTilemapFormatAndSize(&layers[3], 1, 1);
    ClearAllBgLayers(&layers[0]);
    layers[6].visible = 1;
    layers[4].visible = 1;
    layers[3].visible = 1;
    CopyWholeTilemap(&layers[4], 0, &s->lobbyTilemaps[0]);
    if (state[SAVE_ENTRANCE_FLAG] != 0) {
      CopyWholeTilemap(&layers[3], 0, &s->lobbyTilemaps[2]);
    } else {
      CopyWholeTilemap(&layers[3], 0, &s->lobbyTilemaps[1]);
    }
    DrawLobbyDoors(s, gCompanyDoor);
    LoadScreenSoundGroup(gSound, 0xD);
    PlayMusicOnce(gSound, 0x152);
    return;
  case COMPANY_ROOM_CLASS:
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x24)], str_CompanyBTutT_NCLR,
                    0);
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x14)], str_CompanyBTutB_NCLR,
                    0);
    LoadCharacterGraphicsFile(0x24, str_CompanyBTutT_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x14, str_CompanyBTutB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x15, str_CompanyBTutB_NCGR_P, 0, 1);
    layers[6].visible = 1;
    layers[4].visible = 1;
    layers[0].visible = 1;
    layers[1].visible = 1;
    CopyWholeTilemap(&layers[4], 0, &s->classTilemaps[0]);
    CopyWholeTilemap(&layers[0], 0, &s->classTilemaps[1]);
    LoadScreenSoundGroup(gSound, 0xE);
    PlayMusicOnce(gSound, 0x153);
    return;
  case COMPANY_ROOM_LESSONS:
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x24)], str_CompanyBTutT_NCLR,
                    0);
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x14)], str_CompanyBTutB_NCLR,
                    0);
    LoadCharacterGraphicsFile(0x24, str_CompanyBTutT_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x25, str_CompanyBTutT_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x14, str_CompanyBTutB_NCGR_P, 0, 1);
    layers[6].visible = 1;
    layers[5].visible = 1;
    layers[4].visible = 1;
    layers[0].visible = 1;
    CopyWholeTilemap(&layers[4], 0, &s->lessonTilemaps[0]);
    if ((s->lessonProgress[1] == 0) && (s->lessonProgress[2] == 0)) {
      pageIndex = 2;
    } else if (s->lessonProgress[2] == 0) {
      pageIndex = 3;
    } else {
      pageIndex = 4;
    }
    CopyWholeTilemap(&layers[0], 0, &s->lessonTilemaps[pageIndex]);
    LoadMessageWindowThunk(s->base.messageWindow);
    OpenMessageWindow(s->base.messageWindow, 0x18);
    if ((u32)s->lessonProgress[2] <= COMPANY_LESSON_2_STEPS) {
      SetMessageWindowText(s->base.messageWindow, GetMessageString(gMessageBank, MESSAGE_NEW_LESSON));
    } else {
      SetMessageWindowText(s->base.messageWindow, GetMessageString(gMessageBank, MESSAGE_SELECT_LESSON));
    }
    LoadScreenSoundGroup(gSound, 0xE);
    PlayMusicOnce(gSound, 0x153);
    return;
  case COMPANY_ROOM_JOBS:
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x24)], str_CompanyBBeitT_NCLR,
                    0);
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x14)], str_CompanyBBeitB_NCLR,
                    0);
    LoadCharacterGraphicsFile(0x24, str_CompanyBBeitT_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x25, str_CompanyBBeitT_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x14, str_CompanyBBeitB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x16, str_CompanyBBeitB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x15, str_CompanyBBeitB_NCGR_P, 0, 1);
    LoadCanvasCharFileWithFormat(&s->jobThumbnails, str_CompanyBBeitTImg_NCGR_P, 0, 1);
    layers[6].visible = 1;
    layers[5].visible = 1;
    layers[4].visible = 1;
    layers[2].visible = 1;
    layers[0].visible = 1;
    layers[1].visible = 1;
    CopyTilemap(&layers[5], 0, 0, &s->jobTilemaps[1]);
    CopyWholeTilemap(&layers[4], 0, &s->jobTilemaps[0]);
    CopyWholeTilemap(&layers[2], 0, &s->jobTilemaps[3]);
    LoadScreenSoundGroup(gSound, 0x10);
    PlayMusicOnce(gSound, 0x155);
    s->jobDetailSprites[0].attributes = (u16)((s->jobDetailSprites[0].attributes & ~SCENE_SPRITE_PRIORITY_MASK) | COMPANY_SPRITE_PRIORITY_2);
    s->jobDetailSprites[1].attributes = (u16)((s->jobDetailSprites[1].attributes & ~SCENE_SPRITE_PRIORITY_MASK) | COMPANY_SPRITE_PRIORITY_2);
    return;
  case COMPANY_ROOM_STEPS:
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x24)], str_CompanyBTutT_NCLR,
                    0);
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x14)], str_CompanyBTutB_NCLR,
                    0);
    LoadCharacterGraphicsFile(0x24, str_CompanyBTutT_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x25, str_CompanyBTutT_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x14, str_CompanyBTutB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x16, str_CompanyBTutB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x15, str_CompanyBTutB_NCGR_P, 0, 1);
    layers[6].visible = 1;
    layers[5].visible = 1;
    layers[4].visible = 1;
    layers[2].visible = 1;
    layers[0].visible = 1;
    layers[1].visible = 1;
    CopyTilemapRectangle(&layers[5], 0, 0, 0x1FU, 0xDU, &s->stepTilemaps[1], 0,
                    gCompanyLesson * 0xD);
    CopyWholeTilemap(&layers[4], 0, &s->stepTilemaps[0]);
    CopyWholeTilemap(&layers[2], 0, &s->stepTilemaps[3]);
    row = 0;
    do {
      rowHeight = (u32)s->stepTilemaps[2].height >> 1;
      CopyTilemapRectangle(&layers[0], 0, row * rowHeight, (u32)s->stepTilemaps[2].width,
                      rowHeight, &s->stepTilemaps[2], 0, 0);
      row += 1;
    } while (row < STEP_LIST_ROWS);
    LoadMessageWindowThunk(s->base.messageWindow);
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
    LoadScreenSoundGroup(gSound, 0xE);
    PlayMusicOnce(gSound, 0x153);
    return;
  case COMPANY_ROOM_DOJO:
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x24)], str_CompanyBDojoT_NCLR,
                    0);
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x14)], str_CompanyBDojoB_NCLR,
                    0);
    LoadCharacterGraphicsFile(0x24, str_CompanyBDojoTBack_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x25, str_CompanyBDojoT_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x14, str_CompanyBDojoB_NCGR_P, 0, 1);
    layers[4].visible = 1;
    layers[5].visible = 1;
    layers[0].visible = 1;
    CopyWholeTilemap(&layers[4], 0, &s->dojoTilemaps[0]);
    CopyWholeTilemap(&layers[0], 0, &s->dojoTilemaps[1]);
    LoadScreenSoundGroup(gSound, 0x11);
    PlayMusicOnce(gSound, 0x156);
    return;
  case COMPANY_ROOM_PROBLEM:
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x24)], str_CompanyBDojoT_NCLR,
                    0);
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x14)], str_CompanyBDojoB_NCLR,
                    0);
    LoadCharacterGraphicsFile(0x24, str_CompanyBDojoTBack_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x25, str_CompanyBDojoT_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x14, str_CompanyBDojoB_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x16, str_CompanyBDojoBStart_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x17, str_CompanyBDojoBStart_NCGR_P, 0, 1);
    AllocateTilemapCells(&layers[2], 3U);
    AllocateTilemapCells(&layers[3], 3U);
    ClearAllBgLayers(&layers[0]);
    layers[4].visible = 1;
    layers[5].visible = 1;
    layers[0].visible = 1;
    layers[2].visible = 1;
    layers[3].visible = 1;
    CopyWholeTilemap(&layers[4], 0, &s->problemTilemaps[0]);
    CopyWholeTilemap(&layers[5], 0, &s->tilemaps2E58[9]);
    CopyWholeTilemap(&layers[0], 0, &s->problemTilemaps[1]);
    CopyWholeTilemap(&layers[3], 0, &s->problemTilemaps[2]);
    CopyWholeTilemap(&layers[2], 0, &s->problemTilemaps[3]);
    LoadScreenSoundGroup(gSound, 0x11);
    PlayMusicOnce(gSound, 0x156);
    s->problemSprites[2].attributes = (u16)((s->problemSprites[2].attributes & ~SCENE_SPRITE_PRIORITY_MASK) | COMPANY_SPRITE_PRIORITY_2);
    s->problemSprites[3].attributes = (u16)((s->problemSprites[3].attributes & ~SCENE_SPRITE_PRIORITY_MASK) | COMPANY_SPRITE_PRIORITY_2);
    s->problemSprites[4].attributes = (u16)((s->problemSprites[4].attributes & ~SCENE_SPRITE_PRIORITY_MASK) | COMPANY_SPRITE_PRIORITY_2);
    s->problemSprites[5].attributes = (u16)((s->problemSprites[5].attributes & ~SCENE_SPRITE_PRIORITY_MASK) | COMPANY_SPRITE_PRIORITY_2);
    s->problemSprites[7].attributes = (u16)((s->problemSprites[7].attributes & ~SCENE_SPRITE_PRIORITY_MASK) | COMPANY_SPRITE_PRIORITY_2);
    return;
  case COMPANY_ROOM_HINT:
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x24)], str_CompanyBDojoT_NCLR,
                    0);
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x14)], str_CompanyBDojoB_NCLR,
                    0);
    LoadCharacterGraphicsFile(0x24, str_CompanyBDojoTHint_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x14, str_CompanyBDojoB_NCGR_P, 0, 1);
    layers[4].visible = 1;
    layers[0].visible = 1;
    CopyWholeTilemap(&layers[4], 0, &s->hintTilemaps[0]);
    CopyWholeTilemap(&layers[0], 0, &s->hintTilemaps[1]);
    LoadScreenSoundGroup(gSound, 0x11);
    PlayMusicOnce(gSound, 0x156);
    return;
  case COMPANY_ROOM_RESULT:
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x24)], str_CompanyBDojoB_NCLR,
                    0);
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x14)], str_CompanyBDojoB_NCLR,
                    0);
    LoadCharacterGraphicsFile(0x24, str_CompanyBDojoBResult0_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x25, str_CompanyBDojoBJudge_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x14, str_CompanyBDojoBResult0_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x16, str_CompanyBDojoBJudge_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x15, str_CompanyBDojoBResult0_NCGR_P, 0, 1);
    layers[4].visible = 1;
    layers[5].visible = 1;
    layers[0].visible = 1;
    layers[2].visible = 1;
    layers[1].visible = 1;
    CopyWholeTilemap(&layers[5], 0, &s->resultTilemaps[0]);
    CopyWholeTilemap(&layers[2], 0, &s->resultTilemaps[7]);
    LoadScreenSoundGroup(gSound, 0x11);
    PlayMusicOnce(gSound, 0x158);
    return;
  case COMPANY_ROOM_9:
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x24)], str_CompanyBDojoT_NCLR,
                    0);
    LoadPaletteFile(&palettes[GetPaletteIndexForTarget(0x14)], str_CompanyBDojoB_NCLR,
                    0);
    LoadPaletteFile(s->palettes[2], LoadCompanyRoomGraphics_data_021ed358[gCompanyEntry], 0);
    LoadCharacterGraphicsFile(0x24, str_CompanyBDojoT_NCGR_P, 0, 1);
    LoadCharacterGraphicsFile(0x25, LoadCompanyRoomGraphics_data_021ed2d8[gCompanyEntry], 0, 1);
    LoadCharacterGraphicsFile(0x14, str_CompanyBDojoB_NCGR_P, 0, 1);
    AllocateTilemapCells(&layers[0], 3U);
    AllocateTilemapCells(&layers[2], 3U);
    ClearAllBgLayers(&layers[0]);
    layers[4].visible = 1;
    layers[5].visible = 1;
    layers[0].visible = 1;
    layers[2].visible = 1;
    CopyWholeTilemap(&layers[4], 0, &s->tilemaps3074[0]);
    LoadScreenSoundGroup(gSound, 0x11);
    PlayMusicOnce(gSound, 0x15D);
    return;
  }
}