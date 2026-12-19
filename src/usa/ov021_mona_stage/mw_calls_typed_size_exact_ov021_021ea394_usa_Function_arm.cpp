/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_UpdateLostOutro ov021_021ea394_usa_Function
#define CopyWholeTilemap target_02008fac
#define LoadPaletteFromMemory target_02007bac
#define LoadCharacterGraphicsMemory target_02008a28
#define SetControlVisibility target_0200ea20
#define UpdateSpriteImageMatrix target_0200a90c
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
#define gSubBg1 target_021a0b34
#define _s32_div_f target_020b3f68
#define SetStageSpritePosition_ov021 target_021e9458
#define gMainBg1 target_021a0ae4
#define GetPaletteIndexForTarget target_02007eb0
#define gPlayTempo target_020c0b70
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern "C" {
int _s32_div_f(int num, int den);
void SetControlVisibility(StageSprite *, int);
void UpdateSpriteImageMatrix(SpriteImage *);
void SetStageSpritePosition_ov021(StageSprite *, int x, int y);
int GetPaletteIndexForTarget(int);
void LoadPaletteFromMemory(PaletteBuffer *, int, int, int, int);
void LoadCharacterGraphicsMemory(int, int, int, int);
void CopyWholeTilemap(BgLayer *, int, Tilemap *);
extern MonaStageTables gMonaTables;
extern int gMonaLostBottomChars[], gMonaLostTopChars[], gMonaLostBottomPalettes[], gMonaLostTopPalettes[];
}

#define SetSpritePosition SetStageSpritePosition_ov021
/* The floor the torch falls on, in pixels from the top of the top screen. */
#define TORCH_FLOOR 384
/* A tilemap by address: for the same code. */
#define TILEMAP(member, index) \
    ((Tilemap *)((u8 *)stage + (unsigned long)((MonaStage *)0)->member + (index) * sizeof(Tilemap)))
/* Product of two 20.12 numbers. */
#define FX_MUL(a, b) ((a) * (b) / 4096)

#pragma always_inline on
/* Short names for what the stage does to its sprites. */
static inline void SetPosition(StageSprite *sprite, short x, short y) { sprite->x = x; sprite->y = y; }
static inline void UpdateMatrix(StageSprite *sprite) { UpdateSpriteImageMatrix(&sprite->image); }

/* Hook updateLostOutro: the torch of the lost life, burnt out, falls from
 * the top screen to the bottom one, hits the floor and bounces away
 * turning; seven bats fly out of the dark and grow until they are past the
 * player; the corridor shakes from tick 46 to 54. The circle of light
 * closes to black at the start and opens again after tick 92, unless that
 * was the last life. */
extern "C" void MonaStage_UpdateLostOutro(MonaStage *stage, int time)
{
    int tick = STAGE_TICKS(time);
    int speed = _s32_div_f(gPlayTempo << 12, PLAY_TEMPO_BASE);  /* ticks per frame, 20.12 */
    int i;

    if (tick > 24) {
        int x, y;
        stage->torchSpeedY += FX_MUL(speed, 0x800);
        stage->torchX += FX_MUL(stage->torchSpeedX, speed);
        stage->torchY += FX_MUL(stage->torchSpeedY, speed);
        y = stage->torchY >> 12;
        x = stage->torchX >> 12;
        if (y >= TORCH_FLOOR && stage->torchBounced == 0) {
            stage->torchY = TORCH_FLOOR << 12;
            stage->torchSpeedY *= -1;
            stage->torchSpeedY /= 2;
            stage->torchBounced = 1;
            stage->torchSpeedX = 8 << 12;
            y = TORCH_FLOOR;
        }
        SetPosition(&stage->torches[stage->play.lives], x, y);
        SetPosition(&stage->fallingTorches[stage->play.lives], x - 5, y - 246);
        if (stage->torchBounced != 0) {
            StageSprite *torch = &stage->fallingTorches[stage->play.lives];
            torch->image.rotation = (torch->image.rotation + FX_MUL(speed, 0x2aaa)) % 0x10000;
            UpdateMatrix(&stage->fallingTorches[stage->play.lives]);
        }
    }

    for (i = 0; i < MONA_BATS; i++) {
        StageSprite *bat;
        if (tick > 72) {
            SetControlVisibility(&stage->bats[i], 0);
            continue;
        }
        if (tick < stage->batStates[i].start)
            continue;
        bat = &stage->bats[i];
        stage->batStates[i].x += FX_MUL(speed, stage->batStates[i].speedX);
        stage->batStates[i].y += FX_MUL(speed, stage->batStates[i].speedY);
        stage->batStates[i].scale += FX_MUL(speed, stage->batStates[i].scaleSpeed);
        SetSpritePosition(bat, (short)(stage->batStates[i].x >> 12), (short)(stage->batStates[i].y >> 12));
        {
            int scale = stage->batStates[i].scale;
            bat->image.scaleX = scale;
            bat->image.scaleY = scale;
        }
        UpdateSpriteImageMatrix(&bat->image);
        if (stage->batStates[i].scale > MONA_BAT_SCALE_MAX)
            SetControlVisibility(bat, 0);
    }

    if (tick < 46 || tick > 54) {
        LoadPaletteFromMemory(STAGE_PALETTE(STAGE_BOTTOM_BG), gMonaTables.wonBottomPalettes[0], 0, 0, STAGE_PALETTE_BYTES);
        LoadPaletteFromMemory(STAGE_PALETTE(STAGE_TOP_BG), gMonaTables.wonTopPalettes[0], 0, 0, STAGE_PALETTE_BYTES);
        LoadCharacterGraphicsMemory(STAGE_BOTTOM_BG | 2, gMonaTables.wonBottomChars[0], 0, 1);
        CopyWholeTilemap(&gMainBg2, 0, &stage->wonBottom[0]);
        LoadCharacterGraphicsMemory(STAGE_TOP_BG | 2, gMonaTables.wonTopChars[0], 0, 1);
        CopyWholeTilemap(&gSubBg2, 0, &stage->wonTop[0]);
    } else {
        int picture = (tick - 46) / 2;
        if (picture > 3)
            picture = 3;
        LoadPaletteFromMemory(STAGE_PALETTE(STAGE_BOTTOM_BG), gMonaLostBottomPalettes[picture], 0, 0, STAGE_PALETTE_BYTES);
        LoadPaletteFromMemory(STAGE_PALETTE(STAGE_TOP_BG), gMonaLostTopPalettes[picture], 0, 0, STAGE_PALETTE_BYTES);
        LoadCharacterGraphicsMemory(STAGE_BOTTOM_BG | 2, gMonaLostBottomChars[picture], 0, 1);
        CopyWholeTilemap(&gMainBg2, 0, TILEMAP(lostBottom, picture));
        LoadCharacterGraphicsMemory(STAGE_TOP_BG | 2, gMonaLostTopChars[picture], 0, 1);
        CopyWholeTilemap(&gSubBg2, 0, TILEMAP(lostTop, picture));
    }

    if (tick > 92 && stage->play.lives != 0) {
        int light;
        gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG1;
        light = 4 - (tick - 92) / 2;
        if (light < 1)
            light = 1;
        CopyWholeTilemap(&gMainBg1, 0, TILEMAP(lightBottom, light));
        gBgLayers[1].visible = 1;
    } else if (tick > 5) {
        int light;
        gScreens[SCREEN_MAIN].layers |= STAGE_LAYER_BG1;
        light = tick - 6;
        if (light > 5)
            light = 5;
        CopyWholeTilemap(&gMainBg1, 0, TILEMAP(lightBottom, light));
        gBgLayers[1].visible = 1;
    }

    gScreens[SCREEN_SUB].layers |= STAGE_LAYER_BG1;
    if (tick > 4)
        CopyWholeTilemap(&gSubBg1, 0, &stage->lightTop[2]);
    else if (tick > 2)
        CopyWholeTilemap(&gSubBg1, 0, &stage->lightTop[1]);
    else
        CopyWholeTilemap(&gSubBg1, 0, &stage->lightTop[0]);
    gBgLayers[5].visible = 1;
}
