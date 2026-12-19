/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_UpdateLevelUp ov023_021ebbac_usa_AnimateEndingCharacterSequence
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define SetSpriteAnimationIfChanged target_0200aa6c
#define LoadPaletteFromBuffer target_02007b0c
#define LoadCharacterGraphicsMemory target_02008a28
#define CopyWholeTilemap target_02008fac
#define PlaySoundIfEnabled target_02005b84
#define QueueObjCharData target_0200b1c0
#define ShowAshleySceneryStep target_021ed7c4
#define ShowAshleyFigureStep target_021ed69c
#define LinearInterpolate target_0200c4b8
#define PlaySoundEffect target_02005ba4
#define SetStageSpritePosition_ov023 target_021e920c
#define WasTouchPressed target_020059d8
#define gScreens target_020c94f4
#define gOamSystem target_021a0b70
#define gPlayMaxLives target_021a2c44
#define GetPaletteIndexForTarget target_02007eb0
#define gTouchInput target_020c97d8
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/ashley_stage.h"

extern "C" {
void PlaySoundIfEnabled(void *, int), PlaySoundEffect(void *, int),
    SetSpriteAnimationIfChanged(void *, int), SetSpriteAnimationIndex(void *, int),
    SetControlVisibility(void *, int), LoadPaletteFromBuffer(PaletteBuffer *, void *, int),
    QueueObjCharData(OamSystem *, int, void *, int, int),
    ShowAshleySceneryStep(AshleyStage *, int, AshleyStep *, int),
    ShowAshleyFigureStep(AshleyStage *, int, AshleyStep *, int),
    LoadCharacterGraphicsMemory(int, void *, int, int), CopyWholeTilemap(BgLayer *, int, BgLayer *),
    SetStageSpritePosition_ov023(SceneSprite *, short, short);
int WasTouchPressed(void *touchInput),  // nonzero: the screen is touched, probably
    GetPaletteIndexForTarget(int), LinearInterpolate(int, int, int, int, int);
}

#define BOUTIQUE_START 118
#define BOUTIQUE_END 358
#define BOUTIQUE_FADE_OUT 230          /* ticks after BOUTIQUE_START */

// Every frame of the level-up screen, one tick a frame: Ashley's name lights
// up over the forest; then "Ashley's Mask Boutique", where a touch makes her
// try on the next mask. A frightening one makes Red cower behind his "SALE"
// sign. After the last mask comes her face. Then the stage again, her name
// going dark.
extern "C" void AshleyStage_UpdateLevelUp(AshleyStage *stage, int time) {
  int brightness;
  int timer;
  int lastFace;
  int lastMask;
  int mask;
  int nextPhase;
  int newMask;
  int phase;
  int oldMask;
  int firstMask;
  int ticks;
  int boutiqueTicks;
  int backTicks;
  int newPlace;
  int i;
  int j;
  int k;
  int life;
  SceneSprite *book;

  phase = stage->levelUpPhase;
  ticks = STAGE_TICKS(time);
  brightness = 0;
  switch (phase) {
  case ASHLEY_LEVEL_UP_NAME:
    ShowAshleySceneryStep(stage, ticks, gAshleyIdleScenery, ASHLEY_IDLE_SCENERY_STEPS);
    ShowAshleyFigureStep(stage, ticks, gAshleyIdleFigure, ASHLEY_IDLE_FIGURE_STEPS);
    if (ticks >= 24) {
      SetSpriteAnimationIfChanged(stage->name.image, ASHLEY_MAIN_NAME_IN);
      SetControlVisibility(&stage->name, 1);
    }
    if (ticks >= 108) {
      SetSpriteAnimationIfChanged(stage->name.image, ASHLEY_MAIN_NAME_OUT);
      brightness = LinearInterpolate(ticks, 108, 119, 0, STAGE_BLACK);
    }
    break;
  case ASHLEY_LEVEL_UP_BOUTIQUE:
    boutiqueTicks = ticks - BOUTIQUE_START;
    timer = stage->maskTimer - 1;
    stage->maskTimer = timer;
    if (timer <= 0) {
      stage->maskTimer = 0;
      SetControlVisibility(&stage->oldMask, 0);
      SetControlVisibility(&stage->boutiqueHands, 0);
    } else if (timer <= ASHLEY_MASK_APPEARS) {
      mask = stage->masksShown;
      if (mask >= stage->maskCount) {
        // That was the last mask: her face.
        lastFace = stage->lastFace;
        switch (lastFace) {
        case 0:
          SetControlVisibility(&stage->mask, 0);
          break;
        case 1:
          SetSpriteAnimationIfChanged(stage->mask.image, ASHLEY_BOUTIQUE_FACE_1);
          stage->mask.x = 135;
          stage->mask.y = 103;
          break;
        default:
          SetSpriteAnimationIfChanged(stage->mask.image, ASHLEY_BOUTIQUE_FACE_2);
          stage->mask.x = 134;
          stage->mask.y = 116;
          break;
        }
        lastMask = stage->masks[stage->maskCount - 1];
        if (ASHLEY_MASK_IS_SCARY(lastMask)) {
          SetSpriteAnimationIfChanged(stage->boutiqueRed.image, ASHLEY_BOUTIQUE_RED_CRIES);
        } else {
          SetSpriteAnimationIfChanged(stage->boutiqueRed.image, ASHLEY_BOUTIQUE_RED_LAUGHS);
        }
      } else {
        SetSpriteAnimationIndex(stage->mask.image,
                                (short)(stage->masks[mask] + ASHLEY_BOUTIQUE_MASK_0));
        newPlace = stage->masks[stage->masksShown];
        stage->mask.x = gAshleyMaskPlaces[newPlace].x;
        stage->mask.y = gAshleyMaskPlaces[newPlace].y;
        newMask = stage->masks[stage->masksShown];
        if (ASHLEY_MASK_IS_SCARY(newMask)) {
          SetSpriteAnimationIfChanged(stage->boutiqueRed.image, ASHLEY_BOUTIQUE_RED_COWERS);
        }
      }
      SetSpriteAnimationIndex(
          stage->oldMask.image,
          (short)(stage->masks[stage->masksShown - 1] + ASHLEY_BOUTIQUE_MASK_0));
      oldMask = stage->masks[stage->masksShown - 1];
      stage->oldMask.x = gAshleyOldMaskPlaces[oldMask].x;
      stage->oldMask.y = gAshleyOldMaskPlaces[oldMask].y;
      SetControlVisibility(&stage->oldMask, 1);
    } else {
      SetControlVisibility(&stage->oldMask, 0);
    }
    if ((WasTouchPressed(&gTouchInput) != 0) &&
        (stage->maskTimer == 0) &&
        (stage->masksShown < stage->maskCount)) {
      SetSpriteAnimationIndex(stage->boutiqueArms.image, ASHLEY_BOUTIQUE_ARMS_MOVE);
      SetSpriteAnimationIndex(stage->boutiqueHands.image, ASHLEY_BOUTIQUE_HANDS);
      SetControlVisibility(&stage->boutiqueHands, 1);
      stage->maskTimer = ASHLEY_MASK_CHANGE_FRAMES;
      stage->masksShown = (stage->masksShown + 1);
      PlaySoundEffect(stage->sound, ASHLEY_SOUND_MASK);
    }
    if (boutiqueTicks >= BOUTIQUE_FADE_OUT) {
      brightness = 0 - ((boutiqueTicks - BOUTIQUE_FADE_OUT) * 8);
    }
    break;
  case ASHLEY_LEVEL_UP_BACK:
    backTicks = ticks + 0xFFFFFE9A;  // - BOUTIQUE_END
    ShowAshleySceneryStep(stage, backTicks, gAshleyIdleScenery, ASHLEY_IDLE_SCENERY_STEPS);
    ShowAshleyFigureStep(stage, backTicks, gAshleyIdleFigure, ASHLEY_IDLE_FIGURE_STEPS);
    if (ticks >= 361) {
      SetSpriteAnimationIfChanged(stage->name.image, ASHLEY_MAIN_NAME_OUT);
      SetControlVisibility(&stage->name, 1);
    }
    if (backTicks <= 11) {
      brightness = LinearInterpolate(backTicks, 0, 11, STAGE_BLACK, 0);
    }
    break;
  }
  // On to the next phase.
  nextPhase = stage->levelUpPhase;
  switch (nextPhase) {
  case ASHLEY_LEVEL_UP_NAME:
    if (ticks >= BOUTIQUE_START) {
      i = 0;
      do {
        SetControlVisibility(&stage->scoreDigits[i], 0);
        i += 1;
      } while (i < STAGE_SCORE_DIGITS);
      j = 0;
      do {
        SetControlVisibility(&stage->books[j], 0);
        j += 1;
      } while (j < STAGE_MAX_LIVES);
      SetControlVisibility(&stage->red, 0);
      SetSpriteAnimationIndex(stage->name.image, ASHLEY_MAIN_NONE);
      SetControlVisibility(&stage->name, 0);
      {
        gScreens[SCREEN_MAIN].layers |= SCREEN_LAYER_BG1 | SCREEN_LAYER_BG2;
        gScreens[SCREEN_SUB].layers |= SCREEN_LAYER_BG1 | SCREEN_LAYER_BG2;
      }
      LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_BG), gAshleyBoutiquePalette, 0);
      LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_SUB_BG), gAshleyBoutiqueSubPalette, 0);
      LoadCharacterGraphicsMemory(TARGET_MAIN_BG1, gAshleyBoutiqueAshleyTiles, 0, 1);
      LoadCharacterGraphicsMemory(TARGET_MAIN_BG2, gAshleyBoutiqueShelvesTiles, 0, 1);
      LoadCharacterGraphicsMemory(TARGET_SUB_BG1, gAshleyBoutiqueSignTiles, 0, 1);
      LoadCharacterGraphicsMemory(TARGET_SUB_BG2, gAshleyBoutiqueCurtainTiles, 0, 1);
      CopyWholeTilemap(&gMainBg1, 0, &stage->boutiqueScreens[ASHLEY_BOUTIQUE_ASHLEY]);
      CopyWholeTilemap(&gMainBg2, 0, &stage->boutiqueScreens[ASHLEY_BOUTIQUE_SHELVES]);
      CopyWholeTilemap(&gSubBg1, 0, &stage->boutiqueScreens[ASHLEY_BOUTIQUE_SIGN]);
      CopyWholeTilemap(&gSubBg2, 0, &stage->boutiqueScreens[ASHLEY_BOUTIQUE_CURTAIN]);
      stage->shownMainBg2 = ASHLEY_NO_PICTURE;
      stage->shownSubBg2 = ASHLEY_NO_PICTURE;
      stage->shownMainBg1 = ASHLEY_NO_PICTURE;
      stage->shownSubBg1 = ASHLEY_NO_PICTURE;
      LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_OBJ), gAshleyBoutiquePalette, 0);
      QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE, gAshleyBoutiqueSpriteTiles, 0, 1U);
      SetSpriteAnimationIndex(stage->boutiqueArms.image, ASHLEY_BOUTIQUE_ARMS);
      stage->boutiqueArms.x = 134;
      stage->boutiqueArms.y = 141;
      SetControlVisibility(&stage->boutiqueArms, 1);
      stage->boutiqueHands.x = 134;
      stage->boutiqueHands.y = 141;
      SetControlVisibility(&stage->boutiqueHands, 0);
      SetSpriteAnimationIndex(stage->mask.image,
                              (short)(stage->masks[0] + ASHLEY_BOUTIQUE_MASK_0));
      firstMask = stage->masks[0];
      stage->mask.x = gAshleyMaskPlaces[firstMask].x;
      stage->mask.y = gAshleyMaskPlaces[firstMask].y;
      stage->mask.x = 135;
      stage->mask.y = 96;
      SetControlVisibility(&stage->mask, 1);
      SetSpriteAnimationIndex(stage->boutiqueRed.image, ASHLEY_BOUTIQUE_RED);
      stage->boutiqueRed.x = 87;
      stage->boutiqueRed.y = 149;
      SetControlVisibility(&stage->boutiqueRed, 1);
      PlaySoundIfEnabled(stage->play.music, ASHLEY_MUSIC_BOUTIQUE);
      stage->levelUpPhase = ASHLEY_LEVEL_UP_BOUTIQUE;
    }
    break;
  case ASHLEY_LEVEL_UP_BOUTIQUE:
    if (ticks >= BOUTIQUE_END) {
      SetControlVisibility(&stage->boutiqueArms, 0);
      SetControlVisibility(&stage->boutiqueHands, 0);
      SetControlVisibility(&stage->mask, 0);
      SetControlVisibility(&stage->oldMask, 0);
      SetControlVisibility(&stage->boutiqueRed, 0);
      k = 0;
      do {
        SetControlVisibility(&stage->scoreDigits[k], 1);
        k += 1;
      } while (k < STAGE_SCORE_DIGITS);
      for (life = 0; life < gPlayMaxLives; life++) {
        book = &stage->books[life];
        SetControlVisibility(book, 1);
        if (life < stage->play.lives) {
          SetSpriteAnimationIndex(book->image, ASHLEY_SUB_BOOK);
        }
        SetStageSpritePosition_ov023(book, (short)ASHLEY_BOOK_X(life, gPlayMaxLives), ASHLEY_BOOK_Y);
      }
      SetControlVisibility(&stage->red, 1);
      LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_OBJ), gAshleySpritePalette, 0);
      QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE, gAshleyMainSpriteTiles, 0, 1U);
      PlaySoundIfEnabled(stage->play.music, ASHLEY_MUSIC_LEVEL_UP_END);
      stage->levelUpPhase = ASHLEY_LEVEL_UP_BACK;
    }
    break;
  case ASHLEY_LEVEL_UP_BACK:
    break;
  }
  if (brightness > 0) {
    brightness = 0;
  }
  if (brightness < STAGE_BLACK) {
    brightness = STAGE_BLACK;
  }
  STAGE_SET_BRIGHTNESS(brightness);
}
