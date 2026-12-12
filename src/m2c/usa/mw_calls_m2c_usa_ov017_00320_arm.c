/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlaySoundEffect24 ov017_021fcca0_usa_m2c
#define MarkField10Dirty_021fd0d4 ov017_021fd0d4_usa_m2c
#define DrawObjectFrameTilePreview ov017_021fe128_usa_m2c
#define ClearFlagAndRefresh_021fc49c ov017_021fc49c_usa_m2c
#define RefreshGraphicsView ov017_021fca38_usa_m2c
#define EnterGraphicsSceneMode ov017_021fd0e4_usa_m2c
#define RefreshObjectFramePreview ov017_021fca50_usa_m2c
#define DrawObjectTileCostSummary target_021fc968
#define WritePackedTileRegion target_01ff8bc4
#define RequestSceneMode target_02002298
#define SetSceneDirtyFlag target_020022b0
#define PlaySoundEffect target_02005ba4
#define UploadSpriteTilesToVram target_020087c8
#define OpenFrameSizePicker target_021fd7f8
#define GetObjectFrameTiles_02031498 target_02031498
#define GetSpriteTileNumber target_0200aa84
#define GetObjectAnimationCapacity target_02031200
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


 WritePackedTileRegion();
 RequestSceneMode();
 SetSceneDirtyFlag();
 PlaySoundEffect();
 UploadSpriteTilesToVram();
 DrawObjectTileCostSummary();
 OpenFrameSizePicker();
extern M2C_UNK target_021cad24;
extern s32 target_021a2ba0;
extern s32 target_021a2bcc;
extern s32 target_021a2c64;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern s32 target_021a2c94;
s32 GetObjectFrameTiles_02031498();
u16 GetSpriteTileNumber();
u32 GetObjectAnimationCapacity();

void PlaySoundEffect24(s32 arg0) {
    PlaySoundEffect(arg0 + 0x2668, 0x24);
}

void MarkField10Dirty_021fd0d4(void *arg0) {
    SetSceneDirtyFlag(M2C_FIELD(arg0, s32 *, 0x10));
}

void DrawObjectFrameTilePreview(s32 arg0, M2C_UNK *arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg0 == 0) {
        return;
    }
    WritePackedTileRegion(arg1, GetObjectFrameTiles_02031498(M2C_FIELD(&target_021cad24, void **, 0xB2C), arg2, arg3, arg4));
    UploadSpriteTilesToVram(0x28, M2C_FIELD(arg1, s32 *, 4), (u32) (GetSpriteTileNumber(arg0 + 0xC8) << 0x10) >> 9, M2C_FIELD(arg1, s32 *, 8), 0);
}

void ClearFlagAndRefresh_021fc49c(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x58) = (u8) (M2C_FIELD(arg0, u8 *, 0x58) & ~0x80);
    OpenFrameSizePicker();
}

void RefreshGraphicsView(void *arg0) {
    DrawObjectTileCostSummary(arg0, 1, M2C_FIELD(arg0, u32 *, 0xFBCC));
}

void EnterGraphicsSceneMode(void *arg0) {
    RequestSceneMode(M2C_FIELD(arg0, s32 *, 0x10), 0xB);
    target_021a2c94 = 1;
    target_021a2bcc = target_021a2c64;
    target_021a2c8c = target_021a2ba0;
    target_021a2c88 = 0;
}

void RefreshObjectFramePreview(void *arg0) {
    DrawObjectTileCostSummary(arg0, 0, GetObjectAnimationCapacity(M2C_FIELD(&target_021cad24, void **, 0xB2C), target_021a2c64, M2C_FIELD(arg0, s32 *, 0xFBD0)));
}

