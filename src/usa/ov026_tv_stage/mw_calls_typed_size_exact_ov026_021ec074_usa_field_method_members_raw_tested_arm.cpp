/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpTvSprites ov026_021ec074_usa_field_method_members_raw
#define SetSpriteAnimationIndex target_0200aa2c
#define SetSpriteAnimParams target_020118bc
#define SetControlVisibility target_0200ea20
#define UpdateSpriteImageMatrix target_0200a90c
#define SetStageSpritePosition_ov026 target_021eb9c4
#define gPlaySet target_021a2c78
#define gPlayMode target_021a2c38
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern "C" {
void SetStageSpritePosition_ov026(StageSprite *sprite, short x, short y);
void UpdateSpriteImageMatrix(SpriteImage *image);
void SetSpriteAnimationIndex(SpriteImage *image, short animation);
void SetControlVisibility(StageSprite *sprite, int visible);
void SetSpriteAnimParams(StageSprite *sprite, int cells, int animations, int firstTile);
}

/* OBJ drawing priorities (SpriteImage.priority). */
#define TV_SPEAKER_PRIORITY 0xf
/* OAM priority (attribute 2 bits 10-11) as a bit field. */
typedef struct OamAttribute2 {
    unsigned short tile : 10;
    unsigned short priority : 2;
    unsigned short palette : 4;
} OamAttribute2;
#define OAM_PRIORITY(sprite) (((OamAttribute2 *)&(sprite).image[0].attributes)->priority)

/* Gives every sprite of the set its cells, its screen, its first animation
 * (still) and its place. The dials stand 61 pixels apart on the strip of the
 * top screen, the score in its box above them; on the bottom screen the
 * speakers are at the sides, the moustache at the foot and the plate above the
 * picture. Message, score box and plate start hidden. */
extern "C" void SetUpTvSprites(TvStage *stage) {
    for (int i = 0; i < TV_SCORE_DIGITS; i++) {
        SetSpriteAnimParams(&stage->scoreDigits[i], stage->subSprites.cells, stage->subSprites.animations, 0);
        stage->scoreDigits[i].target = STAGE_SUB_OBJ;
        StageSprite *digit = &stage->scoreDigits[i];
        SetSpriteAnimationIndex(digit->image, gTvDigitZero[stage->style]);
        int spacing = gTvDigitSpacing[stage->style];
        SetStageSpritePosition_ov026(digit, (short)(spacing * (i - 1) + 128), gTvScoreY[stage->style]);
    }
    for (int i = 0; i < TV_DIALS; i++) {
        StageSprite *dial = &stage->dials[i];
        SetSpriteAnimParams(dial, stage->subSprites.cells, stage->subSprites.animations, 0);
        stage->dials[i].target = STAGE_SUB_OBJ;
        stage->dials[i].x = i * 61 + 36;
        stage->dials[i].y = 171;
        SetSpriteAnimationIndex(dial->image, gTvDialFirst[stage->style]);
    }
    SetSpriteAnimParams(&stage->emblem, stage->subSprites.cells, stage->subSprites.animations, 0);
    stage->emblem.target = STAGE_SUB_OBJ;
    SetSpriteAnimationIndex(stage->emblem.image, gTvEmblemStill[stage->style]);
    stage->emblem.x = 128;
    stage->emblem.y = 158;
    stage->emblem.image[0].affine = 1;
    stage->emblem.image[0].doubleSize = 0;
    UpdateSpriteImageMatrix(stage->emblem.image);
    for (int i = 0; i < 2; i++) {
        SetSpriteAnimParams(&stage->speakers[i], stage->mainSprites.cells, stage->mainSprites.animations, 0);
        stage->speakers[i].target = STAGE_MAIN_OBJ;
        StageSprite *speaker = &stage->speakers[i];
        speaker->image[0].affine = 1;
        speaker->image[0].doubleSize = 0;
        UpdateSpriteImageMatrix(speaker->image);
        speaker->image[0].priority = TV_SPEAKER_PRIORITY;
    }
    SetSpriteAnimationIndex(stage->speakers[0].image, gTvSpeakerFirst[stage->style]);
    stage->speakers[0].x = 8;
    stage->speakers[0].y = 92;
    SetSpriteAnimationIndex(stage->speakers[1].image, gTvSpeakerFirst[stage->style]);
    stage->speakers[1].x = 248;
    stage->speakers[1].y = 92;
    for (int i = 0; i < 2; i++) {
        SetSpriteAnimParams(&stage->mustache[i], stage->mainSprites.cells, stage->mainSprites.animations, 0);
        stage->mustache[i].target = STAGE_MAIN_OBJ;
        StageSprite *half = &stage->mustache[i];
        half->image[0].affine = 1;
        half->image[0].doubleSize = 0;
        UpdateSpriteImageMatrix(half->image);
    }
    /* Both halves start with the right one's still picture; the caller sets
     * the left one's. */
    SetSpriteAnimationIndex(stage->mustache[0].image, gTvMustacheRightStill[stage->style]);
    stage->mustache[0].x = 120;
    stage->mustache[0].y = 163;
    SetSpriteAnimationIndex(stage->mustache[1].image, gTvMustacheRightStill[stage->style]);
    stage->mustache[1].x = 136;
    stage->mustache[1].y = 163;
    SetSpriteAnimParams(&stage->message, stage->mainSprites.cells, stage->mainSprites.animations, 0);
    stage->message.target = STAGE_MAIN_OBJ;
    SetSpriteAnimationIndex(stage->message.image, gTvMessageSpeedUp[stage->style]);
    OAM_PRIORITY(stage->message) = 1;
    SetControlVisibility(&stage->message, 0);
    SetSpriteAnimParams(&stage->scoreBox, stage->subSprites.cells, stage->subSprites.animations, 0);
    stage->scoreBox.target = STAGE_SUB_OBJ;
    SetSpriteAnimationIndex(stage->scoreBox.image, gTvScoreBoxAnimation[stage->style]);
    OAM_PRIORITY(stage->scoreBox) = 0;
    stage->scoreBox.x = 128;
    stage->scoreBox.y = 80;
    SetControlVisibility(&stage->scoreBox, 0);
    if (stage->series != TV_SERIES_NONE) {
        SetSpriteAnimParams(&stage->plate, stage->mainSprites.cells, stage->mainSprites.animations, 0);
        stage->plate.target = STAGE_MAIN_OBJ;
        switch (stage->series) {
        case TV_SERIES_DIAMOND:
        case TV_SERIES_MIX:
            SetSpriteAnimationIndex(stage->plate.image, (short)stage->series);
            break;
        case TV_SERIES_DIY:
            switch (gPlaySet) {
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
                SetSpriteAnimationIndex(stage->plate.image,
                                        (short)(gPlaySet - (TV_SET_DIY_FIRST - TV_PLATE_DIY_FIRST)));
                break;
            default:
                SetSpriteAnimationIndex(stage->plate.image, TV_PLATE_DIY_ALL);
                break;
            }
            break;
        }
        stage->plate.x = 128;
        stage->plate.y = 16;
        SetControlVisibility(&stage->plate, 0);
    }
    if (gPlayMode == PLAY_MODE_7) {
        SetSpriteAnimParams(&stage->signal, stage->subSprites.cells, stage->subSprites.animations, 0);
        stage->signal.target = STAGE_SUB_OBJ;
        SetSpriteAnimationIndex(stage->signal.image, TV_SIGNAL_NONE);
        OAM_PRIORITY(stage->signal) = 0;
        stage->signal.x = 244;
        stage->signal.y = 12;
        SetControlVisibility(&stage->signal, 1);
    }
}
