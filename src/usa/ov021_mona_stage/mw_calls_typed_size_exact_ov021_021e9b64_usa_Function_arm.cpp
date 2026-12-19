/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_OnLost ov021_021e9b64_usa_Function
#define SetControlVisibility target_0200ea20
#define NextMicrogameRandomValue target_01ff8024
#define gRandom target_01ffe200
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateSpriteImageMatrix target_0200a90c
#define FX_SinCosTable_ target_020ba9c0
#define _s32_div_f target_020b3f68
#define RuntimeU32Div target_020b4174
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define PlaySoundEffect target_02005ba4
#define SetSoundPlayTempo target_021e42ec
#define gPlayTempo target_020c0b70
#define gPlayMaxLives target_021a2c44
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern "C" {
int _s32_div_f(int num, int den);
u64 RuntimeU32Div(unsigned int num, unsigned int den);   /* the remainder is the high word */
unsigned int NextMicrogameRandomValue(RandomState *);
int RandomRangeInclusive_01ff80b4(RandomState *, int low, int high);
void SetControlVisibility(StageSprite *, int);
void SetSpriteAnimationIndex(SpriteImage *, int);
void UpdateSpriteImageMatrix(SpriteImage *);
void PlaySoundEffect(u8 *, int);
void SetSoundPlayTempo(MonaStage *, u8 *sound);
extern short FX_SinCosTable_[];            /* sine, cosine; 4096 angles */
}

#define RandomRange RandomRangeInclusive_01ff80b4
#define REMAINDER(a, b) ((unsigned int)(RuntimeU32Div((a), (b)) >> 32))
#define SET_PRIORITY_1(sprite) \
    (sprite)->image.attributes = \
        (u16)(((sprite)->image.attributes & ~STAGE_SPRITE_PRIORITY_MASK) | STAGE_SPRITE_PRIORITY(1))

#pragma always_inline on
/* Short names for what the stage does to its sprites. */
static inline void SetAnimation(StageSprite *sprite, int sequence) { SetSpriteAnimationIndex(&sprite->image, sequence); }
static inline void SetPriority1(StageSprite *sprite) { SET_PRIORITY_1(sprite); }
static inline void SetPosition(StageSprite *sprite, short x, short y) { sprite->x = x; sprite->y = y; }
static inline void UpdateMatrix(StageSprite *sprite) { UpdateSpriteImageMatrix(&sprite->image); }

/* Hook onLost: the flame of the lost life's torch dies, and the stick that
 * updateLostOutro lets fall is put above the bottom screen, at the same
 * spot as the one on the top screen. Seven bats start at the dark end of
 * the corridor, one every 4 ticks or so: the first straight at the player,
 * the others each in a random direction, spread over the circle by a
 * shuffle of its 8 parts (the last part is never used). `lives` has
 * already been lowered. */
extern "C" void MonaStage_OnLost(MonaStage *stage)
{
    int parts[MONA_BATS];
    unsigned int directions[MONA_BATS];   /* 0x10000 a full turn */
    int speed;
    int i;

    gStageDisplay.main.priority[0] = 0;
    gStageDisplay.main.priority[1] = 1;
    gStageDisplay.main.priority[2] = 2;
    speed = _s32_div_f(gPlayTempo << 12, PLAY_TEMPO_BASE);

    for (i = 0; i < MONA_SCORE_DIGITS; i++)
        SetControlVisibility(&stage->scoreDigits[i], 1);
    for (i = 0; i < MONA_TORCHES; i++)
        SetControlVisibility(&stage->torches[i], i < gPlayMaxLives ? 1 : 0);

    SetAnimation(&stage->torches[stage->play.lives], MONA_SEQUENCE_TORCH_OUT);
    STAGE_SPRITE_SPEED(&stage->torches[stage->play.lives]) = speed;
    SetAnimation(&stage->fallingTorches[stage->play.lives], MONA_SEQUENCE_FALLING_TORCH);
    STAGE_SPRITE_SPEED(&stage->fallingTorches[stage->play.lives]) = speed;
    SetControlVisibility(&stage->fallingTorches[stage->play.lives], 1);
    {
        StageSprite *torch = &stage->torches[stage->play.lives];
        short y = torch->y - 256;
        short x = torch->x;
        SetPosition(&stage->fallingTorches[stage->play.lives], x - 5, y + 10);
    }
    SetPriority1(&stage->fallingTorches[stage->play.lives]);
    stage->fallingTorches[stage->play.lives].image.rotation = 0;
    UpdateMatrix(&stage->fallingTorches[stage->play.lives]);

    for (i = 0; i < MONA_BATS; i++)
        parts[i] = i;
    for (i = MONA_BATS - 1; i > 0; i--) {
        unsigned int j = REMAINDER(NextMicrogameRandomValue(&gRandom), i + 1);
        int part = parts[i];
        parts[i] = parts[j];
        parts[j] = part;
    }
    for (i = 0; i < MONA_BATS; i++)
        directions[i] = (NextMicrogameRandomValue(&gRandom) & 0x1fff) + (parts[i] << 13);

    for (i = 0; i < MONA_BATS; i++) {
        StageSprite *bat = &stage->bats[i];
        int rotation;
        int distance;
        int angle;
        SetControlVisibility(&stage->bats[i], 1);
        stage->bats[i].x = 128;
        stage->bats[i].y = 70;
        rotation = RandomRange(&gRandom, -0x1000, 0x1000);
        bat->image.rotation = (short)rotation;
        bat->image.scaleX = MONA_BAT_SCALE;
        bat->image.scaleY = MONA_BAT_SCALE;
        UpdateSpriteImageMatrix(&bat->image);
        SET_PRIORITY_1(bat);
        STAGE_SPRITE_SPEED(bat) = speed;
        stage->batStates[i].x = 128 << 12;
        stage->batStates[i].y = 70 << 12;
        if (i == 0) {
            distance = 0;
        } else {
            NextMicrogameRandomValue(&gRandom); /* the value is not used */
            distance = 3;
        }
        angle = (int)(u16)directions[i] >> 4;
        stage->batStates[i].speedX = distance * FX_SinCosTable_[angle * 2 + 1];
        stage->batStates[i].speedY = distance * FX_SinCosTable_[angle * 2];
        stage->batStates[i].scale = MONA_BAT_SCALE;
        stage->batStates[i].scaleSpeed = 0xaa;
        stage->batStates[i].rotation = rotation;
        stage->batStates[i].start = (int)REMAINDER(NextMicrogameRandomValue(&gRandom), 3) + (MONA_BATS - i) * 4 - 1;
    }

    SetSpriteAnimationIndex(&stage->corridorEnd.image, MONA_SEQUENCE_DARK_SHRINKS);
    SetControlVisibility(&stage->corridorEnd, 1);
    SET_PRIORITY_1(&stage->corridorEnd);
    STAGE_SPRITE_SPEED(&stage->corridorEnd) = speed;
    stage->torchX = stage->torches[stage->play.lives].x << 12;
    stage->torchY = stage->torches[stage->play.lives].y << 12;
    stage->torchSpeedX = 0;
    stage->torchSpeedY = 0;
    stage->torchBounced = 0;
    PlaySoundEffect(stage->sound, MONA_SOUND_LOST);
    SetSoundPlayTempo(stage, stage->sound);
}
