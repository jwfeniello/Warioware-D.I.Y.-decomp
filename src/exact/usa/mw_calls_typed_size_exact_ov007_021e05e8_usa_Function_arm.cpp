/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectRecordBank ov007_021e05e8_usa_Function
#define PlaySoundEffect target_02005ba4
#define SetEntryAnimation target_02011960
#define GetTouchPosition target_020059b4
#define gTouchInput target_020c97d8
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define InitTempoTiming target_020346e8
#define StopRecordPlayback target_021e3714
#define StopRecordVoices target_021e2bb4
#define BuildRecordBankPlaylist target_021e39ac
#define BuildRecordPlayOrder target_021e3be4
#define LoadPlaylistRecord target_021e2be8
#define DrawRecordCardLabels target_021e30b0
#define SetRecordBeatSpeed target_021e40bc
#define SetControlPositionAndRefresh target_0200ef44
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
#include "wwdiy/record_player.h"
#pragma always_inline on

extern "C" void PlaySoundEffect(void *, int);
extern "C" void SetEntryAnimation(void *, int, int);
extern "C" int GetAbsoluteX(RecordSprite *);
extern "C" int GetAbsoluteY(RecordSprite *);
extern "C" void MoveWidgetToAbsolutePositionAlt(void *, int, int, int, int);
extern "C" void InitTempoTiming(MusicTiming *, int);
extern "C" void StopRecordPlayback(RecordPlayer *);
extern "C" void StopRecordVoices(RecordPlayer *);
extern "C" void BuildRecordBankPlaylist(RecordPlayer *, int);
extern "C" void BuildRecordPlayOrder(RecordPlayer *, int);
extern "C" int LoadPlaylistRecord(RecordPlayer *, int);
extern "C" void DrawRecordCardLabels(RecordPlayer *);
extern "C" void SetRecordBeatSpeed(RecordPlayer *);
extern "C" void SetControlPositionAndRefresh(void *, int, s16);
extern "C" u16 *GetTouchPosition(void *);
extern "C" SceneCallback gRecordPlayerCallbacks[];
extern "C" u8 gTouchInput[];

/* Press handler of the bank row's tabs (banks[0] all banks, banks[1-10]
 * the discs; a disc of a bank that is not set up does nothing). Chooses the
 * bank: moves the cursor there, stops playback, resets the list, builds
 * the playlist and order when the choice changed, loads the first record
 * and fills the card, numbers the discs by their play position and moves
 * the play marker. On a disc it also starts dragging it
 * (RECORD_CB_DRAG_BANK every frame, RECORD_CB_DROP_BANK on release). */
extern "C" void SelectRecordBank(RecordPlayer *player, RecordSprite *tab) {
  int idx = tab->id;
  if (idx != RECORD_BANK_ALL && player->recordBanks[idx - RECORD_BANK_DISC].source == -1)
    return;
  int same = 0;
  if (player->selectedBank == idx)
    same = 1;
  if (!same || idx != RECORD_BANK_ALL)
    PlaySoundEffect(player->sound, RECORD_SOUND_BANK);
  player->selectedBank = idx;
  if (idx == RECORD_BANK_ALL)
    SetEntryAnimation(&player->banks[RECORD_BANK_CURSOR], 0, 0);
  else
    SetEntryAnimation(&player->banks[RECORD_BANK_CURSOR], 0, 1);
  int x = GetAbsoluteX(tab);
  int y = GetAbsoluteY(tab);
  MoveWidgetToAbsolutePositionAlt(&player->banks[RECORD_BANK_CURSOR], x, y, 8, 4);
  InitTempoTiming(&player->timing, 0);
  StopRecordPlayback(player);
  StopRecordVoices(player);
  player->current = 0;
  player->unknown11928 = 0;
  player->scroll = 0;
  player->scrollTarget = 0;
  player->scrollFrames = 0;
  player->scrollFrom = player->scroll;
  player->firstRow = 0;
  for (int i = 0; i < RECORD_ROW_WIDGETS; i++)
    player->rowItems[i] = i;
  if (!same) {
    BuildRecordBankPlaylist(player, player->selectedBank);
    BuildRecordPlayOrder(player, player->shuffle);
  }
  if (LoadPlaylistRecord(player, player->order[player->current])) {
    DrawRecordCardLabels(player);
    player->timing.option = (u8)player->record->song.option;
    int bpm = (u8)player->record->song.tempo;
    /* Never true: the tempo is read unsigned. */
    if (bpm == -1)
      bpm = RECORD_DEFAULT_BPM;
    else
      bpm = bpm * 10 + 0x3c;
    player->timing.bpm = bpm;
    SetRecordBeatSpeed(player);
  }
  for (int i = 0; i < RECORD_BANKS; i++) {
    int position = player->recordBanks[i].position;
    /* banks[RECORD_BANK_DISC + i].priority, addressed as bytes as the
     * retail code does; the member access compiles differently. */
    if (position >= 0)
      *((u8 *)player + (i + RECORD_BANK_DISC) * RECORD_SPRITE_SIZE +
        RECORD_PLAYER_BANK_PRIORITY_OFFSET) = position + 1;
  }
  int scroll = player->scroll;
  int row = player->order[player->current];
  SetControlPositionAndRefresh(&player->list[RECORD_LIST_PLAY_MARKER], RECORD_MARKER_X,
                  (s16)((row - scroll / RECORD_ROW_HEIGHT) * RECORD_ROW_HEIGHT + RECORD_LIST_TOP -
                        scroll % RECORD_ROW_HEIGHT));
  if (idx != RECORD_BANK_ALL) {
    RECORD_SET_CALLBACK(tab->release, RECORD_CB_DROP_BANK);
    RECORD_SET_CALLBACK(tab->step, RECORD_CB_DRAG_BANK);
    player->touchX = GetTouchPosition(gTouchInput)[0];
    player->touchY = GetTouchPosition(gTouchInput)[1];
    player->bankX = tab->x;
    player->bankY = tab->y;
    player->banks[idx].priority = 0;
    PlaySoundEffect(player->soundB, RECORD_SOUND_BANK_GRAB);
  }
}
