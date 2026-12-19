/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChooseMakerCategory ov008_021e030c_usa_LaunchSelectedRecordCategory
#define PlaySoundEffectAlt target_02005bb0
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gSound target_020ca010
#define gGraphicsColorPage target_021a2bb4
#define gGraphicsLastTool target_020c0b5c
#define gGraphicsEditColor target_021a2b78
#define ActivateButtonAndPlaySound target_02037bd4
#define ResetMenuSoundState target_02005f8c
#define StartDisplayFade target_02012198
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
/* SaveRecord.gameMakerOpen (wwdiy/save.h): per kind, nonzero once the save
 * allows making it. */
extern u8 target_021a33da[];
extern u8 gSound[];   /* probably the menu music player */
extern u8 target_0219f010[];   /* a main binary block (layout unknown) */
extern int gGraphicsColorPage;
extern short gGraphicsLastTool, gGraphicsEditColor;
void ActivateButtonAndPlaySound(MakerMatic *, MakerMaticSprite *, int, int, int), ResetMenuSoundState(u8 *, int),
    PlaySoundEffectAlt(u8 *, int), MoveWidgetToAbsolutePositionAlt(MakerMaticSprite *, int, int, int, int),
    StartDisplayFade(SceneFade *, int, int, int, int);
}
/* Sound played on sounds[1] when a kind is chosen (PlaySoundEffectAlt). */
#define MAKERMATIC_SOUND_LEAVE_CATEGORY 16

/* Press handler of the category buttons: if the save allows the chosen
 * kind, its button and the cursor fly up off the screen, the screen fades
 * out into the slot screen (MAKERMATIC_CB_OPEN_SLOTS), the graphics tools
 * are reset and the music fades. */
extern "C" void ChooseMakerCategory(MakerMatic *scene, MakerMaticSprite *button) {
  ActivateButtonAndPlaySound(scene, button, 0, 1, 0);
  if (target_021a33da[gMakerMaticKind]) {
    MoveWidgetToAbsolutePositionAlt((MakerMaticSprite *)((u8 *)scene->categories + gMakerMaticKind * MAKERMATIC_SPRITE_SIZE), 128, -48, 16, 4);
    MoveWidgetToAbsolutePositionAlt(&scene->categories[MAKERMATIC_CATEGORY_CURSOR], 128, -48, 16, 4);
    /* Indexed from the array start as bytes: scene->categories[kind]
     * compiles with the 0x2C folded into the base. */
    ((MakerMaticSprite *)((u8 *)scene + MAKERMATIC_OFFSET(categories)))[gMakerMaticKind].active = 0;
    scene->categories[MAKERMATIC_CATEGORY_CURSOR].active = 0;
    StartDisplayFade(&scene->fade, SCENE_FADE_OUT, 16, 8, 1);
    MAKERMATIC_SET_CALLBACK(scene->fade.done, MAKERMATIC_CB_OPEN_SLOTS);
    gGraphicsLastTool = 1;
    gGraphicsEditColor = 0;
    gGraphicsColorPage = 0;
    ResetMenuSoundState(gSound, MAKERMATIC_MUSIC_FADE_FRAMES);
    PlaySoundEffectAlt(scene->sounds[1], MAKERMATIC_SOUND_LEAVE_CATEGORY);
    *(int *)(target_0219f010 + 216) = 0;
    target_0219f010[211] = 0;
  }
}
