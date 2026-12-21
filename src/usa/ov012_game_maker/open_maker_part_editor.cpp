typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern struct { u8 pad[MAKER_GAME_OFFSET]; u8 *game; } gSaveManagerHigh;
/* OpenMakerPartEditor_bss_0219f0e3: data_0219f010[MAKER_SYSTEM_BUSY], linked as a symbol of
 * its own. */
extern u8 target_0219f0e3;
extern u8 *MAKER_GAME_SYMBOL, *gMusicEditSong;
/* The music editor's session (ov018): the game whose song is edited, its
 * edit statistics (GAME_EDIT_STATS), and two values set to 0 and -1. */
extern u8 *gMusicEditGame, *target_021a2c4c;
extern int gMakerArtItem, gGraphicsEditTarget, gGraphicsObjectExisted, gGraphicsMenuObject, gEditLock,
    gGraphicsMenuAnimation, gMusicEditPatternIndex, gMusicEditOption, gMusicEditTempo;
void RequestSceneMode(void *manager, int mode), StartGameBackground(u8 *game),
    CreateMicrogameObject(u8 *game, int object, int), StopSongPreview(MicrogameMaker *scene, MakerWidget *button),
    MarkGamePatternEdited(u8 *game, int);
int IsObjectSlotUsed(u8 *game, int object);
unsigned short GetFreeObjectTileCount(u8 *game);
}

/* GAME_EDIT_STATS of wwdiy/microgame.h. */
#define MAKER_GAME_EDIT_STATS 0xea6c

/* Opens the editor of the part shown once the screen has faded out
 * (callback 114, probably set by the edit button): on the art tab the
 * paint screen for the background (StartGameBackground runs first) or
 * the object screen for an object, which is created when unused and free
 * capacity is left (read only: no animation chosen); on the music tab the
 * music editor on the game's song; on the assembly tab the rule editor.
 * Clears the system busy byte before and after. */
extern "C" void OpenMakerPartEditor(MicrogameMaker *scene) {
  u8 *busy = &target_0219f0e3;
  *busy = 0;
  switch (scene->tabGroup.selected) {
  case MAKER_TAB_ART:
    if (!gMakerArtItem) {
      RequestSceneMode(scene->base.manager, MAKER_SCENE_PAINT);
      gGraphicsEditTarget = 0;
      StartGameBackground(gSaveManagerHigh.game);
    } else {
      u8 **game = &MAKER_GAME_SYMBOL;
      if (IsObjectSlotUsed(*game, gMakerArtItem - 1) || GetFreeObjectTileCount(*game)) {
        RequestSceneMode(scene->base.manager, MAKER_SCENE_OBJECT);
        if (IsObjectSlotUsed(*game, gMakerArtItem - 1)) {
          gGraphicsObjectExisted = 1;
        } else {
          CreateMicrogameObject(*game, gMakerArtItem - 1, 0);
          gGraphicsObjectExisted = 0;
        }
        gGraphicsMenuObject = gMakerArtItem - 1;
        gGraphicsMenuAnimation = -(gEditLock == MAKER_EDIT_READ_ONLY);
      }
    }
    break;
  case MAKER_TAB_MUSIC: {
    StopSongPreview(scene, 0);
    RequestSceneMode(scene->base.manager, MAKER_SCENE_MUSIC);
    /* Through a byte pointer: `&MAKER_GAME_SYMBOL` alone compiles differently. */
    u8 **game = (u8 **)((u8 *)&MAKER_GAME_SYMBOL + 0);
    MarkGamePatternEdited(*game, 0);
    gMusicEditGame = *game;
    gMusicEditSong = *game + MAKER_GAME_SONG;
    target_021a2c4c = *game + MAKER_GAME_EDIT_STATS;
    gMusicEditPatternIndex = 0;
    gMusicEditOption = 0;
    gMusicEditTempo = -1;
    break;
  }
  case MAKER_TAB_ASSEMBLY:
    RequestSceneMode(scene->base.manager, MAKER_SCENE_ASSEMBLY);
    break;
  }
  *busy = 0;
}
