/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginObjectFrameCreation ov017_021f8e94_usa_BeginObjectFrameCreation
#define gGraphicsMenuObject target_021a2c64
#define CreateObjectAnimation target_0202ed94
#define gSaveManagerHigh target_021cad24
#define gGraphicsMenuAnimation target_021a2ba0
#define gNoCallback target_020bfc00
#define GetFreeObjectTileCount target_0203135c
#define GetObjectFrameTileCount target_0203127c
#define GetObjectArtFrameCount target_02031458
#define PlaySoundEffect target_02005ba4
#define ShowSelectionPromptMessage target_02038ab8
#define ConfigurePromptWindow_02038514 target_02038514
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsMenuObject, gGraphicsMenuAnimation; /* object and animation chosen on the object screen */
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
unsigned short GetFreeObjectTileCount(u8 *), GetObjectFrameTileCount(u8 *, int);
int GetObjectArtFrameCount(u8 *, int, int); /* frame count of an animation, 0 when empty */
void PlaySoundEffect(GraphicsSound *, int),
    ShowSelectionPromptMessage(GraphicsObjectMenu *, int, GraphicsImageC *, int),
    ConfigurePromptWindow_02038514(GraphicsObjectMenu *, MemberCallbackRecord, MemberCallbackRecord),
    CreateObjectAnimation(u8 *, int, int),
    ActivateButtonAndPlaySound(GraphicsObjectMenu *, GraphicsWidget *, int, int, int);
}

/* Entries of the callback table. */
#define CALLBACK_ANIMATE_FRAME_CREATION 85 /* AnimateFrameCreationCost */
#define CALLBACK_REFRESH_VIEW 86            /* RefreshGraphicsView */
#define PROMPT_NO_ROOM_FOR_FRAME 0x100003
#define SOUND_REFUSE 3

/* Press handler (table entry 95). When the chosen animation is empty and
 * one frame of the object does not fit the free object tiles, refuses:
 * sound 3 and prompt 0x100003, closed with RefreshGraphicsView. Otherwise
 * makes the chosen animation the current one, creates it
 * (CreateObjectAnimation), presses the button and starts
 * AnimateFrameCreationCost as the per-frame callback from timer 0, with
 * the scene busy. */
extern "C" void BeginObjectFrameCreation(GraphicsObjectMenu *menu,
                                                            GraphicsWidget *button) {
  u8 **game = &gSaveManagerHigh.game;
  if (!GetObjectArtFrameCount(*game, gGraphicsMenuObject, menu->animation)) {
    u8 *save = *game;
    unsigned needed = GetObjectFrameTileCount(save, gGraphicsMenuObject);
    /* kept as a bool: a direct comparison in the if compiles differently */
    bool enough = (needed <= GetFreeObjectTileCount(save)) ? 1 : 0;
    if (!enough) {
      PlaySoundEffect(&menu->soundEffects, SOUND_REFUSE);
      ShowSelectionPromptMessage(menu, PROMPT_NO_ROOM_FOR_FRAME, &menu->tilemaps[1], 512);
      MemberCallbackRecord cb = target_02205524[CALLBACK_REFRESH_VIEW];
      cb.encodedThisAdjustment -= 112;
      ConfigurePromptWindow_02038514(menu, gNoCallback, cb);
      return;
    }
  }
  int animation = menu->animation;
  gGraphicsMenuAnimation = animation;
  CreateObjectAnimation(*game, gGraphicsMenuObject, animation);
  ActivateButtonAndPlaySound(menu, button, 0, 1, 0);
  menu->controlTimer = 0;
  MemberCallbackRecord cb = target_02205524[CALLBACK_ANIMATE_FRAME_CREATION];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)&menu->updateCallback = cb;
  menu->controlFlags |= GRAPHICS_SCENE_BUSY;
}
