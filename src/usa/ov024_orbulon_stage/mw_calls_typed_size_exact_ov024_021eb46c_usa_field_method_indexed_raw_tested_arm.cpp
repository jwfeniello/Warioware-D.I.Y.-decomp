/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OrbulonStage_PrepareSession ov024_021eb46c_usa_field_method_indexed_raw
#define SetSpriteAnimationIndex target_0200aa2c
#define AddDisplayChild target_02010eb0
#define SetControlVisibility target_0200ea20
#define LoadPaletteFromBuffer target_02007b0c
#define QueueObjCharData target_0200b1c0
#define SetTilemapFormatAndSize target_02008ddc
#define gOamSystem target_021a0b70
#define StopSoundEffect target_02005bb0
#define ReleaseOrbulonBroadcast target_021eed68
#define SetOrbulonMainBg1 target_021ef100
#define SetOrbulonSubBg1 target_021ef180
#define SetOrbulonMainBg2 target_021ef200
#define SetOrbulonSubBg2 target_021ef2e0
#define ScrollOrbulonSky target_021ef5f8
#define SetOrbulonLoosePartY target_021ef748
#define SetOrbulonBoosterY target_021ef77c
#define GetPaletteIndexForTarget target_02007eb0
#define SetSpriteAnimParams target_020118bc
/* NAMES END */
#define STAGE_OWN_PROTOTYPES
#include "wwdiy/orbulon_stage.h"

extern "C" {
int GetPaletteIndexForTarget(int target);
void LoadPaletteFromBuffer(PaletteBuffer *, const void *, int);
void StopSoundEffect(void *, int);
void SetTilemapFormatAndSize(void *, int size, int format);
void SetSpriteAnimationIndex(void *, int);
void QueueObjCharData(void *, int engine, void *, int, int);
void SetControlVisibility(SceneSprite *, int);
int AddDisplayChild(void *, SceneSprite *);
void SetSpriteAnimParams(SceneSprite *, int, int, int);
void ReleaseOrbulonBroadcast(OrbulonStage *);
void SetOrbulonMainBg1(OrbulonStage *, int);
void SetOrbulonSubBg1(OrbulonStage *, int);
void SetOrbulonMainBg2(OrbulonStage *, int);
void SetOrbulonSubBg2(OrbulonStage *, int);
void ScrollOrbulonSky(OrbulonStage *, int);
void SetOrbulonLoosePartY(OrbulonStage *, int);
void SetOrbulonBoosterY(OrbulonStage *, int);
}

// The stage as it stands before a session (StartPlaySession): drops the
// broadcast, loads the sprite graphics and palettes of the session (those
// the intro has not loaded yet), places every sprite, most of them hidden,
// and shows the sky of this level without smoke.
extern "C" void OrbulonStage_PrepareSession(OrbulonStage *stage)
{
    ReleaseOrbulonBroadcast(stage);
    if (stage->tilesLoaded) {
        QueueObjCharData(&gOamSystem, GRAPHICS_SUB_ENGINE, gOrbulonSubSpriteTiles, 0, 0);
    } else {
        QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE, gOrbulonMainSpriteTiles, 0, 0);
        QueueObjCharData(&gOamSystem, GRAPHICS_SUB_ENGINE, gOrbulonSubSpriteTiles, 0, 0);
    }
    LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_BG), gOrbulonBgPalette, 0);
    LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_SUB_BG), gOrbulonBgPalette, 0);
    if (!stage->paletteLoaded) {
        LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_MAIN_OBJ), gOrbulonSpritePalettes[stage->sky], 0);
    }
    LoadPaletteFromBuffer(STAGE_PALETTE(TARGET_SUB_OBJ), gOrbulonSpritePalettes[stage->sky], 0);
    { PaletteBuffer *palette = STAGE_PALETTE(TARGET_MAIN_BG); *palette->colors = 0; }
    { PaletteBuffer *palette = STAGE_PALETTE(TARGET_SUB_BG); *palette->colors = 0; }
    stage->tilesLoaded = 0;
    stage->paletteLoaded = 0;
    {
        int n;
        for (n = 0; n < STAGE_SCORE_DIGITS; n++) {
            SceneSprite *digit = &stage->heightDigits[n];
            STAGE_USE_SPRITES(digit, stage->subSprites);
            stage->heightDigits[n].target = SPRITE_TOP_SCREEN;
            SetSpriteAnimationIndex(digit->image, ORBULON_SUB_DIGIT_0);
            stage->heightDigits[n].x = 202 - (2 - n) * 26;
            stage->heightDigits[n].y = 170;
        }
    }
    SetControlVisibility(&stage->heightDigits[0], 0);
    SetControlVisibility(&stage->heightDigits[1], 0);
    SetControlVisibility(&stage->heightDigits[2], 1);
    STAGE_USE_SPRITES(&stage->rocket, stage->subSprites);
    stage->rocket.target = SPRITE_TOP_SCREEN;
    SetSpriteAnimationIndex(stage->rocket.image, ORBULON_SUB_ROCKET_4 + ORBULON_POSE_CROUCHES);
    stage->rocket.x = 128;
    stage->rocket.y = 114;
    STAGE_USE_SPRITES(&stage->loosePart[0], stage->subSprites);
    SetSpriteAnimationIndex(stage->loosePart[0].image, ORBULON_PART_BLUE);
    stage->loosePart[0].target = SPRITE_TOP_SCREEN;
    STAGE_USE_SPRITES(&stage->loosePart[1], stage->mainSprites);
    SetSpriteAnimationIndex(stage->loosePart[1].image, ORBULON_PART_BLUE);
    stage->loosePart[1].target = SPRITE_BOTTOM_SCREEN;
    {
        int n;
        for (n = 0; n < 2; n++) {
            SetControlVisibility(&stage->loosePart[n], 0);
        }
    }
    SetOrbulonLoosePartY(stage, 114);
    STAGE_USE_SPRITES(&stage->live, stage->subSprites);
    stage->live.target = SPRITE_TOP_SCREEN;
    SetSpriteAnimationIndex(stage->live.image, ORBULON_SUB_LIVE);
    stage->live.x = 42;
    stage->live.y = 22;
    STAGE_USE_SPRITES(&stage->metres, stage->subSprites);
    stage->metres.target = SPRITE_TOP_SCREEN;
    SetSpriteAnimationIndex(stage->metres.image, ORBULON_SUB_METRES);
    stage->metres.x = 229;
    stage->metres.y = 178;
    STAGE_USE_SPRITES(&stage->boosters[0], stage->subSprites);
    STAGE_USE_SPRITES(&stage->boosters[1], stage->subSprites);
    SetSpriteAnimationIndex(stage->boosters[0].image, ORBULON_BOOSTER_FLIES);
    SetSpriteAnimationIndex(stage->boosters[1].image, ORBULON_BOOSTER_FLIES);
    stage->boosters[0].target = SPRITE_TOP_SCREEN;
    stage->boosters[1].target = SPRITE_TOP_SCREEN;
    STAGE_USE_SPRITES(&stage->boosters[2], stage->mainSprites);
    STAGE_USE_SPRITES(&stage->boosters[3], stage->mainSprites);
    SetSpriteAnimationIndex(stage->boosters[2].image, ORBULON_MAIN_BOOSTER);
    SetSpriteAnimationIndex(stage->boosters[3].image, ORBULON_MAIN_BOOSTER);
    stage->boosters[2].target = SPRITE_BOTTOM_SCREEN;
    stage->boosters[3].target = SPRITE_BOTTOM_SCREEN;
    {
        int n;
        for (n = 0; n < 4; n++) {
            SetControlVisibility(&stage->boosters[n], 0);
        }
    }
    SetOrbulonBoosterY(stage, 640);
    STAGE_USE_SPRITES(&stage->smokePuff, stage->subSprites);
    stage->smokePuff.target = SPRITE_TOP_SCREEN;
    SetSpriteAnimationIndex(stage->smokePuff.image, ORBULON_SUB_SMOKE_PUFF);
    stage->smokePuff.x = 128;
    stage->smokePuff.y = 122;
    SetControlVisibility(&stage->smokePuff, 0);
    STAGE_USE_SPRITES(&stage->burst, stage->subSprites);
    stage->burst.target = SPRITE_TOP_SCREEN;
    SetControlVisibility(&stage->burst, 0);
    STAGE_USE_SPRITES(&stage->flames[0], stage->mainSprites);
    SetSpriteAnimationIndex(stage->flames[0].image, ORBULON_FLAME_LONG);
    stage->flames[0].target = SPRITE_BOTTOM_SCREEN;
    STAGE_USE_SPRITES(&stage->flames[1], stage->subSprites);
    SetSpriteAnimationIndex(stage->flames[1].image, ORBULON_FLAME_LONG);
    stage->flames[1].target = SPRITE_TOP_SCREEN;
    {
        int n;
        for (n = 0; n < 2; n++) {
            SetControlVisibility(&stage->flames[n], 0);
        }
    }
    STAGE_USE_SPRITES(&stage->caption, stage->mainSprites);
    stage->caption.target = SPRITE_BOTTOM_SCREEN;
    SetSpriteAnimationIndex(stage->caption.image, ORBULON_MAIN_CAPTION_SPEED_UP);
    SetControlVisibility(&stage->caption, 0);
    {
        int n;
        for (n = 0; n < 4; n++) {
            AddDisplayChild(&stage->play.stepList, &stage->boosters[n]);
        }
    }
    AddDisplayChild(&stage->play.stepList, &stage->burst);
    {
        int n;
        for (n = 0; n < 2; n++) {
            AddDisplayChild(&stage->play.stepList, &stage->flames[n]);
        }
    }
    AddDisplayChild(&stage->play.stepList, &stage->rocket);
    {
        int n;
        for (n = 0; n < 2; n++) {
            AddDisplayChild(&stage->play.stepList, &stage->loosePart[n]);
        }
    }
    AddDisplayChild(&stage->play.stepList, &stage->live);
    {
        int n;
        for (n = 0; n < STAGE_SCORE_DIGITS; n++) {
            AddDisplayChild(&stage->play.stepList, &stage->heightDigits[n]);
        }
    }
    AddDisplayChild(&stage->play.stepList, &stage->metres);
    AddDisplayChild(&stage->play.stepList, &stage->smokePuff);
    AddDisplayChild(&stage->play.stepList, &stage->caption);
    STAGE_USE_SPRITES(&stage->ticker, stage->mainSprites);
    stage->ticker.target = SPRITE_BOTTOM_SCREEN;
    SetControlVisibility(&stage->ticker, 0);
    AddDisplayChild(&stage->play.stepList, &stage->ticker);
    STAGE_USE_SPRITES(&stage->newsTitle, stage->newsSprites);
    stage->newsTitle.target = SPRITE_BOTTOM_SCREEN;
    SetSpriteAnimationIndex(stage->newsTitle.image, ORBULON_NEWS_TITLE);
    stage->newsTitle.x = 61;
    stage->newsTitle.y = 14;
    SetControlVisibility(&stage->newsTitle, 0);
    STAGE_USE_SPRITES(&stage->newsLine, stage->newsSprites);
    stage->newsLine.target = SPRITE_BOTTOM_SCREEN;
    SetSpriteAnimationIndex(stage->newsLine.image, ORBULON_NEWS_HAPPENING);
    stage->newsLine.x = 128;
    stage->newsLine.y = 153;
    SetControlVisibility(&stage->newsLine, 0);
    STAGE_USE_SPRITES(&stage->newsBand, stage->newsSprites);
    stage->newsBand.target = SPRITE_BOTTOM_SCREEN;
    SetSpriteAnimationIndex(stage->newsBand.image, ORBULON_NEWS_BAND);
    stage->newsBand.x = 128;
    stage->newsBand.y = 142;
    SetControlVisibility(&stage->newsBand, 0);
    STAGE_USE_SPRITES(&stage->professor, stage->newsSprites);
    stage->professor.target = SPRITE_BOTTOM_SCREEN;
    SetSpriteAnimationIndex(stage->professor.image, ORBULON_NEWS_PROFESSOR);
    stage->professor.x = 78;
    stage->professor.y = 134;
    SetControlVisibility(&stage->professor, 0);
    STAGE_USE_SPRITES(&stage->newsPicture, stage->newsSprites);
    stage->newsPicture.target = SPRITE_BOTTOM_SCREEN;
    SetSpriteAnimationIndex(stage->newsPicture.image, ORBULON_NEWS_PICTURE);
    stage->newsPicture.x = 192;
    stage->newsPicture.y = 72;
    SetControlVisibility(&stage->newsPicture, 0);
    AddDisplayChild(&stage->play.stepList, &stage->newsPicture);
    AddDisplayChild(&stage->play.stepList, &stage->professor);
    AddDisplayChild(&stage->play.stepList, &stage->newsBand);
    AddDisplayChild(&stage->play.stepList, &stage->newsLine);
    AddDisplayChild(&stage->play.stepList, &stage->newsTitle);
    stage->skyScroll = 0;
    STAGE_BOTTOM.bg01[1].charBase = 7;
    STAGE_TOP.bg01[1].charBase = 7;
    STAGE_SET_BG_PRIORITIES();
    STAGE_BOTTOM.bg2.textSize = BG_SIZE_TALL;
    SetTilemapFormatAndSize(&gMainBg2, TILEMAP_SIZE_32x64, TILEMAP_TEXT);
    STAGE_TOP.bg2.textSize = BG_SIZE_TALL;
    SetTilemapFormatAndSize(&gSubBg2, TILEMAP_SIZE_32x64, TILEMAP_TEXT);
    stage->shownMainBg2 = ORBULON_NO_PICTURE;
    stage->shownSubBg2 = ORBULON_NO_PICTURE;
    SetOrbulonMainBg1(stage, ORBULON_NO_PICTURE);
    SetOrbulonMainBg2(stage, ORBULON_MAIN_SKY);
    SetOrbulonSubBg1(stage, ORBULON_NO_PICTURE);
    SetOrbulonSubBg2(stage, ORBULON_SUB_SKY);
    ScrollOrbulonSky(stage, 1);
    STAGE_TOP.scroll[1][SCROLL_Y] = 0;
    STAGE_TOP.scroll[1][SCROLL_X] = 0;
    StopSoundEffect(stage->sound, 0);
}
