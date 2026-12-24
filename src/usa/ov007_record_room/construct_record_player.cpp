#include "wwdiy/record_player.h"
#include "wwdiy/scene_manager.h"
typedef int s32;
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
/* Constructors return the object; declared void, the calls are scheduled
 * differently. __cxa_vec_ctor(array, count, size, constructor, destructor)
 * runs one over an array. */
int ConstructSoundPlayer(...);
int DestructSoundPlayer(...);
int ConstructSpriteB(...);
int DestructSprite(...);
int DestructImageBuffer(...);
int ConstructImageBuffer(...);
extern LidState gLid;
/* The class's vtables: the base class construction table, the scene's own,
 * the one of its control (SceneBase.control) and the virtual base's. */
extern u8 target_021e545c[], vtable_CRRoom_021e55d4[], vtable_CRRoom[], vtable_CRRoom_021e56a4[];
int ConstructTask(...);
int ConstructSceneBase(...);
int ConstructTilemap(...);
int ConstructDisplayContainerB(...);
int ConstructDisplayFade(...);
int ConstructTempoTiming(...);
void __cxa_vec_ctor(...);
}
#define CONSTRUCT_ARRAY(array, construct, destruct) \
  __cxa_vec_ctor(array, sizeof(array) / sizeof((array)[0]), sizeof((array)[0]), (void *)(construct), \
                 (void *)(destruct))
/* A widget list and its sprites. */
#define CONSTRUCT_LIST(list, sprites) \
  ConstructDisplayContainerB(&(list)); \
  CONSTRUCT_ARRAY(sprites, ConstructSpriteB, DestructSprite)

/* The constructor of the record room's scene (RecordPlayer): the scene base,
 * every widget list with its sprites, the fade, the sound handles and the
 * title images, then the members' starting values: no record, nothing
 * playing, full volume, an empty bank table and an empty record table.
 * Finally it sets gLid.powerOffOnClose and clears muteSound and
 * pauseWhenOff: closing the lid only turns the screens off and the record
 * plays on. */
extern "C" RecordPlayer *ConstructRecordPlayer(RecordPlayer *player)
{
  ConstructTask((u8 *)player + RECORD_PLAYER_VIRTUAL_BASE);
  ConstructSceneBase(player, target_021e545c);
  player->base.vtable = vtable_CRRoom_021e55d4;
  *(u8 **)((u8 *)player + RECORD_PLAYER_VIRTUAL_BASE) = vtable_CRRoom_021e56a4;
  player->base.control.vtable = vtable_CRRoom;
  ConstructTilemap(player->tiles);
  CONSTRUCT_LIST(player->buttonList, player->buttons);
  CONSTRUCT_LIST(player->displayList, player->display);
  CONSTRUCT_LIST(player->bankList, player->banks);
  CONSTRUCT_LIST(player->listList, player->list);
  CONSTRUCT_LIST(player->speakerList, player->speakers);
  CONSTRUCT_LIST(player->beatList, player->beatSprites);
  ConstructDisplayContainerB(&player->playingList);
  __cxa_vec_ctor(&player->playingSprite, 1, sizeof(RecordSprite), (void *)ConstructSpriteB,
                 (void *)DestructSprite);
  CONSTRUCT_LIST(player->lightList, player->beatLights);
  ConstructDisplayContainerB(&player->meterList);
  __cxa_vec_ctor(player->meters, MUSIC_TRACKS * RECORD_LEVEL_BARS, sizeof(RecordSprite), (void *)ConstructSpriteB,
                 (void *)DestructSprite);
  CONSTRUCT_LIST(player->cardList, player->card);
  ConstructDisplayFade(&player->fade);
  CONSTRUCT_ARRAY(player->voices, ConstructSoundPlayer, DestructSoundPlayer);
  ConstructSoundPlayer(player->drumVoice);
  ConstructSoundPlayer(player->sound);
  ConstructSoundPlayer(player->soundB);
  ConstructTempoTiming(&player->timing);
  CONSTRUCT_ARRAY(player->rowTitles[0], ConstructImageBuffer, DestructImageBuffer);
  CONSTRUCT_ARRAY(player->rowTitles[1], ConstructImageBuffer, DestructImageBuffer);
  CONSTRUCT_ARRAY(player->rowTitles[2], ConstructImageBuffer, DestructImageBuffer);
  CONSTRUCT_ARRAY(player->cardTitles, ConstructImageBuffer, DestructImageBuffer);
  player->spriteFiles.files[0] = 0;
  player->spriteFiles.files[1] = 0;
  player->spriteFiles.cells = 0;
  player->spriteFiles.animations = 0;
  player->record = 0;
  player->playing = 0;
  player->current = 0;
  player->positionHeld = 0;
  player->volume = 0x1000;
  player->repeatMode = RECORD_REPEAT_OFF;
  player->shuffle = 0;
  for (int i = 0; i < MUSIC_TRACKS; i++)
    player->levels[i] = 0;
  for (int i = 0; i < RECORD_BANKS; i++) {
    player->recordBanks[i].source = -1;
    player->recordBanks[i].page = -1;
    player->recordBanks[i].position = -1;
  }
  player->shownBanks = 0;
  for (int bank = 0; bank < RECORD_BANKS; bank++) {
    for (int slot = 0; slot < RECORD_BANK_SLOTS; slot++)
      player->slots[bank][slot].length = 0;
  }
  player->selectedBank = RECORD_ALL_BANKS;
  player->playlistCount = 0;
  player->unknown11928 = 0;
  player->scroll = 0;
  player->scrollTarget = 0;
  player->scrollFrames = 0;
  player->scrollFrom = player->scroll;
  player->firstRow = -1;
  for (int i = 0; i < RECORD_ROW_WIDGETS; i++)
    player->rowItems[i] = i;
  for (int i = 0; i < RECORD_PLAYLIST_MAX; i++)
    player->rowOffsets[i] = 0;
  player->rowSettleFrames = 0;
  player->thumbHeld = 0;
  player->gapTime = 0;
  player->rowHeld = 0;
  gLid.powerOffOnClose = 1;
  gLid.muteSound = 0;
  gLid.pauseWhenOff = 0;
  return player;
}
