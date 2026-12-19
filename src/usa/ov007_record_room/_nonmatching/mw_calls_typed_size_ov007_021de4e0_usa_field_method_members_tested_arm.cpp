/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructRecordPlayer ov007_021de4e0_usa_field_method_members
#define gLid target_021a2b3c
#define ConstructSoundPlayer target_02005b54
#define DestructSoundPlayer target_02005b70
#define ConstructSpriteB target_02011758
#define DestructSprite target_02012898
#define DestructImageBuffer target_01ff81fc
#define ConstructImageBuffer target_01ff81c4
#define vtable_CRRoom_021e55d4 target_021e55d4
#define vtable_CRRoom target_021e5634
#define vtable_CRRoom_021e56a4 target_021e56a4
/* NAMES END */
#include "wwdiy/record_player.h"
typedef int s32;
typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
s32 ConstructSoundPlayer(...);
s32 DestructSoundPlayer(...);
s32 ConstructSpriteB(...);
s32 DestructSprite(...);
u32 *DestructImageBuffer(...);
void ConstructImageBuffer(...);
extern u8 gLid[];
/* The class's vtables: the base class construction table, the scene's own,
 * the one of its control (SceneBase.control) and the virtual base's. */
extern u8 target_021e545c[], vtable_CRRoom_021e55d4[], vtable_CRRoom[], vtable_CRRoom_021e56a4[];
}

/* The constructors of the base class and the members, called as member
 * functions because the retail code does not expect a return value in r0.
 * Each class carries only its link name, the address. */
struct Object_0200138c { void method_0200138c(); };       /* ConstructTask */
struct Object_02035084 { void method_02035084(s32); };    /* ConstructSceneBase */
struct Object_02008c18 { void method_02008c18(); };       /* ConstructTilemap */
struct Object_0200feb4 { void method_0200feb4(); };       /* ConstructDisplayContainerB */
struct Object_02011f90 { void method_02011f90(); };       /* ConstructDisplayFade */
struct Object_02005b54 { void method_02005b54(); };       /* ConstructSoundPlayer */
struct Object_020346c0 { void method_020346c0(); };       /* ConstructTempoTiming */
struct Object_020b5f70 {                                  /* ConstructArrayElements */
    void method_020b5f70(s32 count, s32 size, s32 construct, s32 destruct);
};
#define CONSTRUCT_TASK(object) ((Object_0200138c *)(object))->method_0200138c()
#define CONSTRUCT_SCENE_BASE(object, vtables) ((Object_02035084 *)(object))->method_02035084((s32)(vtables))
#define CONSTRUCT_TILEMAP(object) ((Object_02008c18 *)(object))->method_02008c18()
#define CONSTRUCT_FADE(object) ((Object_02011f90 *)(object))->method_02011f90()
#define CONSTRUCT_SOUND(object) ((Object_02005b54 *)(object))->method_02005b54()
#define CONSTRUCT_TIMING(object) ((Object_020346c0 *)(object))->method_020346c0()
#define CONSTRUCT_ARRAY(array, count, size, construct, destruct) \
    ((Object_020b5f70 *)(array))->method_020b5f70(count, size, (s32)(construct), (s32)(destruct))
/* A widget list and its sprites. */
#define CONSTRUCT_LIST(list, sprites, count) \
    ((Object_0200feb4 *)&(list))->method_0200feb4(); \
    CONSTRUCT_ARRAY(sprites, count, sizeof(RecordSprite), ConstructSpriteB, DestructSprite)
#define CONSTRUCT_IMAGES(images) \
    CONSTRUCT_ARRAY(images, RECORD_PLAYLIST_MAX, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer)

/* The constructor of the record room's scene (RecordPlayer): the scene base,
 * every widget list with its sprites, the fade, the sound handles and the
 * title images, then the members' starting values: no record, nothing
 * playing, full volume, an empty bank table and an empty record table.
 * Finally it sets gLid.lid.powerOffOnClose and clears muteSound and
 * pauseWhenOff: closing the lid only turns the screens off and the record
 * plays on.
 * Draft: the loops index the scene by hand where a member access compiles
 * differently. */
extern "C" void *ConstructRecordPlayer(void *object)
{
  RecordPlayer *player = (RecordPlayer *)object;
  int offset;
  int i; /* also the next item or an offset where the retail code shares the register */
  int item;
  int index;

  CONSTRUCT_TASK((u8 *)player + RECORD_PLAYER_VIRTUAL_BASE);
  CONSTRUCT_SCENE_BASE(player, target_021e545c);
  *(u8 **)object = vtable_CRRoom_021e55d4;
  *(u8 **)((int)object + RECORD_PLAYER_VIRTUAL_BASE) = vtable_CRRoom_021e56a4;
  player->base.control.vtable = vtable_CRRoom;
  CONSTRUCT_TILEMAP(player->tiles);
  CONSTRUCT_LIST(player->buttonList, player->buttons, RECORD_BUTTONS);
  CONSTRUCT_LIST(player->displayList, player->display, RECORD_DISPLAYS);
  CONSTRUCT_LIST(player->bankList, player->banks, RECORD_BANK_WIDGETS);
  CONSTRUCT_LIST(player->listList, player->list, RECORD_LIST_WIDGETS);
  CONSTRUCT_LIST(player->speakerList, player->speakers, 2);
  CONSTRUCT_LIST(player->beatList, player->beatSprites, 2);
  CONSTRUCT_LIST(player->playingList, &player->playingSprite, 1);
  CONSTRUCT_LIST(player->lightList, player->beatLights, 16);
  CONSTRUCT_LIST(player->meterList, player->meters, MUSIC_TRACKS * RECORD_LEVEL_BARS);
  CONSTRUCT_LIST(player->cardList, player->card, RECORD_CARDS);
  CONSTRUCT_FADE(&player->fade);
  CONSTRUCT_ARRAY(player->voices, MUSIC_MELODIC_TRACKS, sizeof(player->voices[0]), ConstructSoundPlayer, DestructSoundPlayer);
  CONSTRUCT_SOUND(player->drumVoice);
  CONSTRUCT_SOUND(player->sound);
  CONSTRUCT_SOUND(player->soundB);
  CONSTRUCT_TIMING(&player->timing);
  CONSTRUCT_IMAGES(player->rowTitles[0]);
  CONSTRUCT_IMAGES(player->rowTitles[1]);
  CONSTRUCT_IMAGES(player->rowTitles[2]);
  CONSTRUCT_IMAGES(player->cardTitles);
  i = 0;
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
  item = 0;
  do {
    index = i * 4;
    i += 1;
    *(u32 *)((int)object + index + RECORD_PLAYER_LEVELS_OFFSET) = 0;
  } while (i < MUSIC_TRACKS);
  do {
    player->recordBanks[item].source = -1;
    player->recordBanks[item].page = -1;
    i = item + 1;
    player->recordBanks[item].position = -1;
    item = i;
  } while (i < RECORD_BANKS);
  i = 0;
  player->shownBanks = 0;
  item = 0;
  do {
    index = 0;
    do {
      offset = index * sizeof(RecordSlotInfo);
      index += 1;
      *(u8 *)((int)object + offset + i * sizeof(player->slots[0]) + 0xf408) = 0; /* slots[i][index].present */
    } while (index < RECORD_BANK_SLOTS);
    i += 1;
  } while (i < RECORD_BANKS);
  player->selectedBank = RECORD_ALL_BANKS;
  player->playlistCount = 0;
  player->unknown11928 = 0;
  player->scroll = 0;
  player->scrollTarget = 0;
  player->scrollFrames = 0;
  player->scrollFrom = player->scroll;
  player->firstRow = -1;
  do {
    player->rowItems[item] = item;
    item += 1;
  } while (item < RECORD_ROW_WIDGETS);
  item = 0;
  do {
    i = item * 4;
    item += 1;
    *(u32 *)((int)object + i + 0x11968) = 0; /* rowOffsets[item] */
  } while (item < RECORD_PLAYLIST_MAX);
  player->rowSettleFrames = 0;
  player->thumbHeld = 0;
  player->gapTime = 0;
  player->rowHeld = 0;
  gLid[5] = gLid[5] & 0x3f | 8; /* LidState bits (wwdiy/scene_manager.h), see above */
  return object;
}
