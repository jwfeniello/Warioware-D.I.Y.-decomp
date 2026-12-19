/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_UpdateFilm ov021_021ec054_usa_Function
#define SetSpriteAnimationIndex target_0200aa2c
#define QueueCanvasToVram target_01ff87cc
#define LoadTileResourceAt target_02008fac
#define FX_SinCosTable_ target_020ba9c0
#define _s32_div_f target_020b3f68
#define SetControlVisibility target_0200ea20
#define CopyTilemapRectangle target_0200906c
#define PlaySoundIfEnabled target_02005b84
#define MonaStage_ShowCorridor target_021ece94
#define MonaStage_WalkToTemple target_021ed0b4
#define MonaStage_SetDarkness target_021ed220
#define MonaStage_OpenLight target_021ed160
#define FX_Inv target_0208f6e8
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern "C" {
int _s32_div_f(int num, int den);
void SetControlVisibility(StageSprite *, int);
void SetSpriteAnimationIndex(SpriteImage *, int);
void QueueCanvasToVram(CanvasSurface *, int, int);
void LoadTileResourceAt(BgLayer *, int, Tilemap *);
void CopyTilemapRectangle(BgLayer *, int, int, int, int, Tilemap *, int, int);
void PlaySoundIfEnabled(u8 *, int);
void MonaStage_ShowCorridor(MonaStage *);
void MonaStage_WalkToTemple(MonaStage *, StageSprite *, int);
void MonaStage_SetDarkness(MonaStage *, int);
void MonaStage_OpenLight(MonaStage *, int);
int FX_Inv(int);
extern int gMonaFilmStepEnds[];
extern short FX_SinCosTable_[];            /* sine, cosine; 4096 angles */
}

#define SHOW(sprite, visible) SetControlVisibility(&stage->filmSprites[sprite], visible)

/* One tick of the opening film (enum MonaFilmStep), for the hook introDone;
 * returns 1 when it is over. The two explorers are seen from afar, then
 * searching the undergrowth; they find something ("!"); the view moves up
 * along the temple, they walk to its gate, and after a fade to black the
 * corridor appears in their torchlight. */
extern "C" int MonaStage_UpdateFilm(MonaStage *stage, int time)
{
    int done = 0;
    int tick = STAGE_TICKS(time);
    int angle = 0;                 /* of the logo; 0x10000 a full turn */
    int scale = 0x1000;            /* its inverse size */
    int step = stage->filmStep;
    int elapsed;

    if (gMonaFilmStepEnds[step] <= tick && step < MONA_FILM_LIGHT) {
        stage->filmStep = step + 1;
        switch (step + 1) {
        case MONA_FILM_SEARCH:
            SHOW(0, 0);
            SHOW(1, 1);
            SHOW(2, 1);
            SHOW(3, 1);
            gScreens[SCREEN_SUB].layers &= ~STAGE_LAYER_BG3; /* the logo */
            QueueCanvasToVram(&stage->jungleImages[0], STAGE_BOTTOM_BG | 2, 0);
            LoadTileResourceAt(&gMainBg2, 0, &stage->jungleTilemaps[0]);
            QueueCanvasToVram(&stage->jungleImages[1], STAGE_BOTTOM_BG | 3, 0);
            LoadTileResourceAt(&gMainBg3, 0, &stage->jungleTilemaps[1]);
            QueueCanvasToVram(&stage->jungleImages[2], STAGE_TOP_BG | 2, 0);
            LoadTileResourceAt(&gSubBg2, 0, &stage->jungleTilemaps[2]);
            break;
        case MONA_FILM_FOUND:
            SetSpriteAnimationIndex(&stage->filmSprites[1].image, MONA_FILM_SEQUENCE_MONA_PLEASED);
            SHOW(2, 0);
            SetSpriteAnimationIndex(&stage->filmSprites[3].image, MONA_FILM_SEQUENCE_BOTH_PLEASED);
            stage->filmSprites[3].x = 125;
            stage->filmSprites[3].y = 64;
            SHOW(4, 1);
            break;
        case MONA_FILM_TEMPLE:
            SHOW(1, 0);
            SHOW(2, 0);
            SHOW(3, 0);
            SHOW(4, 0);
            QueueCanvasToVram(&stage->templeImage, STAGE_BOTTOM_BG | 2, 0);
            CopyTilemapRectangle(&gMainBg2, 0, 0, 32, 33, &stage->templeTilemap, 0, 25);
            QueueCanvasToVram(&stage->templeImage, STAGE_TOP_BG | 2, 0);
            LoadTileResourceAt(&gSubBg2, 0, &stage->templeTilemap);
            break;
        case MONA_FILM_WALK:
            PlaySoundIfEnabled(stage->play.music, MONA_MUSIC_SESSION_INTRO);
            SHOW(5, 1);
            break;
        case MONA_FILM_CORRIDOR:
            SHOW(5, 0);
            MonaStage_ShowCorridor(stage);
            break;
        case MONA_FILM_LIGHT:
            break;
        }
    }

    step = stage->filmStep;
    elapsed = step != 0 ? tick - gMonaFilmStepEnds[step - 1] : tick;
    switch (step) {
    case MONA_FILM_LOGO:
        /* The logo turns and grows for 30 ticks; then its size settles
         * with a small bounce (`scale` is the inverse of the size). */
        if (elapsed <= 30) {
            SHOW(0, 1);
            angle = (elapsed * -0x14db + 0x271c7) % 0x10000;
            scale = elapsed * -0xf5 + 0xcc + 0x2c00;
        } else if (elapsed <= 36) {
            scale = (elapsed - 30) * 0xcc + 0x1000;
        } else if (tick <= 42) {
            scale = 0x14cc - (elapsed - 36) * 0xcc;
            if (scale < 0x1000)
                scale = 0x1000;
        }
        SetSpriteAnimationIndex(&stage->filmSprites[1].image, MONA_FILM_SEQUENCE_MONA);
        SetSpriteAnimationIndex(&stage->filmSprites[2].image, MONA_FILM_SEQUENCE_LEGS);
        SetSpriteAnimationIndex(&stage->filmSprites[3].image, MONA_FILM_SEQUENCE_CAMERAMAN);
        break;
    case MONA_FILM_TEMPLE: {
        int scroll = 96 - elapsed / 2;
        gStageDisplay.sub.scroll[2][1] = scroll;
        if (scroll < 0)
            gStageDisplay.sub.scroll[2][1] = 0;
        gStageDisplay.main.scroll[2][1] = gStageDisplay.sub.scroll[2][1];
        break;
    }
    case MONA_FILM_WALK:
        MonaStage_WalkToTemple(stage, &stage->filmSprites[5], elapsed);
        break;
    case MONA_FILM_CORRIDOR:
        MonaStage_SetDarkness(stage, MONA_DARKNESS_FULL - elapsed / 2);
        break;
    case MONA_FILM_LIGHT:
        MonaStage_OpenLight(stage, elapsed);
        break;
    }

    stage->filmSprites[0].y = (short)(135 - _s32_div_f(tick, 24));
    int entry = (angle >> 4) * 2;
    int inverse = FX_Inv(scale % 0x10000);
    int sine, cosine;
    int tableCosine = FX_SinCosTable_[entry + 1];
    int tableSine = FX_SinCosTable_[entry];
    cosine = tableCosine * inverse;
    sine = tableSine * inverse;
    cosine >>= 12;
    sine >>= 12;
    gStageDisplay.sub.affine[1].matrix[0] = cosine;
    gStageDisplay.sub.affine[1].matrix[1] = sine;
    gStageDisplay.sub.affine[1].matrix[2] = -sine;
    gStageDisplay.sub.affine[1].matrix[3] = cosine;
    if (tick > MONA_FILM_END)
        done = 1;
    return done;
}
