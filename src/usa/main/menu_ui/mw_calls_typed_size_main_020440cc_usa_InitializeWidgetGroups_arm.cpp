/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpTutorialBalloon main_020440cc_usa_InitializeWidgetGroups
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimParams target_020118bc
#define InitTutorialBalloonCanvases target_0204436c
#define SetUpTutorialBalloon_data_020b8118 target_020b8118
#define SetUpTutorialBalloon_data_020b8158 target_020b8158
#define SetUpTutorialBalloon_data_020b8198 target_020b8198
#define SetUpTutorialBalloon_data_020b81d8 target_020b81d8
#define SetUpTutorialBalloon_data_020b8218 target_020b8218
#define SetUpTutorialBalloon_data_020b8258 target_020b8258
#define SetUpTutorialBalloon_data_020b82d8 target_020b82d8
#define LinearInterpolate target_0200c4b8
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
/* The sprite's virtual slot 14: takes its layout record and receiver
 * (probably AttachSpriteWidgetToVector's per-sprite setup). */
struct Widget {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void setup(const MenuLayout *, TutorialBalloon *);
};
extern "C" {
/* Layout records of the speakers, the body, nextIcon, sprite918, the
 * pointer's sprites and spritesF18. */
extern const MenuLayout SetUpTutorialBalloon_data_020b8118[], SetUpTutorialBalloon_data_020b8158[], SetUpTutorialBalloon_data_020b8198[],
    SetUpTutorialBalloon_data_020b81d8[], SetUpTutorialBalloon_data_020b8218[], SetUpTutorialBalloon_data_020b8258[], SetUpTutorialBalloon_data_020b82d8[];
void SetControlVisibility(void *, int), SetSpriteAnimParams(MenuSprite *, int, int, int),
    InitTutorialBalloonCanvases(TutorialBalloon *);
int LinearInterpolate(int, int, int, int, int);
}

/* Sets up the tutorial balloon's sprites from the sprite files (palette,
 * characters, first tile) and their layout records, all hidden: the panel
 * at (0, 0) with the speakers (ids 0 and 1), the balloon at the y that goes
 * with the panel's, the pointer, and group E40. Every list runs its
 * callbacks on the balloon. Then the canvases (InitTutorialBalloonCanvases). */
extern "C" void SetUpTutorialBalloon(TutorialBalloon *balloon, int palette,
                                                         int characters,
                                                         int firstTile) {
  balloon->panel.x = 0;
  balloon->panel.y = 0;
  SetControlVisibility(&balloon->panel, 0);
  balloon->panel.receiver = balloon;
  SetSpriteAnimParams(&balloon->leftSpeaker, palette, characters, firstTile);
  ((Widget *)&balloon->leftSpeaker)->setup(SetUpTutorialBalloon_data_020b8118, balloon);
  SetControlVisibility(&balloon->leftSpeaker, 0);
  balloon->leftSpeaker.id = BALLOON_SPEAKER_LEFT;
  SetSpriteAnimParams(&balloon->rightSpeaker, palette, characters, firstTile);
  ((Widget *)&balloon->rightSpeaker)->setup(SetUpTutorialBalloon_data_020b8158, balloon);
  SetControlVisibility(&balloon->rightSpeaker, 0);
  balloon->rightSpeaker.id = BALLOON_SPEAKER_RIGHT;
  int y = LinearInterpolate(0, BALLOON_PANEL_Y_MIN, BALLOON_PANEL_Y_MAX, BALLOON_Y_MIN, BALLOON_Y_MAX);
  balloon->balloon.x = 0;
  balloon->balloon.y = y;
  balloon->balloon.receiver = balloon;
  SetSpriteAnimParams(&balloon->body, palette, characters, firstTile);
  ((Widget *)&balloon->body)->setup(SetUpTutorialBalloon_data_020b8198, balloon);
  SetControlVisibility(&balloon->body, 0);
  SetSpriteAnimParams(&balloon->nextIcon, palette, characters, firstTile);
  ((Widget *)&balloon->nextIcon)->setup(SetUpTutorialBalloon_data_020b81d8, balloon);
  SetControlVisibility(&balloon->nextIcon, 0);
  SetSpriteAnimParams(&balloon->sprite918, palette, characters, firstTile);
  ((Widget *)&balloon->sprite918)->setup(SetUpTutorialBalloon_data_020b8218, balloon);
  SetControlVisibility(&balloon->sprite918, 0);
  balloon->pointer.receiver = balloon;
  SetControlVisibility(&balloon->pointer, 0);
  for (int i = 0; i < 2; ++i) {
    MenuSprite *sprite = &balloon->pointerSprites[i];
    SetSpriteAnimParams(sprite, palette, characters, firstTile);
    ((Widget *)sprite)->setup(&SetUpTutorialBalloon_data_020b8258[i], balloon);
  }
  balloon->groupE40.x = 0;
  balloon->groupE40.y = 0;
  balloon->groupE40.receiver = balloon;
  SetControlVisibility(&balloon->groupE40, 0);
  for (int i = 0; i < 3; ++i) {
    MenuSprite *sprite = &balloon->spritesF18[i];
    SetSpriteAnimParams(sprite, palette, characters, firstTile);
    ((Widget *)sprite)->setup(&SetUpTutorialBalloon_data_020b82d8[i], balloon);
  }
  InitTutorialBalloonCanvases(balloon);
}
