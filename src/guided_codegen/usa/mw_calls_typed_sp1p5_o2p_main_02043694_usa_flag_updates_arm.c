/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadCanvasTextScreen main_02043694_usa_flag_updates
#define LoadScreenTilemap target_02009380
#define gFont target_021a0a38
#define InitCanvasSurface target_01ff82f0
#define ReleaseImageBuffer target_01ff8364
#define QueueCanvasToVram target_01ff87cc
#define LoadTwoResources target_0200136c
#define LoadCharacterGraphicsFile target_020088e0
#define ReleaseTileBuffer target_02008dec
#define NNS_G2dTextCanvasInit target_0203734c
#define NNS_G2dCharCanvasInitForBG target_0208b098
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 target_020c21b0;
extern s32 target_020c21bc;
extern s32 target_020c21d0;
extern s32 target_020c21e4;
extern s32 gFont;
void InitCanvasSurface(void *, s32, u32);
void ReleaseImageBuffer(void *);
void QueueCanvasToVram(void *, s32, s32);
void LoadTwoResources(M2C_UNK *);
void LoadCharacterGraphicsFile(s32, M2C_UNK *, s32, s32);
void ReleaseTileBuffer(void *);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void NNS_G2dTextCanvasInit(M2C_UNK *, M2C_UNK *, M2C_UNK *, s32, s32);
void NNS_G2dCharCanvasInitForBG(M2C_UNK *, s32, s32, s32, s32);

void LoadCanvasTextScreen(void *arg0) {
    s32 var_r4;

    ReleaseImageBuffer(arg0);
    ReleaseTileBuffer(arg0 + 0x28);
    LoadTwoResources(&target_020c21b0);
    if (M2C_FIELD(arg0, u8 *, 0xCD) == 0) {
        LoadScreenTilemap(arg0 + 0x28, &target_020c21bc, 0, 0);
    } else {
        LoadScreenTilemap(arg0 + 0x28, &target_020c21d0, 0, 0);
    }
    M2C_FIELD(arg0, s32 *, 0xBC) = 0;
    M2C_FIELD(arg0, s8 *, 0xC5) = 0;
    var_r4 = 0x17;
    {M2C_FIELD(arg0, u8 *, 0xCC) &= ~1;M2C_FIELD(arg0, u8 *, 0xCC) = M2C_FIELD(arg0, u8 *, 0xCC) | 2;}
    if (M2C_FIELD(arg0, u8 *, 0xCD) != 0) {
        var_r4 = 0x1E;
    }
    InitCanvasSurface(arg0, var_r4, 3U);
    LoadCharacterGraphicsFile(0x26, &target_020c21e4, 0, 0);
    NNS_G2dCharCanvasInitForBG(arg0 + 0x3C, M2C_FIELD(arg0, s32 *, 4), var_r4, 3, 4);
    NNS_G2dTextCanvasInit(arg0 + 0x54, arg0 + 0x3C, &gFont, 0, 4);
    QueueCanvasToVram(arg0, 0x26, 0x200);
}
