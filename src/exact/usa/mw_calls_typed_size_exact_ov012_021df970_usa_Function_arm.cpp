/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSongPreviewScroll ov012_021df970_usa_Function
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define StartAnimationSimple target_0200d730
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define UpdateSceneLayerScroll target_02038cf0
#define ComputeMusicPlaybackPosition target_02034728
#define PositionSongPreviewCursor target_021e904c
#define InitTempoTiming target_020346e8
#define ResetCreationPreviewControls target_021e2acc
#define StartSongTrackPreview target_021e9bf4
#define ApplyMusicTrackParams target_021e9cc0
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateAnimationTimer target_0200d814
#define UpdateScrollWithSpeedButton target_02038d04
#define ScrollBackgroundStep target_02038d8c
#define UpdatePaletteScrollAnimation target_020378f8
#define GetSpriteTileNumber target_0200aa84
#define IncrementCounter target_02039d4c
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

typedef void (*VFunc)(void *, s32);
struct VObj { virtual void v0(); virtual void v1(); virtual void v2(s32); virtual void v3(s32); };

extern "C" {
void UpdateSceneLayerScroll(void *);
void ComputeMusicPlaybackPosition(void *, s32);
void PositionSongPreviewCursor(void *);
void InitTempoTiming(void *, int);
void ResetCreationPreviewControls(void *, int);
void SetEntryAnimation(void *, int, int);
void SetControlVisibility(void *, int);
void StartSongTrackPreview(void *, int, int, int);
void ApplyMusicTrackParams(void *, int, int);
void SetSpriteAnimationIndex(void *, int);
void UpdateAnimationTimer(void *);
void StartAnimationSimple(void *, int, int);
void UpdateScrollWithSpeedButton(void *);
void ScrollBackgroundStep(void *);
void UpdatePaletteScrollAnimation(void *, int, s32);
int GetSpriteTileNumber(void *);
void QueueCanvasToVramDmaCopy(void *, int, u32, int, int);
void IncrementCounter(void *, int);

extern u8 *target_021cb850;
}

#define W(o) (*(s32 *)(self + (o)))
#define B(o) (*(u8 *)(self + (o)))
#define VBASE() (self + *(s32 *)(*(u8 **)self - 0xc))
#define VARG() (*(s32 *)(VBASE() + 0x1c))
#define POS W(0x1e844)
#define STEP W(0x1e820)

extern "C" void UpdateSongPreviewScroll(u8 *self) {
  u8 **gp = &target_021cb850;
  int alt = (*gp)[0xe605] == 1 ? 1 : 0;
  UpdateSceneLayerScroll(self);
  if (*(s16 *)(self + 0x296a) == 1) {
  switch (W(0x1e81c)) {
  case 1: {
    ComputeMusicPlaybackPosition(self + 0x1e838, VARG());
    PositionSongPreviewCursor(self);
    if (B(0x1e850) == 0) {
      goto end;
    }
    if (POS == 0x20) {
      InitTempoTiming(self + 0x1e838, 0);
      int n = ++STEP;
      if ((n == 1 && alt == 0) || (n == 2 && alt != 0)) {
        STEP = 0;
        ResetCreationPreviewControls(self, 0);
        goto end;
      }
    }
    {
      s32 v = POS;
      if (v % 4 == 0) {
        s32 q = v / 4;
        if (q >= 0 && q < 8) {
          if (alt == 0 || STEP == 0) {
            SetEntryAnimation(self + 0x15de4 + (q + 1) * 0x170, 0, 2);
          } else {
            SetEntryAnimation(self + 0x16bac + (q + 1) * 0x170, 0, 2);
          }
        }
      }
    }
    if (POS < 0) {
      goto end;
    }
    {
      int found = 0;
      int i;
      u8 *tbl = *gp + 0xb961;
      for (i = 0; i < 4; i++) {
        SetControlVisibility(self + 0x1152c + (i + 0x2c) * 0x170, 0);
        int v = *(s8 *)(tbl + i * 32 + POS);
        if (v != -1) {
          found = 1;
          StartSongTrackPreview(self, i + 0xb, i, v);
          *(s16 *)(self + i * 0x170 + 0x15480) = POS * 6 + 0x23;
          SetControlVisibility(self + 0x1152c + (i + 0x2c) * 0x170, 1);
          SetEntryAnimation(self + 0x1152c + (i + 0x2c) * 0x170, 0, 0);
        }
      }
      SetControlVisibility(self + 0x15a2c, 0);
      for (i = 0; i < 4; i++) {
        int v = *(s8 *)(POS + (tbl + i * 32) + 0x80);
        if (v != -1) {
          found = 1;
          ApplyMusicTrackParams(self, 0xf, v);
          *(s16 *)(self + 0x15a40) = POS * 6 + 0x23;
          SetControlVisibility(self + 0x15a2c, 1);
          SetEntryAnimation(self + 0x15a2c, 0, 0);
        }
      }
      if (found) {
        SetSpriteAnimationIndex(self + 0x115f4, 0x75);
        UpdateAnimationTimer(self + 0x11550);
        StartAnimationSimple(self + 0x11550, 0, -1);
        StartAnimationSimple(self + 0x11550, 9, 0x74);
      }
    }
  }
  }
  }
end:
  {
    ((VObj *)(self + 0x38))->v3(VARG());
  }
  UpdateScrollWithSpeedButton(self);
  ScrollBackgroundStep(self);
  UpdatePaletteScrollAnimation(self, 0x20, VARG());
  int tile = GetSpriteTileNumber(self + 0xe28c) << 7;
  u32 pal = ((u32)W(0x44) >> 14 & 0xf) << 10;
  QueueCanvasToVramDmaCopy(self + 0x2640, 0x38, pal, tile, 0x400);
  QueueCanvasToVramDmaCopy(self + 0x2640, 0x38, pal, tile + 0x400, 0x400);
  if (W(0x1de94) == 0) {
    IncrementCounter(self, 0);
  }
}
