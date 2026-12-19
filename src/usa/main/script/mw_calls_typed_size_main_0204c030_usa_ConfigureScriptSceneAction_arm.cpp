/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PrepareSceneForScript main_0204c030_usa_ConfigureScriptSceneAction
#define gGraphicsLastTool target_020c0b5c
#define gEditLock target_021a2c24
#define gGraphicsEditColor target_021a2b78
#define gGraphicsColorPage target_021a2bb4
#define gGraphicsEditFrame target_021a2c88
#define gSaveManager target_021a2d24
#define LoadWholeCreation target_0202be60
#define ResetPlayGlobals target_0204c464
#define gMusicEditPatternIndex target_021a2bac
#define gGraphicsEditObject target_021a2bcc
#define gPlayMode target_021a2c38
#define gMusicEditSong target_021a2c50
#define gGraphicsEditAnimation target_021a2c8c
#define gSaveWriteRecord target_021cb850
#define GetBuiltinGameBPath target_0202d284
#define EraseObjectFrameRect target_0202cfec
#define MarkGamePartPainted target_0202ed64
#define gShopEntryHome target_021a2b67
#define gGraphicsPartY target_021a2b8c
#define gShopEntryBooth target_021a2b94
#define gShopEntryMessage target_021a2b98
#define gGraphicsMenuAnimation target_021a2ba0
#define gGraphicsPartHeight target_021a2bc0
#define gGraphicsPartX target_021a2bc4
#define gShopEntryMode target_021a2c60
#define gGraphicsMenuObject target_021a2c64
#define gGraphicsObjectExisted target_021a2c68
#define gGraphicsPartWidth target_021a2c84
#define gShipKind target_021a2c90
#define gGraphicsEditTarget target_021a2c94
#define gShipPlaced target_021a2ca0
#define gShipShowIntro target_020c0b54
#define gShopFreshEntry target_020c0b55
#define gWorkCreation target_021b5d24
#define gWorkCreationBody target_021b5e24
#define gTypeInfoIMenuBase target_020c165c
/* NAMES END */
#include "wwdiy/graphics_editor.h"
#include "wwdiy/microgame_play.h"
#include "wwdiy/save.h"
#include "wwdiy/scene_manager.h"
#include "wwdiy/script_commands.h"

#define gLessonWork gWorkCreation      /* gSaveManager's second work buffer */
#define gLessonWorkSong gWorkCreationBody  /* the record in it: option, tempo, ... (MusicSong) */
#define gMusicEditGame target_021a2be8
#define gMusicEditOption target_021a2c40
#define gMusicEditTempo target_020c0b60
/* gEditLock as the makers test it (docs/game_menus.md, "The edit lock"). */
#define EDIT_LOCK_JOB 2
#define EDIT_LOCK_LESSON 3
#define TOOL_PEN 1                       /* gGraphicsLastTool, probably */
#define LOAD_BUILTIN_T 4                 /* LoadWholeCreation: a lesson's own creation */
#define MESSAGE_MONSTER 0x340006         /* "MONSTER", the name of the part to paint */
enum ScriptSong { SONG_NONE = 0, SONG_OF_WORK = 1 };
enum ScriptPlay { PLAY_LESSON_GAME = 0, PLAY_WORK_GAME = 1 };
extern "C" {
extern u8 gLessonWork[], gLessonWorkSong[], gSaveManager[];
extern void *gSaveWriteRecord;
int GetBuiltinGameBPath(int, int);
void EraseObjectFrameRect(void *, int, int, int, int, int, int, int),
    MarkGamePartPainted(void *, int), ResetPlayGlobals(),
    LoadWholeCreation(u8 *, u8 *, int, int, int);
extern u8 target_021a2b63;
extern u8 gShopEntryHome;
extern u8 target_021a2b68;
extern u8 target_021a2b75;
extern short gGraphicsEditColor;
extern int gGraphicsPartY;
extern int gShopEntryBooth;
extern int gShopEntryMessage;
extern int gGraphicsMenuAnimation;
extern int gMusicEditPatternIndex;
extern int gGraphicsColorPage;
extern int target_021a2bbc;
extern int gGraphicsPartHeight;
extern int gGraphicsPartX;
extern int gGraphicsEditObject;
extern u8 *target_021a2be8;
extern int gEditLock;
extern int gPlayMode;
extern int target_021a2c40;
extern u8 *gMusicEditSong;
extern int gShopEntryMode;
extern int gGraphicsMenuObject;
extern int gGraphicsObjectExisted;
extern int gGraphicsPartWidth;
extern int gGraphicsEditFrame;
extern int gGraphicsEditAnimation;
extern int gShipKind;
extern int gGraphicsEditTarget;
extern int gShipPlaced;
extern u8 gShipShowIntro;
extern u8 gShopFreshEntry;
extern u8 target_020c0b56;
extern short gGraphicsLastTool;
extern int target_020c0b60;
extern int target_020c0b6c;
}

/* Sets the global variables that the next screen starts from, before a script
 * changes to it (ScriptCmdChangeScene); without this they would be what the player
 * left there. `mode` is the enum SceneMode of the screen and `option`, `value` and
 * `extra` are the command's other operands: for the paint screen what to paint
 * (enum GraphicsEditTarget: 1 an animation of object `value`, 2 comic panel
 * `value`, 4 an empty 64 x 64 "MONSTER" for the demo of the first job), for the music editor
 * the song and its pattern, for the play scene which game. gEditLock 3 tells
 * the editors that this is a lesson. */
extern "C" void PrepareSceneForScript(EventProc *proc, int mode, int option, int value, u8 extra) {
  SCENE_AS(SceneBase, scene, proc, gTypeInfoIMenuBase);
  if (scene) {
    gEditLock = EDIT_LOCK_LESSON;
    switch (mode) {
    case SCENE_MODE_PAINT:
      gGraphicsEditTarget = option;
      gGraphicsLastTool = TOOL_PEN;
      gGraphicsEditColor = 0;
      gGraphicsColorPage = 0;
      switch (option) {
      case GRAPHICS_EDIT_OBJECT:
        gGraphicsEditObject = value;
        gGraphicsEditAnimation = extra;
        gGraphicsEditFrame = 0;
        break;
      case GRAPHICS_EDIT_COMIC_PANEL:
        gGraphicsEditFrame = value;
        break;
      case GRAPHICS_EDIT_OBJECT_PART:
        gEditLock = EDIT_LOCK_JOB;
        gGraphicsPartX = 0;
        gGraphicsPartY = 0;
        gGraphicsPartWidth = 8;
        gGraphicsPartHeight = 8;
        target_021a2b63 = 0;
        gGraphicsEditObject = 0;
        gGraphicsEditAnimation = 0;
        gGraphicsEditFrame = 0;
        target_021a2bbc = MESSAGE_MONSTER;
        target_020c0b6c = GetBuiltinGameBPath(SAVE_KIND_GAME, 0);
        {
          void *volatile *manager = &gSaveWriteRecord;
          EraseObjectFrameRect(*manager, 0, 0, 0, 0, 0, 64, 64);
          MarkGamePartPainted(*manager, 0);
        }
        break;
      }
      break;
    case SCENE_MODE_OBJECT_EDITOR:
      gGraphicsObjectExisted = option;
      gGraphicsMenuObject = value;
      gGraphicsMenuAnimation = 0;
      gGraphicsLastTool = TOOL_PEN;
      gGraphicsEditColor = 0;
      gGraphicsColorPage = 0;
      break;
    case SCENE_MODE_GAME_MUSIC:
      switch (option) {
      case SONG_NONE:
        gMusicEditGame = 0;
        gMusicEditSong = 0;
        gMusicEditPatternIndex = 0;
        gMusicEditOption = 0;
        gMusicEditTempo = -1;
        break;
      case SONG_OF_WORK: {
        u8 *work = gLessonWork;
        u8 *song = gLessonWorkSong;
        int tempo = work[SAVE_HEADER_SIZE + 1];
        int songOption = song[0];
        gMusicEditGame = work;
        gMusicEditSong = song;
        gMusicEditOption = songOption;
        gMusicEditTempo = tempo;
        gMusicEditPatternIndex = value;
        break;
      }
      }
      break;
    case SCENE_MODE_GAME_MAKER:
      gGraphicsLastTool = TOOL_PEN;
      gGraphicsEditColor = 0;
      gGraphicsColorPage = 0;
      break;
    case SCENE_MODE_RECORD_MAKER:
      target_021a2b75 = 0;
      break;
    case SCENE_MODE_COMIC_MAKER:
      gGraphicsLastTool = TOOL_PEN;
      gGraphicsEditColor = 0;
      gGraphicsColorPage = 0;
      break;
    case SCENE_MODE_SHOP:
      gShopEntryMode = 0;
      gShopEntryBooth = 0;
      gShopEntryMessage = 0;
      gShopFreshEntry = 1;
      gShopEntryHome = 0;
      target_020c0b56 = 1;
      target_021a2b68 = 0;
      break;
    case SCENE_MODE_SHIP:
      gShipKind = option;
      gShipPlaced = 0;
      gShipShowIntro = 1;
      break;
    case SCENE_MODE_PLAY:
      switch (option) {
      case PLAY_LESSON_GAME:
        LoadWholeCreation(gSaveManager, gLessonWork, SAVE_KIND_GAME, LOAD_BUILTIN_T, value);
        ResetPlayGlobals();
        gPlayMode = PLAY_MODE_UNTIL_WON;
        break;
      case PLAY_WORK_GAME:
        ResetPlayGlobals();
        gPlayMode = PLAY_MODE_11;
        break;
      }
      break;
    }
  }
}
