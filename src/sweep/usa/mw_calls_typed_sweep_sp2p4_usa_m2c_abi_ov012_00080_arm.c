/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawGameStartPictures ov012_021e7014_usa_m2c_abi_sweep_sp2p4_natural
#define ShowArtCapacityDigits ov012_021e87d4_usa_m2c_abi_sweep_sp2p4_byte
#define ShowArtCapacityDigitsAlt ov012_021e88a0_usa_m2c_abi_sweep_sp2p4_natural
#define DrawMicrogameThumbnail target_0202c934
#define InitCanvasSurface target_01ff82f0
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define _s32_div_f target_020b3f68
#define DestructMicrogameRuntime target_01ff9ca0
#define ResetMicrogameRuntime target_01ff9ccc
#define DecodeMicrogameRulesAndInitializeObjects target_01ff9e48
#define OperatorDelete_02002878 target_02002878
#define gRandom target_01ffe200
#define gSaveManagerHigh target_021cad24
#define ConstructMicrogameRuntime_01ff9bc0 target_01ff9bc0
#define Alloc target_02002840
#define NextMicrogameRandomValue target_01ff8024
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#include "wwdiy/microgame_maker.h"

M2C_UNK InitCanvasSurface();
M2C_UNK DestructMicrogameRuntime();
M2C_UNK ResetMicrogameRuntime();
M2C_UNK DecodeMicrogameRulesAndInitializeObjects();
M2C_UNK OperatorDelete_02002878();
M2C_UNK SetSpriteAnimationIndex();
M2C_UNK SetControlVisibility();
M2C_UNK DrawMicrogameThumbnail();
extern M2C_UNK gRandom;
extern M2C_UNK gSaveManagerHigh;
s32 * ConstructMicrogameRuntime_01ff9bc0();
s32 * Alloc();
s32 NextMicrogameRandomValue();

#define RUNTIME_SIZE 0x321E4       /* sizeof(MicrogameRuntime), wwdiy/microgame.h */

/* Builds a temporary microgame runtime on the game being edited (random
 * seed), decodes its rules and draws the game's start into the four
 * pictures: backgroundPicture and scenePicture at full size (24 x 16
 * tiles), the small ones at scale 4 into 8 x 8 tiles. The third argument
 * of DrawMicrogameThumbnail is 0 for the background pictures and 1 for the
 * scene pictures (probably: with the objects). Then frees the runtime. */
void DrawGameStartPictures(MicrogameMaker *scene) {
    s32 *runtime;

    runtime = Alloc(RUNTIME_SIZE);
    if (runtime != NULL) {
        runtime = ConstructMicrogameRuntime_01ff9bc0();
    }
    ResetMicrogameRuntime(runtime, NextMicrogameRandomValue(&gRandom));
    *runtime = M2C_FIELD(&gSaveManagerHigh, s32 *, MAKER_GAME_OFFSET); /* runtime->game */
    DecodeMicrogameRulesAndInitializeObjects(runtime);
    InitCanvasSurface(&scene->backgroundPicture, 0x18, 0x10);
    InitCanvasSurface(&scene->scenePicture, 0x18, 0x10);
    InitCanvasSurface(&scene->smallBackgroundPicture, 8, 8);
    InitCanvasSurface(&scene->smallScenePicture, 8, 8);
    DrawMicrogameThumbnail(runtime, &scene->backgroundPicture, 0, 0, 1);
    DrawMicrogameThumbnail(runtime, &scene->scenePicture, 1, 0, 1);
    DrawMicrogameThumbnail(runtime, &scene->smallBackgroundPicture, 0, 1, 4);
    DrawMicrogameThumbnail(runtime, &scene->smallScenePicture, 1, 1, 4);
    if (runtime == NULL) {
        return;
    }
    DestructMicrogameRuntime(runtime);
    OperatorDelete_02002878(runtime);
}

/* The digits come from the runtime division helper _s32_div_f, which
 * returns the quotient in r0 and the remainder in r1; REMAINDER reads r1.
 * Plain / and % compile to other code here. */
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
extern u64 target_020b3f68_pair();
s32 _s32_div_f();
#define REMAINDER(a, b) SECOND_REG(target_020b3f68_pair((a), (b)))

/* Shows a number of up to three digits on capacityDigits, each digit as
 * sprite animation `first` + digit, hiding the leading zeros. */
#define SHOW_DIGITS(scene, value, first) \
    SetSpriteAnimationIndex((scene)->capacityDigits[CAPACITY_ONES].image, (s16) (REMAINDER(value, 10) + (first))); \
    SetSpriteAnimationIndex((scene)->capacityDigits[CAPACITY_TENS].image, (s16) (REMAINDER(_s32_div_f(value, 10), 10) + (first))); \
    SetSpriteAnimationIndex((scene)->capacityDigits[CAPACITY_HUNDREDS].image, (s16) (REMAINDER(_s32_div_f(value, 100), 10) + (first))); \
    SetControlVisibility(&(scene)->capacityDigits[CAPACITY_ONES], 1); \
    if ((value) >= 10) { \
        shown = 1; \
    } else { \
        shown = 0; \
    } \
    SetControlVisibility(&(scene)->capacityDigits[CAPACITY_TENS], shown); \
    if ((value) >= 100) { \
        shownHundreds = 1; \
    } else { \
        shownHundreds = 0; \
    } \
    SetControlVisibility(&(scene)->capacityDigits[CAPACITY_HUNDREDS], shownHundreds)

/* Shows the free art capacity `value` in the capacity digits. */
void ShowArtCapacityDigits(MicrogameMaker *scene, s32 value) {
    s32 shown;
    s32 shownHundreds;

    SHOW_DIGITS(scene, value, CAPACITY_DIGIT_ANIMATION);
}

/* The same with the second digit set (animations 0xA7 + digit). */
void ShowArtCapacityDigitsAlt(MicrogameMaker *scene, s32 value) {
    s32 shown;
    s32 shownHundreds;

    SHOW_DIGITS(scene, value, CAPACITY_PREVIEW_DIGIT_ANIMATION);
}
