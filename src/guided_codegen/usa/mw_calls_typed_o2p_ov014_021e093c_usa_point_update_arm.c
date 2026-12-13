/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyComicPanel target_021e23e4
#define PlaySoundEffect target_02005ba4
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
#define DrawComicPanelThumbnails target_021e1f4c
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef int s32;
typedef unsigned char u8;

/* A callback as two words: the function and the adjustment. */
typedef struct Callback { s32 function, adjust; } Callback;
extern s32 CopyComicPanel();
extern s32 gComicSelectedPanel;
extern Callback gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
extern void PlaySoundEffect();
extern void RestartControlAnimation();
extern void ActivateButtonAndPlaySound();
/* func_ov014_021e1f4c (not matched): draws the panels' thumbnails. */
extern void DrawComicPanelThumbnails();

/* The copy buttons' Paste (COMIC_CB_PASTE, proposed PasteComicPanel):
 * copies the panel being copied into the chosen one, redraws the
 * thumbnails, locks the scene's control and ends copying when its
 * animation ends (COMIC_CB_END_COPY_2), with a sound. */
void ov014_021e093c_usa_point_update(ComicHome *home, MenuSprite *button)
{
  ActivateButtonAndPlaySound(home, button, 0, 1, 0);
  CopyComicPanel(home, home->copySource, gComicSelectedPanel);
  DrawComicPanelThumbnails(home);
  RestartControlAnimation(&home->base.control, COMIC_CONTROL_FRAMES);
  {
      Callback onDone;
      onDone.function = gComicHomeCallbacks[COMIC_CB_END_COPY_2].function;
      onDone.adjust = gComicHomeCallbacks[COMIC_CB_END_COPY_2].adjust - SCENE_CALLBACK_ADJUST;
      *(Callback *)&home->base.control.done = onDone;
  }
  home->base.control.flags |= SCENE_CONTROL_LOCKED;
  *COMIC_WIDGET_ACTIVE_FLAGS(home) &= ~1;
  PlaySoundEffect(home->base.sounds[0], COMIC_SOUND_PANEL_ADDED);
}
