#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

extern "C" {
void SetOrbulonMainBg1(OrbulonStage *, int picture);
void SetOrbulonMainBg2(OrbulonStage *, int picture);
void SetOrbulonSubBg1(OrbulonStage *, int picture);
void SetOrbulonSubBg2(OrbulonStage *, int picture);
void ScrollOrbulonSky(OrbulonStage *, int scroll);
void SetOrbulonHeight(OrbulonStage *, int score);
int WasTouchPressed(void *touchInput);  // nonzero: the screen is touched, probably
void PlaySoundEffect(void *, int);
void StopSoundEffect(void *, int);
void PlaySoundIfEnabled(void *, int);
void SetSpriteAnimationIndex(void *, int);
void SetControlVisibility(void *, int);
int GetPaletteIndexForTarget(int target);
void LoadPaletteFromBuffer(PaletteBuffer *, const void *, int);
void QueueObjCharData(void *, int engine, void *, int, int);
void LoadCharacterGraphicsMemory(int target, void *, int, int);
void CopyWholeTilemap(BgLayer *, int, BgLayer *);
void ClearMotion(void *);
void PushShownMotionKeyframe(void *, int frame, int animation, int x, int y, int curve);
}

#define SHOW_STEP(stage, steps, ticks)                                     \
    do {                                                                   \
        int i_;                                                            \
        for (i_ = 0; i_ < ORBULON_LEVEL_UP_STEPS; i_++) {                  \
            if ((ticks) <= (steps)[i_].end) {                              \
                SetOrbulonMainBg1((stage), (steps)[i_].mainBg1);       \
                SetOrbulonMainBg2((stage), (steps)[i_].mainBg2);      \
                SetOrbulonSubBg1((stage), (steps)[i_].subBg1);   \
                SetOrbulonSubBg2((stage), (steps)[i_].subBg2);   \
                ScrollOrbulonSky((stage), 1);              \
                break;                                                     \
            }                                                              \
        }                                                                  \
    } while (0)

#define NEWS_START 118
#define NEWS_END 358

// Every frame of the level-up screen, one tick a frame: the ticker slides
// in over the flight; then the news studio, "Something's...happening!",
// with a picture of the rocket. At a touch the professor points at the next
// picture, which depends on the levels done: "What...is that?" (Orbulon),
// "It appears...alien!" (a heat image), "Scientists are baffled!" (a
// footprint). Then the flight goes on in the next sky, blue, red, violet,
// and the ticker leaves.
extern "C" void OrbulonStage_UpdateLevelUp(OrbulonStage *stage, int time)
{
    int ticks = STAGE_TICKS(time);
    int phaseTicks;
    int brightness = 0;
    int i;

    switch (stage->levelUpPhase) {
    case ORBULON_LEVEL_UP_TICKER:
        SHOW_STEP(stage, gOrbulonLevelUpScenery, ticks);
        if (ticks >= 110)
            brightness = -((ticks - 110) << 3);
        break;
    case ORBULON_LEVEL_UP_NEWS: {
        phaseTicks = ticks - NEWS_START;
        if (stage->newsTouched == 0 && WasTouchPressed(&gTouchInput) != 0) {
            stage->newsTouched = 1;
            PlaySoundEffect(stage->sound, ORBULON_SOUND_NEWS);
            SetSpriteAnimationIndex(stage->professor.image, ORBULON_NEWS_PROFESSOR_POINTS);
            switch (stage->play.level) {
            case 0:
            case 1:
                SetSpriteAnimationIndex(stage->newsLine.image, ORBULON_NEWS_WHAT);
                SetSpriteAnimationIndex(stage->newsPicture.image, ORBULON_NEWS_PICTURE_ORBULON);
                break;
            case 2:
                SetSpriteAnimationIndex(stage->newsLine.image, ORBULON_NEWS_ALIEN);
                SetSpriteAnimationIndex(stage->newsPicture.image, ORBULON_NEWS_PICTURE_HEAT);
                break;
            default:
                SetSpriteAnimationIndex(stage->newsLine.image, ORBULON_NEWS_BAFFLED);
                SetSpriteAnimationIndex(stage->newsPicture.image, ORBULON_NEWS_PICTURE_HAND);
                break;
            }
        }
        if (phaseTicks >= 230)
            brightness = -((phaseTicks - 230) << 3);
        break;
    }
    case ORBULON_LEVEL_UP_BACK: {
        phaseTicks = ticks - NEWS_END;
        SHOW_STEP(stage, gOrbulonLevelUpEndScenery, phaseTicks);
        break;
    }
    }

    // On to the next phase.
    switch (stage->levelUpPhase) {
    case ORBULON_LEVEL_UP_TICKER:
        if (ticks >= NEWS_START) {
            gScreens[SCREEN_MAIN].layers &= ~SCREEN_LAYER_BG1;
            gScreens[SCREEN_SUB].layers &= ~SCREEN_LAYER_BG1;
            gScreens[SCREEN_MAIN].bgScroll[2][SCROLL_Y] = 0;
            gScreens[SCREEN_SUB].bgScroll[2][SCROLL_Y] = 0;
            LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_OBJ), gOrbulonNewsPalette, 0);
            QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE, gOrbulonNewsSpriteTiles, 0, 1);
            LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_BG), gOrbulonNewsPalette, 0);
            LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_SUB_BG), gOrbulonNewsPalette, 0);
            LoadCharacterGraphicsMemory(TARGET_MAIN_BG2, gOrbulonNewsMainTiles, 0, 1);
            CopyWholeTilemap(&gMainBg2, 0, &stage->newsMainScreen);
            LoadCharacterGraphicsMemory(TARGET_SUB_BG2, gOrbulonNewsSubTiles, 0, 1);
            CopyWholeTilemap(&gSubBg2, 0, &stage->newsSubScreen);
            stage->shownMainBg2 = ORBULON_NO_PICTURE;
            stage->shownSubBg2 = ORBULON_NO_PICTURE;
            stage->levelUpPhase = ORBULON_LEVEL_UP_NEWS;
            SetControlVisibility(&stage->newsTitle, 1);
            SetControlVisibility(&stage->newsLine, 1);
            SetControlVisibility(&stage->newsBand, 1);
            SetControlVisibility(&stage->professor, 1);
            SetControlVisibility(&stage->newsPicture, 1);
            SetControlVisibility(&stage->ticker, 0);
            SetControlVisibility(&stage->rocket, 0);
            for (i = 0; i < STAGE_SCORE_DIGITS; i++)
                SetControlVisibility(&stage->heightDigits[i], 0);
            SetControlVisibility(&stage->live, 0);
            SetControlVisibility(&stage->metres, 0);
            PlaySoundIfEnabled(stage->play.music, ORBULON_MUSIC_NEWS);
        }
        break;
    case ORBULON_LEVEL_UP_NEWS:
        if (ticks >= NEWS_END) {
            int score;
            if (++stage->sky > ORBULON_SKY_VIOLET)
                stage->sky = ORBULON_SKY_VIOLET;
            LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_OBJ), gOrbulonSpritePalettes[stage->sky], 0);
            LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_SUB_OBJ), gOrbulonSpritePalettes[stage->sky], 0);
            QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE, gOrbulonMainSpriteTiles, 0, 0);
            LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_BG), gOrbulonBgPalette, 0);
            LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_SUB_BG), gOrbulonBgPalette, 0);
            stage->levelUpPhase = ORBULON_LEVEL_UP_BACK;
            SetControlVisibility(&stage->newsTitle, 0);
            SetControlVisibility(&stage->newsLine, 0);
            SetControlVisibility(&stage->newsBand, 0);
            SetControlVisibility(&stage->professor, 0);
            SetControlVisibility(&stage->newsPicture, 0);
            stage->ticker.x = 0;
            stage->ticker.y = 0;
            ClearMotion(stage->ticker.motion);
            PushShownMotionKeyframe(stage->ticker.motion, 0, ORBULON_MAIN_NEWS_FLASH, 188, 146,
                                    MOTION_CURVE_HOLD);
            PushShownMotionKeyframe(stage->ticker.motion, 61, ORBULON_MAIN_NEWS_FLASH, 188, 146,
                                    MOTION_CURVE_LINEAR);
            PushShownMotionKeyframe(stage->ticker.motion, 75, ORBULON_MAIN_NEWS_FLASH, 304, 146,
                                    MOTION_CURVE_LINEAR);
            SPRITE_MOTION_ONCE(&stage->ticker);
            SetControlVisibility(&stage->ticker, 1);
            SetControlVisibility(&stage->ticker, 1);
            SetControlVisibility(&stage->rocket, 1);
            SetControlVisibility(&stage->live, 1);
            SetControlVisibility(&stage->metres, 1);
            score = stage->play.gamesPlayed;
            if (score > PLAY_SHOWN_SCORE_MAX)
                score = PLAY_SHOWN_SCORE_MAX;
            SetOrbulonHeight(stage, score);
            StopSoundEffect(stage->sound, 0);
            PlaySoundIfEnabled(stage->play.music, ORBULON_MUSIC_LEVEL_UP_END);
        }
        break;
    case ORBULON_LEVEL_UP_BACK:
        break;
    }

    if (brightness > 0)
        brightness = 0;
    if (brightness < STAGE_BLACK)
        brightness = STAGE_BLACK;
    STAGE_SET_BRIGHTNESS(brightness);
}
