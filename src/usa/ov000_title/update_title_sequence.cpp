#include "wwdiy/title_screen.h"
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;

/* The touch state GetTouchPosition returns. */
struct TouchPosition {
  u16 x;
  u16 y;
  u16 touching;
};
/* The scene's control (SceneBase.control): virtual slot 3 is its update. */
struct TitleControl {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void Update(int frameTime);
};
/* SceneSprite.flags: bit 3 is set while SetControlVisibility shows it. */
struct SpriteFlags {
  u8 low : 3;
  u8 shown : 1;
  u8 high : 4;
};

extern "C" {
extern u8 gRandom[], gSound[], gTouchInput[], str_TitleO_NCLR[], str_TitleO_NCGR_P[];
/* The time limit of each step, in frames. */
extern s32 UpdateTitleSequence_data_021e1e68[];
extern SceneCallback gTitleCallbacks[];
unsigned NextMicrogameRandomValue(u8 *random);
int RandomRangeInclusive_01ff80b4(u8 *random, int low, int high);
void AdvanceStepSequence(TitleSequence *, int frameTime);
void SetTitleBrightnessDark(TitleScreen *, int layers, int level);
void SetTitleBrightnessLight(TitleScreen *, int layers, int level);
void ShowOpeningCaption(TitleScreen *, int number, int time);
void HideOpeningCaptions(TitleScreen *, int number, int time);
void LoadTitlePalette(TitleScreen *, int target, int index);
void LoadTitlePanelMainBg0(TitleScreen *, int panel);
void LoadTitlePanelSubBg0(TitleScreen *, int panel);
void LoadTitlePanelMainBg1(TitleScreen *, int panel);
void LoadTitlePanelSubBg1(TitleScreen *, int panel);
void ScrollIntroScreenLayers(TitleScreen *);
void ScrollIntroBackgroundRows(TitleScreen *);
void LayoutTitleScreen(TitleScreen *);
void LayoutIntroScreen(TitleScreen *);
void ShowTitle(TitleScreen *);
void MoveTitleSprite(SceneSprite *, int x, int y);
void QueueCanvasToVram(CanvasSurface *, int target, int offset);
void CopyTilemapRectangle(BgLayer *, unsigned x, unsigned y, unsigned width, unsigned height,
                          TitleTilemap *source, unsigned sourceX, unsigned sourceY);
void CopyWholeTilemap(BgLayer *, int offset, TitleTilemap *source);
void SetTilemapFormatAndSize(BgLayer *, short size, int format);
void FillTilemapRange(BgLayer *, unsigned short cell);
void StopMusic(u8 *sound, int fadeFrames);
void PlayMusicOnce(u8 *sound, int sequence);
void PlaySoundEffect(u8 *handle, int effect);
int InterpolateQuadratic(int x, int start, int end, int first, int last);
int InterpolateQuadraticOut(int x, int start, int end, int first, int last);
int LinearInterpolate(int x, int start, int end, int first, int last);
void SetSpriteAnimationIfChanged(u8 *image, int sequence);
void SetSpriteAnimationIndex(u8 *image, short sequence);
void UpdateSpriteImageMatrix(u8 *image);
void SetControlVisibility(void *control, unsigned char visible);
TouchPosition *GetTouchPosition(u8 *);
int WasTouchReleased(u8 *);
int WasTouchPressed(u8 *);
int GetPaletteIndexForTarget(int target);
void LoadPaletteFile(PaletteBuffer *, u8 *path, int offset);
void LoadObjCharFile(int target, u8 *path, int offset, int compressed);
void StartDisplayFade(SceneFade *, int mode, int frames, int hold, unsigned char toBlack);
}

/* The time limit of the current step. */
#define LIMIT UpdateTitleSequence_data_021e1e68[title->sequence.step]
/* The frame time: field 0x1C of the scene's virtual base, found through the
 * offset in vtable[-3]. */
#define FRAME_TIME(title) (*(int *)((u8 *)(title) + *(int *)(*(u8 **)(title) - 0xC) + 0x1C))
/* ScreenSettings.layers. */
#define LAYERS_SPRITES 0x10
#define LAYERS_BG0 0x11                /* and the sprites */
#define LAYERS_BG1 0x12
#define LAYERS_BOTH 0x13
#define MAIN_BG (GRAPHICS_MAIN_ENGINE | GRAPHICS_BG)
#define SUB_BG (GRAPHICS_SUB_ENGINE | GRAPHICS_BG)
#define WHITE 0x7FFF
#define SHOWN(sprite) (((SpriteFlags *)&(sprite).flags)->shown)
/* A list's x, which SceneList pads. */
#define LIST_X(list) (*(short *)((u8 *)&(list) + 0x14))
/* &title->images[24] (0x28A8), reached as 0xE8 + 0x27C0 as in
 * LayoutTitleScreen; written plainly it compiles to 0xA8 + 0x2800. */
struct TitleBlock {
  u8 pad[0x27C0];
  CanvasSurface image;
};
#define MAIN_TITLE_IMAGE(title) (&((TitleBlock *)((u8 *)(title) + 0xE8))->image)

#pragma always_inline on
static inline int FramesInStep(const TitleSequence *sequence) { return sequence->time >> 12; }
static inline int SpriteX(const SceneSprite *sprite) { return sprite->x; }
static inline void MoveSpriteX(SceneSprite *sprite, int distance) { sprite->x += distance; }
/* The scale of the sprite's image, 20.12. */
static inline void SetSpriteScale(SceneSprite *sprite, int scale) {
  *(int *)(sprite->image + 0xC) = scale;
  *(int *)(sprite->image + 0x10) = scale;
}

/* Vtable slot 5, every frame: runs the opening and the title as a sequence of
 * 16 steps (TitleScreen.sequence), each with its time limit. A step moves its
 * layers and sprites and shows its captions by the frames since it began, and
 * at the limit sets up the pictures of the next one. The names below (Op01,
 * OpB02, ...) are the picture files in Menu/Title; in the names of the panels
 * B is the main screen, T the sub screen above it. */
extern "C" void UpdateTitleSequence(TitleScreen *title) {
  int t;  // frames since the step began
  int i;
  int odd;

  NextMicrogameRandomValue(gRandom);
  AdvanceStepSequence(&title->sequence, FRAME_TIME(title));
  t = FramesInStep(&title->sequence);

  switch (title->sequence.step) {
  // The Nintendo logo fades out; Op01 is loaded across both screens.
  case 0:
    if (t >= LIMIT - 30)
      SetTitleBrightnessDark(title, LAYERS_BOTH, (LIMIT - t) / 2 - 16);
    if (t < LIMIT)
      break;
    gScreens[SCREEN_MAIN].bgScroll[0][1] = 0;
    gScreens[SCREEN_SUB].bgScroll[0][1] = 0;
    QueueCanvasToVram(&title->images[1], MAIN_BG | SUB_BG, 0);
    LoadTitlePalette(title, MAIN_BG, 1);
    LoadTitlePalette(title, SUB_BG, 1);
    CopyTilemapRectangle(&gSubBg0, 0, 0, 32, 51, &title->tilemaps[2], 0, 0);
    CopyTilemapRectangle(gBgLayers, 0, 0, 32, 51, &title->tilemaps[2], 0, 24);
    StopMusic(gSound, 0);
    PlayMusicOnce(gSound, 333);
    title->sequence.next = 1;
    break;
  // Captions "Diamond City" and "Crygor Labs": both screens scroll down Op01.
  case 1:
    ShowOpeningCaption(title, 1, 83);
    HideOpeningCaptions(title, 1, 179);
    ShowOpeningCaption(title, 3, 394);
    if (t < 64)
      SetTitleBrightnessDark(title, LAYERS_BOTH, t / 4 - 16);
    if (t < 270 && t > 179)
      gScreens[SCREEN_MAIN].bgScroll[0][1] = InterpolateQuadratic(t, 179, 270, 0, 103);
    if (t >= 270 && t < 394)
      gScreens[SCREEN_MAIN].bgScroll[0][1] = InterpolateQuadraticOut(t, 270, 394, 103, 206);
    if (gScreens[SCREEN_MAIN].bgScroll[0][1] > 206)
      gScreens[SCREEN_MAIN].bgScroll[0][1] = 206;
    gScreens[SCREEN_SUB].bgScroll[0][1] = gScreens[SCREEN_MAIN].bgScroll[0][1];
    if (t < LIMIT)
      break;
    HideOpeningCaptions(title, 3, 0);
    gScreens[SCREEN_MAIN].bgScroll[0][1] = 0;
    gScreens[SCREEN_SUB].bgScroll[0][1] = 0;
    LoadTitlePanelMainBg0(title, 10);
    LoadTitlePanelSubBg0(title, 18);
    gScreens[SCREEN_MAIN].layers = LAYERS_BOTH;
    LoadTitlePanelMainBg1(title, 3);
    SetControlVisibility(&title->actors[0], 1);
    title->sequence.next = 2;
    break;
  // OpB02 and OpT02, with Op02Cry on BG1 and actor 0.
  case 2:
    if (t < LIMIT)
      break;
    LoadTitlePanelMainBg0(title, 11);
    gScreens[SCREEN_MAIN].layers = LAYERS_BG0;
    SetControlVisibility(&title->actors[0], 0);
    title->sequence.next = 3;
    break;
  // "Dr. Crygor", OpB03. At the end OpB02 again, and the sparks are set up.
  case 3:
    ShowOpeningCaption(title, 4, 30);
    if (t < LIMIT)
      break;
    HideOpeningCaptions(title, 4, 0);
    LoadTitlePanelMainBg0(title, 10);
    gScreens[SCREEN_MAIN].layers = LAYERS_BOTH;
    LoadTitlePanelMainBg1(title, 3);
    SetControlVisibility(&title->actors[0], 1);
    for (int i = 0; i < 32; i++) {
      title->sparks[i].x = RandomRangeInclusive_01ff80b4(gRandom, 160, 224);
      title->sparks[i].x <<= 12;
      title->sparks[i].y = RandomRangeInclusive_01ff80b4(gRandom, 30, 80);
      title->sparks[i].y <<= 12;
      title->sparks[i].speedX = RandomRangeInclusive_01ff80b4(gRandom, -0x6000, -0x2000);
      title->sparks[i].speedY = RandomRangeInclusive_01ff80b4(gRandom, 0, 0x4000);
      title->sparks[i].scale = 0x200;
      title->sparks[i].delay = i * 4;
      SceneSprite *s = &title->particles[i];
      MoveTitleSprite(s, (s16)(title->sparks[i].x >> 12),
                      (s16)(title->sparks[i].y >> 12));
      SetSpriteScale(s, title->sparks[i].scale);
      UpdateSpriteImageMatrix(s->image);
      SetControlVisibility(&title->particles[i], 0);
    }
    title->sequence.next = 4;
    break;
  // From frame 80 on the sparks fly, and BG1 switches between Op04Cry01 and
  // Op04Cry02 every 6 frames.
  case 4:
    if (t >= 80) {
      SetSpriteAnimationIfChanged(title->actors[0].image, 2);
      SetControlVisibility(&title->particleList, 1);
      for (int i = 0; i < 32; i++) {
        if (title->sparks[i].delay != 0) {
          title->sparks[i].delay = title->sparks[i].delay - 1;
        } else {
          title->sparks[i].x =
              (title->sparks[i].speedX >> 12) * title->sparks[i].scale + title->sparks[i].x;
          title->sparks[i].y =
              (title->sparks[i].speedY >> 12) * title->sparks[i].scale + title->sparks[i].y;
          SceneSprite *s = &title->particles[i];
          title->sparks[i].scale = title->sparks[i].scale + 0x80;
          SetControlVisibility(&title->particles[i], 1);
          MoveTitleSprite(s, (s16)(title->sparks[i].x >> 12),
                          (s16)(title->sparks[i].y >> 12));
          SetSpriteScale(s, title->sparks[i].scale);
          UpdateSpriteImageMatrix(s->image);
        }
      }
    }
    if (t >= 85) {
      if ((t - 85) % 12 < 6)
        LoadTitlePanelMainBg1(title, 4);
      else
        LoadTitlePanelMainBg1(title, 5);
    }
    if (t < LIMIT)
      break;
    LoadTitlePanelMainBg0(title, 12);
    LoadTitlePanelSubBg0(title, 19);
    gScreens[SCREEN_MAIN].layers = LAYERS_BG0;
    SetControlVisibility(&title->particleList, 0);
    SetControlVisibility(&title->actors[0], 0);
    title->sequence.next = 5;
    SetTitleBrightnessLight(title, LAYERS_BOTH, 16);
    break;
  // After a white flash OpB05a, from frame 120 OpB05b, with OpT05 above.
  case 5:
    if (t <= 48)
      SetTitleBrightnessLight(title, LAYERS_BOTH, 16 - t / 3);
    if (t >= LIMIT - 32)
      SetTitleBrightnessDark(title, LAYERS_BOTH, (LIMIT - t) / 2 - 16);
    if (t >= 120)
      LoadTitlePanelMainBg0(title, 13);
    if (t >= 210) {
      SetControlVisibility(&title->actors[1], 1);
      SetControlVisibility(&title->actors[2], 1);
    }
    if (t < LIMIT)
      break;
    SetTitleBrightnessDark(title, LAYERS_BOTH & ~LAYERS_SPRITES, -16);
    SetControlVisibility(&title->actors[1], 0);
    SetControlVisibility(&title->actors[2], 0);
    title->sequence.next = 6;
    break;
  // Both backgrounds are black; actors 3 to 9 appear one after the other.
  case 6:
    if (!SHOWN(title->actors[3]) && t >= 5) {
      SetControlVisibility(&title->actors[3], 1);
      SetSpriteAnimationIndex(title->actors[3].image, 17);
    }
    if (!SHOWN(title->actors[4]) && t >= 70) {
      SetControlVisibility(&title->actors[4], 1);
      SetSpriteAnimationIndex(title->actors[4].image, 16);
    }
    // Never runs, as actor 4 is shown since frame 70. Probably actor 5 was
    // meant: it is hidden with the others below, but nothing ever shows it.
    if (!SHOWN(title->actors[4]) && t >= 143) {
      SetControlVisibility(&title->actors[4], 1);
      SetSpriteAnimationIndex(title->actors[4].image, 17);
    }
    if (!SHOWN(title->actors[6]) && t >= 24) {
      SetControlVisibility(&title->actors[6], 1);
      SetSpriteAnimationIndex(title->actors[6].image, 17);
    }
    if (!SHOWN(title->actors[7]) && t >= 162) {
      SetControlVisibility(&title->actors[7], 1);
      SetSpriteAnimationIndex(title->actors[7].image, 16);
    }
    if (!SHOWN(title->actors[8]) && t >= 178) {
      SetControlVisibility(&title->actors[8], 1);
      SetSpriteAnimationIndex(title->actors[8].image, 17);
    }
    if (t >= 140) {
      SetControlVisibility(&title->actors[9], 1);
      title->actors[9].x = title->actors[9].x - 4;
      title->actors[9].y = title->actors[9].y - 1;
    }
    if (t < LIMIT)
      break;
    LoadTitlePanelMainBg0(title, 14);
    LoadTitlePanelSubBg0(title, 20);
    for (int i = 3; i <= 9; i++)
      SetControlVisibility(&title->actors[i], 0);
    title->sequence.next = 7;
    break;
  // "Super MakerMatic 21", OpB07 and OpT07.
  case 7:
    ShowOpeningCaption(title, 5, 52);
    if (t <= 32)
      SetTitleBrightnessDark(title, LAYERS_BOTH, t / 2 - 16);
    if (t >= LIMIT - 32)
      SetTitleBrightnessDark(title, LAYERS_BOTH, (LIMIT - t) / 2 - 16);
    if (t < LIMIT)
      break;
    HideOpeningCaptions(title, 5, 0);
    LoadTitlePanelMainBg0(title, 15);
    LoadTitlePanelSubBg0(title, 21);
    for (int i = 10; i <= 17; i++)
      SetControlVisibility(&title->actors[i], 1);
    SetControlVisibility(&title->actors[34], 1);
    SetControlVisibility(&title->actors[35], 1);
    title->actors[15].x = title->actors[15].x + 150;
    title->actors[16].x = title->actors[16].x + 150;
    title->sequence.next = 8;
    break;
  // OpB08 and OpT08: actors 11 to 14 drift to the right, a pixel every other
  // frame, and start again on the left.
  case 8:
    if (t >= 165 && t < 240) {
      title->actors[15].x = title->actors[15].x - 2;
      title->actors[16].x = title->actors[16].x - 2;
      if (title->actors[15].x < 190)
        title->actors[15].x = 190;
      if (title->actors[16].x < 190)
        title->actors[16].x = 190;
      SetControlVisibility(&title->actors[15], 0);
    } else if (t >= 240) {
      SetControlVisibility(&title->actors[15], 1);
      SetControlVisibility(&title->actors[16], 0);
    }
    odd = t % 2;
    for (i = 11; i <= 14; i++) {
      if (odd)
        title->actors[i].x = title->actors[i].x + 1;
      if (SpriteX(&title->actors[i]) > 288)
        MoveSpriteX(&title->actors[i], -400);
    }
    if (t <= 32)
      SetTitleBrightnessDark(title, LAYERS_BOTH, t / 2 - 16);
    if (t < LIMIT)
      break;
    SetSpriteAnimationIndex(title->actors[16].image, 23);
    SetControlVisibility(&title->actors[16], 1);
    title->sequence.next = 9;
    break;
  // Captions 6 to 8, on the same pictures; at the end actors 11 to 14 slide to
  // their places.
  case 9:
    ShowOpeningCaption(title, 6, 0);
    HideOpeningCaptions(title, 6, 115);
    ShowOpeningCaption(title, 7, 381);
    HideOpeningCaptions(title, 7, 487);
    ShowOpeningCaption(title, 8, 563);
    HideOpeningCaptions(title, 8, 643);
    if (t >= 380) {
      SetSpriteAnimationIfChanged(title->actors[16].image, 25);
      SetControlVisibility(&title->actors[16], 1);
    } else if (t >= 300) {
      SetControlVisibility(&title->actors[16], 0);
    } else if (t >= 205 && t < 300) {
      SetSpriteAnimationIfChanged(title->actors[16].image, 24);
      SetControlVisibility(&title->actors[16], 1);
    } else if (t >= 115) {
      SetControlVisibility(&title->actors[16], 0);
    }
    if (t >= 643) {
      SetControlVisibility(&title->actors[18], 0);
    } else if (t >= 563) {
      SetSpriteAnimationIfChanged(title->actors[17].image, 13);
      SetSpriteAnimationIfChanged(title->actors[18].image, 14);
      SetControlVisibility(&title->actors[18], 1);
    } else if (t >= 509) {
      SetSpriteAnimationIfChanged(title->actors[17].image, 15);
    }
    if (t >= 753)
      SetControlVisibility(&title->actors[19], 1);
    odd = t % 2;
    for (int i = 11; i <= 14; i++) {
      int lim = LIMIT;
      if (t >= lim - 300) {
        int start = InterpolateQuadraticOut(t, lim - 300, lim, 0, 88) + 40;
        title->actors[i].x = start + (i - 11) * 100;
      } else if (odd) {
        title->actors[i].x = title->actors[i].x + 1;
      }
      if (SpriteX(&title->actors[i]) > 288)
        MoveSpriteX(&title->actors[i], -400);
    }
    if (t >= LIMIT - 14)
      SetControlVisibility(&title->actors[10], 0);
    if (t < LIMIT)
      break;
    SetControlVisibility(&title->actors[19], 0);
    SetControlVisibility(&title->actors[10], 0);
    title->sequence.next = 10;
    break;
  // Caption 9; the shadow pictures (OpTsu, OpB08S, OpT08S) come up in 3 steps.
  case 10:
    ShowOpeningCaption(title, 9, 552);
    HideOpeningCaptions(title, 9, 659);
    if (t <= 4) {
      gScreens[SCREEN_SUB].layers = LAYERS_BOTH;
      LoadTitlePanelSubBg1(title, 22);
    } else if (t <= 8) {
      for (int i = 12; i <= 14; i++)
        SetControlVisibility(&title->actors[i], 0);
      gScreens[SCREEN_MAIN].layers = LAYERS_BOTH;
      LoadTitlePanelMainBg1(title, 16);
      LoadTitlePanelSubBg1(title, 23);
    } else if (t <= 12) {
      LoadTitlePanelMainBg1(title, 17);
      LoadTitlePanelSubBg1(title, 24);
    }
    if (t <= 317) {
      if (t >= 80)
        SetControlVisibility(&title->actors[20], 1);
      if (t >= 159)
        SetControlVisibility(&title->actors[21], 1);
      if (t >= 236)
        SetControlVisibility(&title->actors[22], 1);
    } else {
      SetControlVisibility(&title->actors[20], 0);
      SetControlVisibility(&title->actors[21], 0);
      SetControlVisibility(&title->actors[22], 0);
    }
    if ((t >= 80 && t < 137) || (t >= 159 && t < 218) ||
        (t >= 236 && t < 297) || (t >= 326 && t < 382))
      SetControlVisibility(&title->actors[18], 1);
    else
      SetControlVisibility(&title->actors[18], 0);
    if (t >= 503) {
      SetSpriteAnimationIfChanged(title->actors[16].image, 26);
      SetControlVisibility(&title->actors[16], 1);
      SetSpriteAnimationIfChanged(title->actors[19].image, 34);
      SetControlVisibility(&title->actors[19], 1);
      SetControlVisibility(&title->actors[24], 1);
      SetControlVisibility(&title->actors[15], 0);
      SetControlVisibility(&title->actors[23], 0);
    } else if (t >= 326) {
      SetControlVisibility(&title->actors[23], 1);
    }
    if (t < LIMIT)
      break;
    title->scrollStartX = 0x38000;
    title->scrollY = 0xb8000;
    title->scrollX = 0x100000;
    gScreens[SCREEN_MAIN].bgScroll[0][1] = 0;
    gScreens[SCREEN_SUB].bgScroll[0][1] = 0;
    gScreens[SCREEN_MAIN].bgScroll[1][1] = 0;
    gScreens[SCREEN_SUB].bgScroll[1][1] = 0;
    gScreens[SCREEN_MAIN].bgScroll[0][0] = title->scrollX >> 12;
    gScreens[SCREEN_SUB].bgScroll[0][0] = title->scrollX >> 12;
    gScreens[SCREEN_MAIN].bgScroll[1][0] = 0;
    gScreens[SCREEN_SUB].bgScroll[1][0] = 0;
    gScreens[SCREEN_MAIN].layers = LAYERS_BOTH;
    gScreens[SCREEN_SUB].layers = LAYERS_BOTH;
    QueueCanvasToVram(&title->images[5], MAIN_BG | SUB_BG | 1, 0);
    QueueCanvasToVram(&title->images[6], MAIN_BG | SUB_BG, 0);
    LoadTitlePalette(title, MAIN_BG, 5);
    LoadTitlePalette(title, MAIN_BG, 4);
    LoadTitlePalette(title, SUB_BG, 5);
    LoadTitlePalette(title, SUB_BG, 4);
    gScreens[SCREEN_MAIN].bg0ScreenSize = 1;
    gScreens[SCREEN_SUB].bg0ScreenSize = 1;
    gScreens[SCREEN_MAIN].bg1ScreenSize = 1;
    gScreens[SCREEN_SUB].bg1ScreenSize = 1;
    SetTilemapFormatAndSize(&gSubBg0, 3, 0);
    SetTilemapFormatAndSize(gBgLayers, 3, 0);
    SetTilemapFormatAndSize(&gSubBg1, 3, 0);
    SetTilemapFormatAndSize(&gMainBg1, 3, 0);
    CopyTilemapRectangle(&gSubBg0, 32, 0, 32, 24, &title->tilemaps[7], 0, 0);
    CopyTilemapRectangle(gBgLayers, 32, 0, 32, 24, &title->tilemaps[7], 0, 24);
    ScrollIntroScreenLayers(title);
    for (int i = 10; i <= 24; i++)
      SetControlVisibility(&title->actors[i], 0);
    SetControlVisibility(&title->actors[25], 1);
    SetControlVisibility(&title->actors[26], 1);
    title->sequence.next = 11;
    break;
  // Caption 10, Op09: BG0 scrolls in sideways over the scene of OpWa09.
  case 11:
    ShowOpeningCaption(title, 10, 38);
    HideOpeningCaptions(title, 10, 203);
    if (t <= 115) {
      title->scrollStartX = LinearInterpolate(t, 0, 115, 0x38000, 0);
      title->scrollY = InterpolateQuadraticOut(t, 0, 115, 0xb8000, 0x8000);
    }
    if (t >= 226 && t <= 263) {
      title->scrollX = InterpolateQuadraticOut(t, 226, 263, 0x100000, -0x48000);
      CopyTilemapRectangle(&gSubBg0, 0, 0, 32, 24, &title->tilemaps[8], 0, 0);
      CopyTilemapRectangle(gBgLayers, 0, 0, 32, 24, &title->tilemaps[8], 0, 24);
    }
    gScreens[SCREEN_MAIN].bgScroll[0][0] = title->scrollX >> 12;
    gScreens[SCREEN_SUB].bgScroll[0][0] = title->scrollX >> 12;
    if (title->scrollX < 0) {
      CopyTilemapRectangle(&gSubBg0, 55, 0, 9, 24, &title->tilemaps[9], 23, 0);
      CopyTilemapRectangle(gBgLayers, 55, 0, 9, 24, &title->tilemaps[9], 23, 24);
    }
    ScrollIntroScreenLayers(title);
    if (t >= 192) {
      SetControlVisibility(&title->actors[25], 0);
      SetControlVisibility(&title->actors[26], 0);
    }
    {
      int lim = LIMIT;
      if (t >= lim - 10) {
        int r = LinearInterpolate(t, lim - 10, lim, 0, 24);
        title->actors[34].y = r + 180;
        title->actors[35].y = 12 - r;
      }
    }
    if (t < LIMIT)
      break;
    gScreens[SCREEN_MAIN].bgScroll[0][1] = 0;
    gScreens[SCREEN_SUB].bgScroll[0][1] = 0;
    gScreens[SCREEN_MAIN].bgScroll[1][1] = 0;
    gScreens[SCREEN_SUB].bgScroll[1][1] = 0;
    gScreens[SCREEN_MAIN].bgScroll[0][0] = 0;
    gScreens[SCREEN_SUB].bgScroll[0][0] = 0;
    gScreens[SCREEN_MAIN].bgScroll[1][0] = 0;
    gScreens[SCREEN_SUB].bgScroll[1][0] = 0;
    gScreens[SCREEN_MAIN].layers = LAYERS_BG1;
    gScreens[SCREEN_SUB].layers = LAYERS_BG1;
    gScreens[SCREEN_MAIN].bg1ScreenSize = 2;
    gScreens[SCREEN_SUB].bg1ScreenSize = 2;
    SetTilemapFormatAndSize(&gSubBg1, 2, 0);
    SetTilemapFormatAndSize(&gMainBg1, 2, 0);
    FillTilemapRange(&gMainBg1, 0);
    FillTilemapRange(&gSubBg1, 0);
    LoadTitlePanelMainBg1(title, 26);
    LoadTitlePanelSubBg1(title, 30);
    SetControlVisibility(&title->actors[25], 0);
    SetControlVisibility(&title->actors[26], 0);
    SetControlVisibility(&title->actors[34], 0);
    SetControlVisibility(&title->actors[35], 0);
    gPalettes[PALETTE_MAIN_BG].colors[PALETTE_BACKDROP] = WHITE;
    gPalettes[PALETTE_SUB_BG].colors[PALETTE_BACKDROP] = WHITE;
    for (int i = 0; i < 3; i++)
      title->soundPlayed[i] = 0;
    title->splitSoundPlayed = 0;
    title->sequence.next = 12;
    break;
  // The ship's pictures (ShipTCB, ShipTCT) flash; then the parts of the title's
  // name move up (actors 27 to 32), and 30 and 31 move apart.
  case 12:
    if (t <= 30) {
      LoadTitlePanelMainBg0(title, 28);
      LoadTitlePanelSubBg0(title, 32);
      gPalettes[PALETTE_MAIN_BG].colors[PALETTE_BACKDROP] = WHITE;
      gPalettes[PALETTE_SUB_BG].colors[PALETTE_BACKDROP] = WHITE;
    } else if (t <= 80) {
      gScreens[SCREEN_MAIN].layers = LAYERS_BOTH;
      gScreens[SCREEN_SUB].layers = LAYERS_BOTH;
      BgLayer *layers = gBgLayers;
      if (t % 10 < 5) {
        CopyWholeTilemap(layers, 0, &title->tilemaps[28]);
        CopyWholeTilemap(&layers[1], 0, &title->tilemaps[26]);
        CopyWholeTilemap(&layers[4], 0, &title->tilemaps[32]);
        CopyWholeTilemap(&layers[5], 0, &title->tilemaps[30]);
      } else {
        CopyWholeTilemap(layers, 0, &title->tilemaps[29]);
        CopyWholeTilemap(&layers[1], 0, &title->tilemaps[27]);
        CopyWholeTilemap(&layers[4], 0, &title->tilemaps[33]);
        CopyWholeTilemap(&layers[5], 0, &title->tilemaps[31]);
      }
    } else if (t <= 110) {
      gScreens[SCREEN_MAIN].layers = LAYERS_BG1;
      gScreens[SCREEN_SUB].layers = LAYERS_BG1;
      CopyWholeTilemap(gBgLayers, 0, &title->tilemaps[28]);
      CopyWholeTilemap(&gMainBg1, 0, &title->tilemaps[26]);
      CopyWholeTilemap(&gSubBg0, 0, &title->tilemaps[32]);
      CopyWholeTilemap(&gSubBg1, 0, &title->tilemaps[30]);
    } else if (t <= 140) {
      int r = LinearInterpolate(t, 110, 140, 0, 198);
      int v;
      gScreens[SCREEN_MAIN].bgScroll[1][1] = r;
      gScreens[SCREEN_SUB].bgScroll[1][1] = r;
      v = 314 - r;
      title->actors[27].y = v;
      SetControlVisibility(&title->actors[27], 1);
      title->actors[30].y = v;
      SetControlVisibility(&title->actors[30], 1);
      title->actors[31].y = v;
      SetControlVisibility(&title->actors[31], 1);
      title->actors[32].y = 292 - r;
      SetControlVisibility(&title->actors[32], 1);
      SetSpriteAnimationIndex(title->actors[28].image, 38);
    } else if (t <= 160) {
      SetControlVisibility(&title->actors[28], 1);
      SetControlVisibility(&title->actors[29], 1);
    } else if (t > 249 && t <= 259) {
      int r = LinearInterpolate(t, 249, 259, 0, 16);
      title->actors[30].y = 116 - r;
      title->actors[31].y = r + 116;
      if (title->splitSoundPlayed == 0) {
        PlaySoundEffect(title->base.sounds[0], 248);
        title->splitSoundPlayed = 1;
      }
    }
    if (title->soundPlayed[0] == 0 && t >= 160) {
      PlaySoundEffect(title->base.sounds[0], 245);
      title->soundPlayed[0] = 1;
    }
    if (title->soundPlayed[1] == 0 && t >= 186) {
      PlaySoundEffect(title->base.sounds[0], 246);
      title->soundPlayed[1] = 1;
    }
    if (title->soundPlayed[2] == 0 && t >= 212) {
      PlaySoundEffect(title->base.sounds[0], 247);
      title->soundPlayed[2] = 1;
    }
    if (t < LIMIT)
      break;
    gScreens[SCREEN_MAIN].layers = LAYERS_SPRITES;
    gScreens[SCREEN_SUB].layers = LAYERS_BG0;
    CopyWholeTilemap(&gSubBg0, 0, &title->tilemaps[34]);
    for (int i = 27; i <= 32; i++)
      SetControlVisibility(&title->actors[i], 0);
    SetControlVisibility(&title->actors[33], 1);
    title->sequence.next = 13;
    break;
  // ShipFin0 and ShipFin1 take turns.
  case 13:
    if (t % 30 < 15)
      CopyWholeTilemap(&gSubBg0, 0, &title->tilemaps[34]);
    else
      CopyWholeTilemap(&gSubBg0, 0, &title->tilemaps[35]);
    if (t < LIMIT)
      break;
    LayoutTitleScreen(title);
    break;
  // The title falls in on the main screen and bounces; its pictures are loaded
  // meanwhile, one screen a frame.
  case 14:
    if (t <= 7)
      title->actors[29].y = InterpolateQuadratic(t, 0, 7, 117, 200);
    else
      SetControlVisibility(&title->actors[29], 0);
    if (t >= 6) {
      title->rowScroll = title->rowScroll + title->rowSpeed;
      title->rowSpeed = title->rowSpeed + 0x1000;
      if (title->rowScroll >= 0xc8000) {
        title->rowScroll = 0xc8000;
        if (t < 46) {
          title->rowSpeed *= -1;
          title->rowSpeed = (title->rowSpeed / 5) << 1;  // 2/5 of the speed
          title->bounces = title->bounces + 1;
        }
      }
    }
    if (t >= 52 && t <= 85) {
      int r = InterpolateQuadraticOut(t, 52, 85, 0, 256);
      LIST_X(title->actorList) = -r;
      gScreens[SCREEN_SUB].bgScroll[0][0] = r;
      gScreens[SCREEN_SUB].bgScroll[1][0] = r;
    }
    if (title->subPictureLoaded == 0) {
      QueueCanvasToVram(&title->images[24], SUB_BG, 0);
      CopyTilemapRectangle(&gSubBg0, 32, 0, 32, 24, &title->tilemaps[38], 0, 0);
      title->subPictureLoaded = 1;
    } else if (title->mainPictureLoaded == 0) {
      gScreens[SCREEN_MAIN].layers = LAYERS_BOTH;
      LoadTitlePalette(title, MAIN_BG, 19);
      QueueCanvasToVram(MAIN_TITLE_IMAGE(title), MAIN_BG, 0);
      title->mainPictureLoaded = 1;
    }
    ScrollIntroBackgroundRows(title);
    if (t < LIMIT)
      break;
    ShowTitle(title);
    break;
  // The title. A tap leaves for the main menu; after 48 seconds without one
  // (2880 frames) it fades out and the opening starts again.
  case 15:
    UpdateSpriteImageMatrix(title->logo[0].image);
    if (title->tapped == 0) {
      if (t < 2880) {
        u16 a, b;
        if (title->touching != 0) {
          a = GetTouchPosition(gTouchInput)->x;
          b = GetTouchPosition(gTouchInput)->y;
          SetSpriteAnimationIndex(title->logo[0].image, 0);
          title->logo[0].x = a;
          title->logo[0].y = b;
          if (WasTouchReleased(gTouchInput) == 0)
            break;
          SetControlVisibility(&title->logo[0], 0);
          PlaySoundEffect(title->base.sounds[0], 305);
          title->tapped = 1;
          title->leaveFrames = 0;
          title->leaving = 0;
          title->leaveSoundPlayed = 0;
        } else {
          if (WasTouchPressed(gTouchInput) == 0)
            break;
          title->touching = 1;
          LoadPaletteFile(&gPalettes[GetPaletteIndexForTarget(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ)],
                          str_TitleO_NCLR, 0);
          LoadObjCharFile(GRAPHICS_MAIN_ENGINE, str_TitleO_NCGR_P, 0, 1);
          a = GetTouchPosition(gTouchInput)->x;
          b = GetTouchPosition(gTouchInput)->y;
          SetSpriteAnimationIndex(title->logo[0].image, 0);
          title->logo[0].x = a;
          title->logo[0].y = b;
          SetControlVisibility(&title->logo[0], 1);
        }
      } else {
        int v = -16 - (t - 2896);
        SetTitleBrightnessDark(title, LAYERS_BOTH, v);
        if (v <= -16)
          LayoutIntroScreen(title);
      }
    } else {
      SetControlVisibility(&title->logo[0], 1);
      if (title->leaving == 0) {
        title->leaveFrames = title->leaveFrames + 1;
        if (title->leaveSoundPlayed == 0 && title->leaveFrames >= 40) {
          PlaySoundEffect(title->base.sounds[0], 306);
          title->leaveSoundPlayed = 1;
        }
        if (title->leaveFrames >= 120) {
          StartDisplayFade(&title->fade, SCENE_FADE_OUT, 16, 1, 1);
          SceneCallback done;
          done.function = gTitleCallbacks[TITLE_CALLBACK_LEAVE].function;
          done.adjust = gTitleCallbacks[TITLE_CALLBACK_LEAVE].adjust - SCENE_CALLBACK_ADJUST;
          title->fade.done = done;
          StopMusic(gSound, 16);
          title->leaving = 1;
        }
      }
    }
    break;
  }

  ((TitleControl *)&title->base.control)->Update(FRAME_TIME(title));
}
