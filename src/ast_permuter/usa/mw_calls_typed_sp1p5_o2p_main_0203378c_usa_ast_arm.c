/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneChildVisibility main_0203378c_usa_ast
#define SetControlVisibility target_0200ea20
#define SetWidgetListVisibility target_020116a4
#define UpdateScenePalettes target_02034480
#define ConstructResource target_0200794c
#define FreeImageBufferB target_02012b0c
#define NextMicrogameRandomValue target_01ff8024
#define DestroySoundHandle target_02005b70
#define GetSpriteShapeSizeIndex target_02007eb0
#define IsObjectSlotUsed target_02030964
#define GetObjectAnimationByte15 target_020310a4
#define GetObjectFrameTile target_020310dc
#define CountActiveMicrogameObjects target_020313b4
#define GetObjectAnimationByte16 target_02031458
#define GetObjectFrameTiles_02031498 target_02031498
#define DestructWidgetParts_0203237c target_0203237c
#define CountSceneChildAnimationFrames target_020345d4
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define _s32_div_f target_020b3f68
#define DynamicCast target_020b6384
#define GetMicrogameMusicCell_02031538 target_02031538
#define GetMicrogameMusicCell_0203154c target_0203154c
#define GetMicrogameObjectSlotOrder target_02031618
#define GetObjectFrameTileCount target_0203127c
#define GetObjectAnimationByte target_02030fec
#define GetMusicTrackParam0 target_02031560
#define GetMusicTrackParam1 target_02031570
#define GetMusicTrackParam2 target_02031580
#define InitSoundHandle target_02005b54
#define GetEntryAt target_0201168c
#define ConstructMenuWidget target_02012a90
#define InitSceneSprite target_020322c4
#define FreeHeapLocked target_0200274c
#define OperatorDelete_02002878 target_02002878
#define ConstructPaletteResource target_02007930
#define LoadPaletteData target_02007a08
#define LoadPaletteResourceAt target_02007a24
#define LightenPaletteColors target_02007c60
#define UpdateSpriteIfActive target_02009ecc
#define SetSpriteAnimationIndex target_0200aa2c
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
#define InitWidgetArray target_0201683c
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define MemFill32 target_02095568
#define MemCopy32 target_020955c4
#define ConstructArrayElements target_020b5f70
#define DestroyArray target_020b6020
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK ** ConstructResource(M2C_UNK **);
M2C_UNK ** FreeImageBufferB(M2C_UNK **);
extern M2C_UNK target_01ffe200;
extern M2C_UNK target_020b7d50;
extern M2C_UNK target_020b7d58;
extern M2C_UNK target_020b7d60;
extern M2C_UNK target_020c0ea0;
extern M2C_UNK target_020c0efc;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a0a6c;
extern s32 target_020c0544;
extern s32 target_020c0588;
s32 NextMicrogameRandomValue(void *);
s32 DestroySoundHandle(void *);
s32 GetSpriteShapeSizeIndex(s32);
s32 IsObjectSlotUsed(s32, s32);
s32 GetObjectAnimationByte15(s32, s32, s32);
s32 GetObjectFrameTile(s32, s32, s32, s32);
s32 CountActiveMicrogameObjects(s32);
s32 GetObjectAnimationByte16(s32, s32, s32);
s32 GetObjectFrameTiles_02031498(s32, s32, s32, s32);
s32 DestructWidgetParts_0203237c(void *);
s32 CountSceneChildAnimationFrames(void *);
s32 NNS_SndArcPlayerStartSeqArcEx(s32, s32, s32, s32, s32, s32);
s32 _s32_div_f(s32, s32);
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
s8 GetMicrogameMusicCell_02031538(s32, s32, s32);
s8 GetMicrogameMusicCell_0203154c(s32, s32, s32);
s8 GetMicrogameObjectSlotOrder(s32, s32);
u16 GetObjectFrameTileCount(s32, s32);
u8 GetObjectAnimationByte(s32, s32);
u8 GetMusicTrackParam0(s32, s32);
u8 GetMusicTrackParam1(s32, s32);
u8 GetMusicTrackParam2(s32, s32);
void * InitSoundHandle(void *);
void * GetEntryAt(void *, u32);
void * ConstructMenuWidget(void *);
void * InitSceneSprite(void *);
void FreeHeapLocked(void);
void OperatorDelete_02002878(void *);
void ConstructPaletteResource(void *);
void LoadPaletteData(void *, s32, s32, s32, u32);
void LoadPaletteResourceAt(void *, s32, void *);
void LightenPaletteColors(void *, s32, s32, void *, s32);
void UpdateSpriteIfActive(void *);
void SetSpriteAnimationIndex(void *, s16);
void StartWidgetMotion(s16, u8, u8, s32, s32, s32, s32);
void UpdateAnimationTimer(void *);
void SetControlVisibility(void *, s32);
void SetWidgetListVisibility(void *, s32);
void InitWidgetArray(void *);
void target_0203378c(s32);
void UpdateScenePalettes(void *);
void NNS_SndPlayerSetVolume(void **, s8);
void NNS_SndPlayerSetTrackPitch(void **, s32, s32);
void SndPlayerSetTrackPan(void **, s32, s8);
void NNS_SndPlayerSetTempoRatio(void **, u16);
void MemFill32(s32, void *, u32);
void MemCopy32(u32 *, s32, u32);
void ConstructArrayElements(void *, s32, s32, void *, void *);
void DestroyArray(void *, s32, s32, void *);


void SetSceneChildVisibility(s32 arg0)
{
  s32 temp_r1;
  s32 temp_r2;
  s32 var_r3;
  s32 var_r3_2;
  void *temp_r0;
  void *temp_r1_2;
  void *temp_r2_2;
  var_r3 = 0;
  do
  {
    temp_r1 = (var_r3 * 0x118) + arg0;
    *((s16 *) (((u8 *) temp_r1) + 0xF0)) = (s16) (*((s32 *) (((u8 *) arg0) + 0x14)));
    var_r3 += 1;
  }
  while (var_r3 < 0xF);
  var_r3_2 = 0;
  *((s32 *) (((u8 *) arg0) + 0x10D8)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x10DC)) = 0;
  *((s32 *) (((u8 *) (&target_020c94f4)) + 0xB4)) = 0;
  *((s32 *) (((u8 *) (&target_020c94f4)) + 0xCC)) = 0;
  do
  {
    temp_r2 = (var_r3_2 * 0x118) + arg0;
    var_r3_2 += 1;
    *((s16 *) (((u8 *) temp_r2) + 0x50)) = 0;
  }
  while (var_r3_2 < 0xF);
  temp_r0 = *((void **) (((u8 *) arg0) + 0x10E0));
  if (temp_r0 != 0)
  {
    SetControlVisibility(temp_r0, 0);
    SetWidgetListVisibility(*((void **) (((u8 *) arg0) + 0x10E0)), 0);
    temp_r2_2 = *((void **) (((u8 *) arg0) + 0x10E0));
    *((u8 *) (((u8 *) temp_r2_2) + 0x20)) = (u8) ((*((u8 *) (((u8 *) temp_r2_2) + 0x20))) | 0x80);
    temp_r1_2 = *((void **) (((u8 *) arg0) + 0x10E0));
    *((u8 *) (((u8 *) temp_r1_2) + 0x20)) = (u8) ((*((u8 *) (((u8 *) temp_r1_2) + 0x20))) & (~0x20));
  }
  *((s8 *) (((u8 *) arg0) + 0x10E4)) = 0;
  UpdateScenePalettes((void *) arg0);
}



