/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeleteRecordPlayer ov007_021debfc_usa_DestroySceneResources
#define DestroyArray target_020b6020
#define DestructWidget_02012898 target_02012898
#define DestructWidgetList_02012908 target_02012908
#define DestroySoundHandle target_02005b70
#define DestructImageBuffer target_01ff81fc
#define ShutdownSceneResources_021e009c target_021e009c
#define DestructSceneBase target_0203553c
#define OperatorDelete_02002878 target_02002878
#define DestructTilemap target_02008c44
#define DestroyMemberAt20 target_0200cd04
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/record_player.h"
extern "C" {
/* The vtables: the scene's (021e55d4), its virtual base's (021e56a4) and
 * its control's at +0x38 (021e5634); 021e545c is passed to the scene base's
 * destructor. data_021a2b3c[5] holds flags; the constructor clears bits 6-7
 * and sets bit 3, the destructor does the opposite. */
extern u8 target_021e55d4[], target_021e56a4[], target_021e5634[],
    target_021a2b3c[], target_021e545c[];
RecordPlayer *ShutdownSceneResources_021e009c(RecordPlayer *);
u8 *DestroyArray(void *, int, int, void (*)(u8 *));
void DestructImageBuffer(u8 *);
void DestructSceneBase(RecordPlayer *, u8 *), OperatorDelete_02002878(u8 *);
void DestroySoundHandle(u8 *);
void DestructTilemap(u8 *);
void DestroyMemberAt20(u8 *);
void DestructWidget_02012898(u8 *);
void DestructWidgetList_02012908(void *);
}

/* The record player's deleting destructor: DestroySceneResources_021de960,
 * then the memory is freed. */
extern "C" RecordPlayer *DeleteRecordPlayer(RecordPlayer *player) {
  player->base.vtable = target_021e55d4;
  *(u8 **)((u8 *)player + RECORD_PLAYER_VIRTUAL_BASE) = target_021e56a4;
  player->base.control.vtable = target_021e5634;
  ShutdownSceneResources_021e009c(player);
  target_021a2b3c[5] &= ~8;
  target_021a2b3c[5] |= 192;
  DestroyArray(player->cardTitles, RECORD_PLAYLIST_MAX, sizeof(CanvasSurface), DestructImageBuffer);
  DestroyArray(player->rowTitles[2], RECORD_PLAYLIST_MAX, sizeof(CanvasSurface), DestructImageBuffer);
  DestroyArray(player->rowTitles[1], RECORD_PLAYLIST_MAX, sizeof(CanvasSurface), DestructImageBuffer);
  DestroyArray(player->rowTitles[0], RECORD_PLAYLIST_MAX, sizeof(CanvasSurface), DestructImageBuffer);
  DestroySoundHandle(player->soundB);
  DestroySoundHandle(player->sound);
  DestroySoundHandle(player->drumVoice);
  DestroyArray(player->voices, MUSIC_MELODIC_TRACKS, 8, DestroySoundHandle);
  DestroySoundHandle(player->fade.sound);
  DestroyMemberAt20(player->fade.motion);
  DestroyArray(player->card, RECORD_CARDS, sizeof(RecordSprite), DestructWidget_02012898);
  DestructWidgetList_02012908(&player->cardList);
  DestroyArray(player->meters, MUSIC_TRACKS * RECORD_LEVEL_BARS, sizeof(RecordSprite), DestructWidget_02012898);
  DestructWidgetList_02012908(&player->meterList);
  DestroyArray(player->beatLights, 16, sizeof(RecordSprite), DestructWidget_02012898);
  DestructWidgetList_02012908(&player->lightList);
  DestroyArray(&player->playingSprite, 1, sizeof(RecordSprite), DestructWidget_02012898);
  DestructWidgetList_02012908(&player->playingList);
  DestroyArray(player->beatSprites, 2, sizeof(RecordSprite), DestructWidget_02012898);
  DestructWidgetList_02012908(&player->beatList);
  DestroyArray(player->speakers, 2, sizeof(RecordSprite), DestructWidget_02012898);
  DestructWidgetList_02012908(&player->speakerList);
  DestroyArray(player->list, RECORD_LIST_WIDGETS, sizeof(RecordSprite), DestructWidget_02012898);
  DestructWidgetList_02012908(&player->listList);
  DestroyArray(player->banks, RECORD_BANK_WIDGETS, sizeof(RecordSprite), DestructWidget_02012898);
  DestructWidgetList_02012908(&player->bankList);
  DestroyArray(player->display, RECORD_DISPLAYS, sizeof(RecordSprite), DestructWidget_02012898);
  DestructWidgetList_02012908(&player->displayList);
  DestroyArray(player->buttons, RECORD_BUTTONS, sizeof(RecordSprite), DestructWidget_02012898);
  DestructWidgetList_02012908(&player->buttonList);
  DestructTilemap(player->tiles);
  DestructSceneBase(player, target_021e545c);
  OperatorDelete_02002878((u8 *)player);
  return player;
}
