/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitTutorialBalloonCanvases main_0204436c_usa_m2c_stackargs_sweep_sp2p4_natural_o2p
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadCanvasCharFile target_01ff863c
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define gFont target_021a0a38
#define GetSpriteTileNumber target_0200aa84
#define CopyClampedBufferRange target_01ff8488
#define LoadTwoResources target_0200136c
#define NNS_G2dTextCanvasInit target_0203734c
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern s32 target_020c21b0;
extern s32 target_020c21f8;
extern s32 target_020c2208;
extern s32 gFont;
s32 LoadCanvasCharFile(void *, M2C_UNK *, s32, s32);
s32 GetSpriteTileNumber(void *);
void InitCanvasSurface(void *, s32, u32);
void FillCanvas(void *, s32);
void CopyClampedBufferRange(void *, s32, s32, s32, s32);
void LoadTwoResources(M2C_UNK *);
void AttachChildToVector_02010eb0(void *, void *);
void NNS_G2dTextCanvasInit(M2C_UNK *, M2C_UNK *, M2C_UNK *, s32, s32);
void NNS_G2dCharCanvasInitForOBJ1D(M2C_UNK *, s32, s32, s32, s32);

void InitTutorialBalloonCanvases(void *arg0) {
    s32 outgoing_0;
    s32 temp_r1;
    s32 var_r7;
    s32 var_r8;

    LoadTwoResources(&target_020c21b0);
    AttachChildToVector_02010eb0(arg0 + 0x1A8, arg0 + 0x280);
    AttachChildToVector_02010eb0(arg0 + 0x1A8, arg0 + 0x3F0);
    AttachChildToVector_02010eb0(arg0 + 0x1A8, arg0 + 0x560);
    AttachChildToVector_02010eb0(arg0 + 0x560, arg0 + 0x638);
    AttachChildToVector_02010eb0(arg0 + 0x560, arg0 + 0x7A8);
    AttachChildToVector_02010eb0(arg0 + 0x560, arg0 + 0x918);
    AttachChildToVector_02010eb0(arg0 + 0x560, arg0 + 0xA88);
    var_r8 = 0;
    do {
        AttachChildToVector_02010eb0(arg0 + 0xA88, (void *) ((var_r8 * 0x170) + (s32) (arg0 + 0xB60)));
        var_r8 += 1;
    } while (var_r8 < 2);
    var_r7 = 0;
    do {
        AttachChildToVector_02010eb0(arg0 + 0xE40, (void *) ((var_r7 * 0x170) + (s32) (arg0 + 0xF18)));
        var_r7 += 1;
    } while (var_r7 < 3);
    AttachChildToVector_02010eb0(arg0, arg0 + 0x1A8);
    AttachChildToVector_02010eb0(arg0, arg0 + 0xE40);
    temp_r1 = GetSpriteTileNumber(arg0 + 0x700) << 7;
    M2C_FIELD(arg0, s32 *, 0x1A0) = (s32) (temp_r1 + 0x06600000);
    M2C_FIELD(arg0, s32 *, 0x1A4) = (s32) (temp_r1 + 0x06400000);
    InitCanvasSurface(arg0 + 0xD8, 0x18, 4U);
    FillCanvas(arg0 + 0xD8, 0);
    outgoing_0 = 0xC00;
    CopyClampedBufferRange(arg0 + 0xD8, 0, M2C_FIELD(arg0, s32 *, 0x1A4), 0, outgoing_0);
    InitCanvasSurface(arg0 + 0x100, 0x18, 4U);
    FillCanvas(arg0 + 0x100, 0);
    LoadCanvasCharFile(arg0 + 0x128, &target_020c21f8, 0, 0);
    LoadCanvasCharFile(arg0 + 0x150, &target_020c2208, 0, 0);
    outgoing_0 = 4;
    NNS_G2dCharCanvasInitForOBJ1D(arg0 + 0x178, M2C_FIELD(arg0, s32 *, 0x1A0), 0x18, 4, outgoing_0);
    outgoing_0 = 1;
    NNS_G2dTextCanvasInit(arg0 + 0x190, arg0 + 0x178, &gFont, 0, outgoing_0);
}

