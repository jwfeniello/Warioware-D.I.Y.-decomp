/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureScriptSceneAction main_0204c030_usa_ConfigureScriptSceneAction
#define gGraphicsEditColor target_021a2b78
#define gGraphicsColorPage target_021a2bb4
#define gGraphicsLastTool target_020c0b5c
#define gGraphicsEditFrame target_021a2c88
#define ResetScriptSceneActionGlobals target_0204c464
#define gMusicEditPatternIndex target_021a2bac
#define gGraphicsEditObject target_021a2bcc
#define gEditLock target_021a2c24
#define gPlayMode target_021a2c38
#define gMusicEditSong target_021a2c50
#define gGraphicsEditAnimation target_021a2c8c
#define gSaveManager target_021a2d24
#define GetBuiltinGameBPath target_0202d284
#define CopyObjectFrameTileRegion target_0202cfec
#define ClearSceneFlagIfAllowed target_0202ed64
#define LoadSaveRecordToBuffer target_0202be60
#define gGraphicsPartY target_021a2b8c
#define gGraphicsMenuAnimation target_021a2ba0
#define gGraphicsPartHeight target_021a2bc0
#define gGraphicsPartX target_021a2bc4
#define gGraphicsMenuObject target_021a2c64
#define gGraphicsObjectExisted target_021a2c68
#define gGraphicsPartWidth target_021a2c84
#define gGraphicsEditTarget target_021a2c94
#define DynamicCast target_020b6384
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_020c165c[], target_021b5d24[], target_021b5e24[],
    gSaveManager[];
extern void *target_021cb850;
int GetBuiltinGameBPath(int, int);
void CopyObjectFrameTileRegion(void *, int, int, int, int, int, int, int),
    ClearSceneFlagIfAllowed(void *, int), ResetScriptSceneActionGlobals(),
    LoadSaveRecordToBuffer(u8 *, u8 *, int, int, int);
extern u8 target_021a2b63;
extern u8 target_021a2b67;
extern u8 target_021a2b68;
extern u8 target_021a2b75;
extern short gGraphicsEditColor;
extern int gGraphicsPartY;
extern int target_021a2b94;
extern int target_021a2b98;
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
extern int target_021a2c60;
extern int gGraphicsMenuObject;
extern int gGraphicsObjectExisted;
extern int gGraphicsPartWidth;
extern int gGraphicsEditFrame;
extern int gGraphicsEditAnimation;
extern int target_021a2c90;
extern int gGraphicsEditTarget;
extern int target_021a2ca0;
extern u8 target_020c0b54;
extern u8 target_020c0b55;
extern u8 target_020c0b56;
extern short gGraphicsLastTool;
extern int target_020c0b60;
extern int target_020c0b6c;
}

extern "C" void
ConfigureScriptSceneAction(u8 *script, int action, int option,
                                             int value, u8 extra) {
  u8 *scene = *(u8 **)(script + 8);
  if (scene)
    scene = DynamicCast(scene, target_020c0544, target_020c165c, -1);
  if (scene) {
    gEditLock = 3;
    switch (action) {
    case 11:
      gGraphicsEditTarget = option;
      gGraphicsLastTool = 1;
      gGraphicsEditColor = 0;
      gGraphicsColorPage = 0;
      switch (option) {
      case 1:
        gGraphicsEditObject = value;
        gGraphicsEditAnimation = extra;
        gGraphicsEditFrame = 0;
        break;
      case 2:
        gGraphicsEditFrame = value;
        break;
      case 4:
        gEditLock = 2;
        gGraphicsPartX = 0;
        gGraphicsPartY = 0;
        gGraphicsPartWidth = 8;
        gGraphicsPartHeight = 8;
        target_021a2b63 = 0;
        gGraphicsEditObject = 0;
        gGraphicsEditAnimation = 0;
        gGraphicsEditFrame = 0;
        target_021a2bbc = 0x340006;
        target_020c0b6c = GetBuiltinGameBPath(0, 0);
        {
          void *volatile *manager = &target_021cb850;
          CopyObjectFrameTileRegion(*manager, 0, 0, 0, 0, 0, 64, 64);
          ClearSceneFlagIfAllowed(*manager, 0);
        }
        break;
      }
      break;
    case 14:
      gGraphicsObjectExisted = option;
      gGraphicsMenuObject = value;
      gGraphicsMenuAnimation = 0;
      gGraphicsLastTool = 1;
      gGraphicsEditColor = 0;
      gGraphicsColorPage = 0;
      break;
    case 12:
      switch (option) {
      case 0:
        target_021a2be8 = 0;
        gMusicEditSong = 0;
        gMusicEditPatternIndex = 0;
        target_021a2c40 = 0;
        target_020c0b60 = -1;
        break;
      case 1: {
        u8 *buffer = target_021b5d24;
        u8 *detail = target_021b5e24;
        int second = buffer[0x101];
        int first = detail[0];
        target_021a2be8 = buffer;
        gMusicEditSong = detail;
        target_021a2c40 = first;
        target_020c0b60 = second;
        gMusicEditPatternIndex = value;
        break;
      }
      }
      break;
    case 10:
      gGraphicsLastTool = 1;
      gGraphicsEditColor = 0;
      gGraphicsColorPage = 0;
      break;
    case 16:
      target_021a2b75 = 0;
      break;
    case 18:
      gGraphicsLastTool = 1;
      gGraphicsEditColor = 0;
      gGraphicsColorPage = 0;
      break;
    case 4:
      target_021a2c60 = 0;
      target_021a2b94 = 0;
      target_021a2b98 = 0;
      target_020c0b55 = 1;
      target_021a2b67 = 0;
      target_020c0b56 = 1;
      target_021a2b68 = 0;
      break;
    case 28:
      target_021a2c90 = option;
      target_021a2ca0 = 0;
      target_020c0b54 = 1;
      break;
    case 19:
      switch (option) {
      case 0:
        LoadSaveRecordToBuffer(gSaveManager, target_021b5d24, 0, 4, value);
        ResetScriptSceneActionGlobals();
        gPlayMode = 6;
        break;
      case 1:
        ResetScriptSceneActionGlobals();
        gPlayMode = 11;
        break;
      }
      break;
    }
  }
}
