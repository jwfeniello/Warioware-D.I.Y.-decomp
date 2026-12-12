/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WriteEditedTextAndShowControl_Ov002 ov002_021eceac_usa_point_update
#define ShowControlWithParams target_02012198
#define WriteEditedText_0203b55c target_0203b55c
#define UpdateSceneActorSprite target_021ed43c
#define SetAnimationActive target_0200ee2c
#define GetTempoScaledValue target_02034698
#define ShiftLeft6 target_020346b8
#define DrawEditorTextFieldTiles target_020399c8
#define ReleaseWidgetBuffers target_0203b2e8
#define SetFieldBCClearFlag2 target_02043ad0
#define NNS_SndPlayerSetVolume target_0208c368
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define SndPlayerSetTrackPan target_0208c3d0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define SetMenuDisplayStateAndZoom target_021e66e0
#define LoadMenuScreenBackgrounds target_021e69a8
#define SelectMenuCategoryAndRefresh target_021e7088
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
extern M2C_UNK target_021ed434;
extern M2C_UNK UpdateSceneActorSprite;
extern M2C_UNK target_021ef7c0;
extern s32 SetAnimationActive();
extern s32 ShowControlWithParams();
extern s32 GetTempoScaledValue();
extern s32 ShiftLeft6();
extern s32 DrawEditorTextFieldTiles();
extern s32 ReleaseWidgetBuffers();
extern s32 WriteEditedText_0203b55c();
extern s32 SetFieldBCClearFlag2();
extern s32 NNS_SndPlayerSetVolume();
extern s32 NNS_SndPlayerSetTrackPitch();
extern s32 SndPlayerSetTrackPan();
extern s32 NNS_SndPlayerSetTempoRatio();
extern s32 NNS_SndArcPlayerStartSeqArcEx();
extern s32 SetMenuDisplayStateAndZoom();
extern s32 LoadMenuScreenBackgrounds();
extern s32 SelectMenuCategoryAndRefresh();
extern u32 target_020c0b64;
extern u8 target_021a2d5f;

void WriteEditedTextAndShowControl_Ov002(void *arg0) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s8 outgoing_0;
    s32 temp_r1;
    s32 var_r1;
    u8 *var_r2;
    u8 temp_r0;

    WriteEditedText_0203b55c(arg0 + 0x225E4, arg0 + 0x2DC30, 0);
    var_r2 = (u8*)&target_021a2d5f;
    if (var_r2 != NULL) {
        var_r1 = 0;
        do {
            temp_r0 = VOL_FIELD((arg0 + var_r1), u8 *, 0x2DC30);
            var_r1 += 1;
            *var_r2 = temp_r0;
            var_r2 += 1;
        } while (var_r1 < 0x13);
    }
    VOL_FIELD(arg0, s32 *, 0x22154) = 0x10;
    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x2208C), 2, 0x10, 8, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021ef7c0, s32 *, 0x1E8);
        point.y = VOL_FIELD(&target_021ef7c0, s32 *, 0x1EC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x22140)) = point;
    }
}
