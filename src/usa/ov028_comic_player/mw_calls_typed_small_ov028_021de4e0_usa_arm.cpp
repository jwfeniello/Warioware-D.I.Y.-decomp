/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructComicText ov028_021de4e0_usa_call
#define ShowComicTitleControls ov028_021df4b4_usa_call
#define PlaySpritePressSound ov028_021df510_usa_call
#define SetControlVisibility target_0200ea20
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define gActiveMessageVtable target_020c07b4
#define ConstructDisplayContainer target_0200fe84
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/comic_player.h"
#include "wwdiy/staff_roll.h"

extern "C" {
extern void *gActiveMessageVtable[];
void ConstructDisplayContainer(void *);
void SetControlVisibility(void *, int);
void JumpObjectMotionToForwardEnd(MenuSprite *);
void PlaySoundEffect(void *, int);
}

/* Constructor of the text control of the title and the subtitle
 * (ComicText, seen here as StaffCaption, which has the same layout). */
extern "C" StaffCaption *ConstructComicText(StaffCaption *text) {
  ConstructDisplayContainer(text);
  text->vtable = gActiveMessageVtable;
  text->unknownD8 = 0;
  return text;
}

/* Back to the comic's title, before the first panel: the controls react
 * again, the title shows and the back and replay buttons move away. */
extern "C" void ShowComicTitleControls(ComicPlayer *scene) {
  scene->base.control.flags &= ~SCENE_CONTROL_LOCKED;
  SetControlVisibility(&scene->widget2B20, 1);
  SetControlVisibility(&scene->titleList, 1);
  JumpObjectMotionToForwardEnd(&scene->buttons[0]);
  JumpObjectMotionToForwardEnd(&scene->buttons[1]);
}

/* Plays the press sound of a button, which its layout record names, plus
 * `offset`; a record without a sound stays silent. */
extern "C" void PlaySpritePressSound(ComicPlayer *scene, MenuSprite *button, short offset) {
  int sound = button->layout->pressSound;
  if (sound != MENU_NO_SOUND)
    PlaySoundEffect(scene->base.sounds[0], (short)(sound + offset));
}
