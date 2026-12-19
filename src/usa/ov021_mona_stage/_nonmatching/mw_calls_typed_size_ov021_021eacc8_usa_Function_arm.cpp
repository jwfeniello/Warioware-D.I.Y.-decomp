/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MonaStage_UpdateLevelUp ov021_021eacc8_usa_Function
#define SetControlVisibility target_0200ea20
#define LoadTileResourceAt target_02008fac
#define LoadPaletteFromBuffer target_02007b0c
#define LoadSceneBackgroundCharData target_02008a28
#define MonaStage_SetDarkness target_021ed220
#define PlaySoundIfEnabled target_02005b84
#define LoadPaletteFromMemory target_02007bac
#define QueueObjCharData target_0200b1c0
#define MonaStage_SetBrightness target_021ed250
#define MonaStage_ShowProduct target_021ed1b4
#define IsTouchDown target_020059d8
#define PlaySoundEffect target_02005ba4
#define NextMicrogameRandomValue target_01ff8024
#define gOamSystem target_021a0b70
#define GetPaletteIndexForTarget target_02007eb0
#define gScreens target_020c94f4
#define gMainBg1 target_021a0ae4
#define gBgLayers target_021a0ad0
#define gTouchInput target_020c97d8
#define gRandom target_01ffe200
/* NAMES END */
#include "wwdiy/mona_stage.h"

extern "C" {
void SetControlVisibility(StageSprite *, int);
void MonaStage_SetDarkness(MonaStage *, int);
void MonaStage_SetBrightness(MonaStage *, int);
void MonaStage_ShowProduct(MonaStage *, int);
int IsTouchDown(void *);
void PlaySoundEffect(u8 *, int);
void PlaySoundIfEnabled(u8 *, int);
int GetPaletteIndexForTarget(int);
void LoadPaletteFromMemory(PaletteBuffer *, int, int, int, int);
void LoadPaletteFromBuffer(PaletteBuffer *, u8 *, int);
void LoadSceneBackgroundCharData(int, void *, int, int);
void LoadTileResourceAt(BgLayer *, int, Tilemap *);
void QueueObjCharData(OamSystem *, int, u8 *, int, int);
unsigned int NextMicrogameRandomValue(RandomState *);
extern MonaStageTables gMonaTables;
extern int gMonaProductWeights[];
extern u8 gMonaShopPalette[], gMonaShopBottomChars[], gMonaShopTopChars[], gMonaShopSpriteChars[];
extern u8 gMonaSpritePalette[], gMonaBottomSpriteChars[];
}

/* The screen's layers, written so that the compiler loads the field's own
 * address. */
#define LAYERS(screen) (*(unsigned int *)&gScreens[screen].layers)

#define SHOW_CORRIDOR_SPRITES(on)                                  \
    do {                                                           \
        int n;                                                     \
        for (n = 0; n < MONA_TORCHES; n++) {                       \
            SetControlVisibility(&stage->torches[n], on);          \
            SetControlVisibility(&stage->fallingTorches[n], on);   \
        }                                                          \
        for (n = 0; n < MONA_SCORE_DIGITS; n++)                    \
            SetControlVisibility(&stage->scoreDigits[n], on);      \
        SetControlVisibility(&stage->corridorEnd, on);             \
        SetControlVisibility(&stage->logo, on);                    \
    } while (0)

#define SHOW_LIGHT(index)                                          \
    do {                                                           \
        LoadTileResourceAt(&gMainBg1, 0, (Tilemap *)((u8 *)stage + \
            (unsigned long)((MonaStage *)0)->lightBottom + (index) * sizeof(Tilemap))); \
        gBgLayers[1].visible = 1;                                  \
    } while (0)

/* Hook updateLevelUp: the level-up screen. The logo slides in and the
 * light closes; at tick 118 the "Home Treasure Shop Channel" comes on for
 * 240 ticks, with Mona selling one of eight golden products, drawn by
 * chance: the higher the level, the likelier the dear ones. A touch buys
 * it ("Thank you!", "Sold Out"). Then back to the corridor, and the logo
 * slides out. */
extern "C" void MonaStage_UpdateLevelUp(MonaStage *stage, int time)
{
    int tick = STAGE_TICKS(time);
    int i;

    /* This step's animation. */
    switch (stage->levelUpStep) {
    case MONA_LEVEL_UP_LOGO:
        if (tick >= 102) {
            int light = tick - 102 + 1;
            if (light > 5)
                light = 5;
            SHOW_LIGHT(light);
        }
        if (tick >= 110) {
            int darkness = (tick - 110) * 5 + MONA_DARKNESS_MIN;
            MonaStage_SetDarkness(stage, darkness);
            if (darkness > MONA_DARKNESS_MIN) {
                for (i = 0; i < MONA_TORCHES; i++) {
                    SetControlVisibility(&stage->torches[i], 0);
                    SetControlVisibility(&stage->fallingTorches[i], 0);
                }
                for (i = 0; i < MONA_SCORE_DIGITS; i++)
                    SetControlVisibility(&stage->scoreDigits[i], 0);
                SetControlVisibility(&stage->corridorEnd, 0);
                SetControlVisibility(&stage->logo, 0);
            }
        }
        if (tick >= 10) {
            stage->logo.x = (short)(stage->logo.x - 7);
            if (stage->logo.x < 180)
                stage->logo.x = 180;
        }
        break;
    case MONA_LEVEL_UP_SHOP: {
        int elapsed = tick - MONA_LEVEL_UP_SHOP_START;
        if (IsTouchDown(&gTouchInput)) {
            if ((stage->shopSprites[MONA_SHOP_OFFER].flags >> PLAY_WIDGET_VISIBLE_BIT) & 1)
                PlaySoundEffect(stage->sound, MONA_SOUND_BUY);
            SetControlVisibility(&stage->shopSprites[MONA_SHOP_OFFER], 0);
            SetControlVisibility(&stage->shopSprites[MONA_SHOP_WINK], 1);
            SetControlVisibility(&stage->shopSprites[MONA_SHOP_THANKS], 1);
            SetControlVisibility(&stage->shopSprites[MONA_SHOP_SOLD_OUT], 1);
        }
        MonaStage_SetBrightness(stage, elapsed >= 230 ? -((elapsed - 230) << 3) : 0);
        break;
    }
    case MONA_LEVEL_UP_RETURN: {
        int elapsed = tick - MONA_LEVEL_UP_SHOP_END;
        if (elapsed < 3) {
            int darkness = elapsed * 8 - 16; /* at most 0, so MonaStage_SetDarkness takes 6 */
            MonaStage_SetDarkness(stage, darkness);
            for (i = 0; i < MONA_TORCHES; i++)
                SetControlVisibility(&stage->torches[i], 1);
            if (darkness <= MONA_DARKNESS_MIN) {
                for (i = 0; i < MONA_TORCHES; i++)
                    SetControlVisibility(&stage->torches[i], 1);
                for (i = 0; i < MONA_SCORE_DIGITS; i++)
                    SetControlVisibility(&stage->scoreDigits[i], 1);
                SetControlVisibility(&stage->corridorEnd, 1);
                SetControlVisibility(&stage->logo, 1);
            }
        }
        if (elapsed >= 76) {
            int light = 5 - (elapsed - 76) / 2;
            if (light < 1)
                light = 1;
            SHOW_LIGHT(light);
        }
        if (elapsed > 86) {
            stage->logo.x = (short)(stage->logo.x + 7);
            if (stage->logo.x > 304)
                stage->logo.x = 304;
        }
        break;
    }
    }

    /* On to the next step. */
    switch (stage->levelUpStep) {
    case MONA_LEVEL_UP_LOGO: {
        int row;
        int random;
        int product;
        int j;
        if (tick < MONA_LEVEL_UP_SHOP_START)
            return;
        LAYERS(SCREEN_MAIN) &= ~STAGE_LAYER_BG1;
        LAYERS(SCREEN_SUB) &= ~STAGE_LAYER_BG1;
        LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_BOTTOM_BG), gMonaShopPalette, 0);
        LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_TOP_BG), gMonaShopPalette, 0);
        LoadSceneBackgroundCharData(STAGE_BOTTOM_BG | 2, gMonaShopBottomChars, 0, 1);
        LoadSceneBackgroundCharData(STAGE_TOP_BG | 2, gMonaShopTopChars, 0, 1);
        LoadTileResourceAt(&gMainBg2, 0, &stage->shopBottom);
        LoadTileResourceAt(&gSubBg2, 0, &stage->shopTop);
        SHOW_CORRIDOR_SPRITES(0);
        LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_BOTTOM_OBJ), gMonaShopPalette, 0);
        QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE, gMonaShopSpriteChars, 0, 1);
        /* The row of weights. The table has 9 rows, so from the tenth level
         * up this reads past it: six zeros and then the string "5CGPMn",
         * which always picks product 6 ("Gold Statue 3"). Probably a bug;
         * 8 was meant. */
        row = stage->play.level - 1;
        if (row < 0)
            row = 0;
        if (row > 8)
            row = 9;
        random = NextMicrogameRandomValue(&gRandom) & 0xff;
        product = 0;
        for (j = 0; j < MONA_PRODUCTS; j++) {
            int weight = gMonaProductWeights[row * MONA_PRODUCTS + j];
            if (random < weight) {
                product = j;
                break;
            }
            random -= weight;
        }
        MonaStage_ShowProduct(stage, product);
        for (i = 0; i < MONA_SHOP_SPRITES; i++)
            SetControlVisibility(&stage->shopSprites[i], i <= MONA_SHOP_SHOWN - 1 ? 1 : 0);
        stage->levelUpStep = MONA_LEVEL_UP_SHOP;
        PlaySoundIfEnabled(stage->play.music, MONA_MUSIC_SHOP);
        break;
    }
    case MONA_LEVEL_UP_SHOP:
        if (tick < MONA_LEVEL_UP_SHOP_END)
            return;
        LAYERS(SCREEN_MAIN) |= STAGE_LAYER_BG1;
        LAYERS(SCREEN_SUB) |= STAGE_LAYER_BG1;
        gStageDisplay.main.blend[STAGE_BLEND_TOP_LAYERS] = STAGE_LAYER_BG1;
        gStageDisplay.main.blend[STAGE_BLEND_BOTTOM_LAYERS] = STAGE_LAYER_BG2;
        gStageDisplay.main.blendMode = DISPLAY_BLEND_ALPHA;
        gStageDisplay.sub.blend[STAGE_BLEND_TOP_LAYERS] = STAGE_LAYER_BG1;
        gStageDisplay.sub.blend[STAGE_BLEND_BOTTOM_LAYERS] = STAGE_LAYER_BG2;
        gStageDisplay.sub.blendMode = DISPLAY_BLEND_ALPHA;
        LoadPaletteFromMemory(STAGE_PALETTE(STAGE_BOTTOM_BG), gMonaTables.wonBottomPalettes[0], 0, 0, STAGE_PALETTE_BYTES);
        LoadPaletteFromMemory(STAGE_PALETTE(STAGE_TOP_BG), gMonaTables.wonTopPalettes[0], 0, 0, STAGE_PALETTE_BYTES);
        LoadSceneBackgroundCharData(STAGE_BOTTOM_BG | 2, (void *)gMonaTables.wonBottomChars[0], 0, 1);
        LoadTileResourceAt(&gMainBg2, 0, &stage->wonBottom[0]);
        LoadSceneBackgroundCharData(STAGE_TOP_BG | 2, (void *)gMonaTables.wonTopChars[0], 0, 1);
        LoadTileResourceAt(&gSubBg2, 0, &stage->wonTop[0]);
        LoadPaletteFromBuffer(STAGE_PALETTE(STAGE_BOTTOM_OBJ), gMonaSpritePalette, 0);
        QueueObjCharData(&gOamSystem, GRAPHICS_MAIN_ENGINE, gMonaBottomSpriteChars, 0, 1);
        stage->logo.x = 180;
        stage->logo.y = 130;
        for (i = 0; i < MONA_SHOP_SPRITES; i++)
            SetControlVisibility(&stage->shopSprites[i], 0);
        stage->levelUpStep = MONA_LEVEL_UP_RETURN;
        PlaySoundIfEnabled(stage->play.music, MONA_MUSIC_SHOP_END);
        break;
    }
}
