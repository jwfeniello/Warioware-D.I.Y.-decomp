/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResumeMicrogameMaker ov012_021dfd4c_usa_Function
#define SetUpMicrogameMaker target_021e00d8
#define gSaveManagerHigh target_021cad24
#define gWorkCreation target_021b5d24
#define StartMakerObjectImport target_021e4774
#define MI_CpuCopy8 target_020956d8
#define gNoCallback target_020bfc00
#define IsCreationHeaderValid target_0202da58
#define AskImportMakerBackground target_021e5844
#define DrawSongOverviewNotes target_021e8c5c
#define UpdateSongOverviewMarks target_021e914c
#define DrawCreationModeBackgrounds target_021e787c
#define RefreshMakerPartButtons target_021e7c8c
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptSingleA target_02038514
#define PlaySoundEffect target_02005ba4
#define StartDisplayFade target_02012198
#define gSaveWorkBuffer target_021a5d24
#define ResumeMicrogameMaker_bss_021a8d24 target_021a8d24
#define ResumeMicrogameMaker_bss_021b1685 target_021b1685
#define ResumeMicrogameMaker_bss_021a5e2b target_021a5e2b
#define gMessageBank target_021a2760
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/music.h"

union Pair {
  struct {
    u32 a;
    u32 b;
  };
  u32 w[2];
};

extern "C" {
int IsCreationHeaderValid(void *);
void SetUpMicrogameMaker(void *);
void AskImportMakerBackground(void *);
void StartMakerObjectImport(void *);
void MI_CpuCopy8(void *, void *, int);
void DrawSongOverviewNotes(void *);
void UpdateSongOverviewMarks(void *);
void DrawCreationModeBackgrounds(void *);
void RefreshMakerPartButtons(void *);
int GetMessageString(void *, int);
void SizePromptToText(void *, void *, int, int, int, int, int, int);
void ShowPromptSingleA(void *, Pair, Pair);
void PlaySoundEffect(void *, int);
void StartDisplayFade(void *, int, int, int, int);

extern u8 gMakerImporting[];
/* gSaveManager.workBuffers[0] (wwdiy/save.h): the copy an editor hands
 * back. Its byte 0x3101 (GAME_NO_BACKGROUND) and the pattern of its song are
 * also addressed directly. */
extern u8 gSaveWorkBuffer[];
extern u8 ResumeMicrogameMaker_bss_021a8d24[];   /* workBuffers[0] + 0x3000 */
extern u8 ResumeMicrogameMaker_bss_021b1685[];   /* workBuffers[0] + MAKER_GAME_PATTERN */
/* workBuffers[0] + 0x107: the patterns of a record's song (after its
 * 0x100-byte header), indexed by gMusicImportPattern. */
extern u8 ResumeMicrogameMaker_bss_021a5e2b[];
extern s32 gMakerTab;
extern s32 gMakerArtItem;
extern s32 gMakerObject;
extern s32 target_021a2c9c;
/* gSaveManagerHigh (wwdiy/save.h). */
struct SaveHigh {
  u8 pad[0xb0c];
  s32 loadKind;   /* 0xB0C SaveManager.loadKind */
  u8 pad2[0x1c];
  u8 *game;       /* 0xB2C SaveManager.writeRecord */
};
extern SaveHigh gSaveManagerHigh;
extern u8 *MAKER_GAME_SYMBOL;
extern u8 gWorkCreation[];   /* gSaveManager.workBuffers[1] */
extern u8 gMessageBank[];
extern Pair gNoCallback;
}

#define GAME (gSaveManagerHigh.game)

/* Starts the hub (the setup 021e00d8, then the fade in). Back from scene
 * 4 during an import (gMakerImporting) with a game chosen in
 * workBuffers[0]: on the art tab that game is shown (for the background
 * with byte 0x3101 cleared) and "Import the background from <game>?"
 * (021e5844) or the object picker (StartMakerObjectImport)
 * comes next; on the music tab the game in workBuffers[1] stays and gets
 * the chosen phrase (the game's pattern, or pattern gMusicImportPattern of a
 * record's song when loadKind is not 0), its notes are redrawn and "You
 * imported a phrase!" opens. Without a valid game the game in
 * workBuffers[1] is kept. */
extern "C" void ResumeMicrogameMaker(MicrogameMaker *scene) {
  if (gMakerImporting[0] != 0) {
    u8 *f = gSaveWorkBuffer;
    if (IsCreationHeaderValid(f) != 0) {
      switch (gMakerTab) {
      case MAKER_TAB_ART:
        if (gMakerArtItem == MAKER_ART_BACKGROUND) {
          GAME = f;
          ResumeMicrogameMaker_bss_021a8d24[0x101] = 0;
          SetUpMicrogameMaker(scene);
          AskImportMakerBackground(scene);
        } else {
          GAME = f;
          SetUpMicrogameMaker(scene);
          StartMakerObjectImport(scene);
        }
        break;
      case MAKER_TAB_MUSIC: {
        if (gSaveManagerHigh.loadKind == 0) {
          u8 **cb = &GAME;
          *cb = gWorkCreation;
          gMakerImporting[0] = 0;
          gMakerObject = gMakerArtItem - 1;
          SetUpMicrogameMaker(scene);
          MI_CpuCopy8(ResumeMicrogameMaker_bss_021b1685, *cb + MAKER_GAME_PATTERN, MUSIC_PATTERN_SIZE);
        } else {
          u8 **cb = &GAME;
          *cb = gWorkCreation;

          gMakerImporting[0] = 0;
          gMakerObject = gMakerArtItem - 1;
          SetUpMicrogameMaker(scene);
          MI_CpuCopy8(ResumeMicrogameMaker_bss_021a5e2b + target_021a2c9c * MUSIC_PATTERN_SIZE, *cb + MAKER_GAME_PATTERN, MUSIC_PATTERN_SIZE);
        }
        DrawSongOverviewNotes(scene);
        UpdateSongOverviewMarks(scene);
        DrawCreationModeBackgrounds(scene);
        RefreshMakerPartButtons(scene);
        int str = GetMessageString(gMessageBank, MAKER_MSG_IMPORTED_PHRASE);
        SizePromptToText(scene, &scene->promptTiles, str, 0x260, 1, 0xb, 0xc, 0x14);
        Pair t = gNoCallback;
        ShowPromptSingleA(scene, t, t);
        PlaySoundEffect(scene->sound, MAKER_SOUND_IMPORTED);
        break;
      }
      }
    } else {
      GAME = gWorkCreation;
      gMakerImporting[0] = 0;
      gMakerObject = gMakerArtItem - 1;
      SetUpMicrogameMaker(scene);
    }
  } else {
    SetUpMicrogameMaker(scene);
  }
  StartDisplayFade(&scene->fade, 1, 0x10, 1, 1);
  *(Pair *)&scene->fade.done = gNoCallback;
}
