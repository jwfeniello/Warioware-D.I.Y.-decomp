/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeleteRecordPlayer ov007_021debfc_usa_DestroySceneResources
#define __cxa_vec_cleanup target_020b6020
#define DestructSprite target_02012898
#define DestructDisplayContainer target_02012908
#define DestructSoundPlayer target_02005b70
#define DestructImageBuffer target_01ff81fc
#define gLid target_021a2b3c
#define vtable_CRRoom_021e55d4 target_021e55d4
#define vtable_CRRoom_021e56a4 target_021e56a4
#define vtable_CRRoom target_021e5634
#define ShutdownSceneResources_021e009c target_021e009c
#define DestructSceneBase target_0203553c
#define OperatorDelete_02002878 target_02002878
#define DestructTilemap target_02008c44
#define DestructMotion target_0200cd04
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/record_player.h"
extern "C" {
/* The vtables: the scene's (021e55d4), its virtual base's (021e56a4) and
 * its control's at +0x38 (021e5634); 021e545c is passed to the scene base's
 * destructor. data_021a2b3c[5] holds flags; the constructor clears bits 6-7
 * and sets bit 3, the destructor does the opposite. */
extern u8 vtable_CRRoom_021e55d4[], vtable_CRRoom_021e56a4[], vtable_CRRoom[],
    gLid[], target_021e545c[];
RecordPlayer *ShutdownSceneResources_021e009c(RecordPlayer *);
u8 *__cxa_vec_cleanup(void *, int, int, void (*)(u8 *));
void DestructImageBuffer(u8 *);
void DestructSceneBase(RecordPlayer *, u8 *), OperatorDelete_02002878(u8 *);
void DestructSoundPlayer(u8 *);
void DestructTilemap(u8 *);
void DestructMotion(u8 *);
void DestructSprite(u8 *);
void DestructDisplayContainer(void *);
}

/* The record player's deleting destructor: DestroySceneResources_021de960,
 * then the memory is freed. */
extern "C" RecordPlayer *DeleteRecordPlayer(RecordPlayer *player) {
  player->base.vtable = vtable_CRRoom_021e55d4;
  *(u8 **)((u8 *)player + RECORD_PLAYER_VIRTUAL_BASE) = vtable_CRRoom_021e56a4;
  player->base.control.vtable = vtable_CRRoom;
  ShutdownSceneResources_021e009c(player);
  gLid[5] &= ~8;
  gLid[5] |= 192;
  __cxa_vec_cleanup(player->cardTitles, RECORD_PLAYLIST_MAX, sizeof(CanvasSurface), DestructImageBuffer);
  __cxa_vec_cleanup(player->rowTitles[2], RECORD_PLAYLIST_MAX, sizeof(CanvasSurface), DestructImageBuffer);
  __cxa_vec_cleanup(player->rowTitles[1], RECORD_PLAYLIST_MAX, sizeof(CanvasSurface), DestructImageBuffer);
  __cxa_vec_cleanup(player->rowTitles[0], RECORD_PLAYLIST_MAX, sizeof(CanvasSurface), DestructImageBuffer);
  DestructSoundPlayer(player->soundB);
  DestructSoundPlayer(player->sound);
  DestructSoundPlayer(player->drumVoice);
  __cxa_vec_cleanup(player->voices, MUSIC_MELODIC_TRACKS, 8, DestructSoundPlayer);
  DestructSoundPlayer(player->fade.sound);
  DestructMotion(player->fade.motion);
  __cxa_vec_cleanup(player->card, RECORD_CARDS, sizeof(RecordSprite), DestructSprite);
  DestructDisplayContainer(&player->cardList);
  __cxa_vec_cleanup(player->meters, MUSIC_TRACKS * RECORD_LEVEL_BARS, sizeof(RecordSprite), DestructSprite);
  DestructDisplayContainer(&player->meterList);
  __cxa_vec_cleanup(player->beatLights, 16, sizeof(RecordSprite), DestructSprite);
  DestructDisplayContainer(&player->lightList);
  __cxa_vec_cleanup(&player->playingSprite, 1, sizeof(RecordSprite), DestructSprite);
  DestructDisplayContainer(&player->playingList);
  __cxa_vec_cleanup(player->beatSprites, 2, sizeof(RecordSprite), DestructSprite);
  DestructDisplayContainer(&player->beatList);
  __cxa_vec_cleanup(player->speakers, 2, sizeof(RecordSprite), DestructSprite);
  DestructDisplayContainer(&player->speakerList);
  __cxa_vec_cleanup(player->list, RECORD_LIST_WIDGETS, sizeof(RecordSprite), DestructSprite);
  DestructDisplayContainer(&player->listList);
  __cxa_vec_cleanup(player->banks, RECORD_BANK_WIDGETS, sizeof(RecordSprite), DestructSprite);
  DestructDisplayContainer(&player->bankList);
  __cxa_vec_cleanup(player->display, RECORD_DISPLAYS, sizeof(RecordSprite), DestructSprite);
  DestructDisplayContainer(&player->displayList);
  __cxa_vec_cleanup(player->buttons, RECORD_BUTTONS, sizeof(RecordSprite), DestructSprite);
  DestructDisplayContainer(&player->buttonList);
  DestructTilemap(player->tiles);
  DestructSceneBase(player, target_021e545c);
  OperatorDelete_02002878((u8 *)player);
  return player;
}
