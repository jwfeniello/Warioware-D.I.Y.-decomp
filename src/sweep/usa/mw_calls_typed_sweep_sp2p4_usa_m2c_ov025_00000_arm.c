/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMicrogameScene_021e8080 ov025_021e8080_usa_m2c_sweep_sp2p4_byte
#define UpdateSceneScrollWidget_ov025 ov025_021ece7c_usa_m2c_sweep_sp2p4_byte
#define UpdateSceneScrollTiles ov025_021ecf90_usa_m2c_sweep_sp2p4_byte
#define ConstructSceneControlBase target_02008c18
#define LoadTileResourceAt target_02008fac
#define ConstructWidgetList_02011758 target_02011758
#define ConstructArrayElements target_020b5f70
#define DestructImageBufferC target_02008c44
#define DestructWidget_02012898 target_02012898
#define SetAnimationIfChanged target_0200aa6c
#define SetControlVisibility target_0200ea20
#define UpdateScrollOffsetFromWidgetY target_021efc74
#define ConstructImageBuffer target_01ff81c4
#define ConstructResourceHandle target_0200138c
#define InitSoundHandle target_02005b54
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 ConstructImageBuffer();
 ConstructResourceHandle();
 InitSoundHandle();
 ConstructSceneControlBase();
 DestructImageBufferC();
 LoadTileResourceAt();
 SetAnimationIfChanged();
 SetControlVisibility();
 ConstructWidgetList_02011758();
 DestructWidget_02012898();
 ConstructArrayElements();
 target_021de4e0();
 UpdateScrollOffsetFromWidgetY();
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021efe54;
extern M2C_UNK target_021f0504;
extern M2C_UNK target_021f0564;
extern M2C_UNK target_021f0664;

void * ConstructMicrogameScene_021e8080(void *arg0) {
    ConstructResourceHandle(((void *)arg0) + 0x44FFC);
    target_021de4e0(arg0, &target_021efe54);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_021f0504;
    M2C_FIELD(arg0, M2C_UNK **, 0x44FFC) = &target_021f0664;
    M2C_FIELD(arg0, M2C_UNK **, 0x38) = &target_021f0564;
    ConstructImageBuffer(((void *)arg0) + 0x4231C);
    ConstructArrayElements(((void *)arg0) + 0x42344, 5, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x423A8, 5, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x4240C, 0xA, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x424D4, 0xA, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x4259C, 0xA, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x42664, 0xA, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructArrayElements(((void *)arg0) + 0x4272C, 6, 0x14, ConstructSceneControlBase, DestructImageBufferC);
    ConstructSceneControlBase(((void *)arg0) + 0x427A4);
    ConstructSceneControlBase(((void *)arg0) + 0x427B8);
    ConstructSceneControlBase(((void *)arg0) + 0x427CC);
    ConstructSceneControlBase(((void *)arg0) + 0x427E0);
    ConstructSceneControlBase(((void *)arg0) + 0x427F4);
    ConstructSceneControlBase(((void *)arg0) + 0x42808);
    ConstructSceneControlBase(((void *)arg0) + 0x4281C);
    ConstructSceneControlBase(((void *)arg0) + 0x42830);
    ConstructSceneControlBase(((void *)arg0) + 0x42844);
    ConstructSceneControlBase(((void *)arg0) + 0x42858);
    ConstructSceneControlBase(((void *)arg0) + 0x4286C);
    ConstructSceneControlBase(((void *)arg0) + 0x42880);
    ConstructSceneControlBase(((void *)arg0) + 0x42894);
    ConstructSceneControlBase(((void *)arg0) + 0x428A8);
    ConstructSceneControlBase(((void *)arg0) + 0x428BC);
    ConstructSceneControlBase(((void *)arg0) + 0x428D0);
    ConstructSceneControlBase(((void *)arg0) + 0x428E4);
    ConstructSceneControlBase(((void *)arg0) + 0x428F8);
    ConstructArrayElements(((void *)arg0) + 0x4290C, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructWidgetList_02011758(((void *)arg0) + 0x42D5C);
    ConstructWidgetList_02011758(((void *)arg0) + 0x42ECC);
    ConstructWidgetList_02011758(((void *)arg0) + 0x4303C);
    ConstructWidgetList_02011758(((void *)arg0) + 0x431AC);
    ConstructWidgetList_02011758(((void *)arg0) + 0x4331C);
    ConstructWidgetList_02011758(((void *)arg0) + 0x4348C);
    ConstructWidgetList_02011758(((void *)arg0) + 0x435FC);
    ConstructWidgetList_02011758(((void *)arg0) + 0x4376C);
    ConstructWidgetList_02011758(((void *)arg0) + 0x438DC);
    ConstructWidgetList_02011758(((void *)arg0) + 0x43A4C);
    ConstructWidgetList_02011758(((void *)arg0) + 0x43BBC);
    ConstructWidgetList_02011758(((void *)arg0) + 0x43D2C);
    ConstructArrayElements(((void *)arg0) + 0x43E9C, 3, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructArrayElements(((void *)arg0) + 0x442EC, 9, 0x170, ConstructWidgetList_02011758, DestructWidget_02012898);
    InitSoundHandle(((void *)arg0) + 0x44FF0);
    M2C_FIELD(arg0, s32 *, 0x422EC) = 0;
    M2C_FIELD(arg0, s32 *, 0x422F0) = 0;
    M2C_FIELD(arg0, s32 *, 0x422F4) = 0;
    M2C_FIELD(arg0, s32 *, 0x422F8) = 0;
    M2C_FIELD(arg0, s32 *, 0x422FC) = 0;
    M2C_FIELD(arg0, s32 *, 0x42300) = 0;
    M2C_FIELD(arg0, s32 *, 0x42304) = 0;
    M2C_FIELD(arg0, s32 *, 0x42308) = 0;
    M2C_FIELD(arg0, s32 *, 0x4230C) = 0;
    M2C_FIELD(arg0, s32 *, 0x42310) = 0;
    M2C_FIELD(arg0, s32 *, 0x42314) = 0;
    M2C_FIELD(arg0, s32 *, 0x42318) = 0;
    M2C_FIELD(arg0, s8 *, 0x44FE1) = 1;
    return arg0;
}

void UpdateSceneScrollWidget_ov025(void *arg0, s32 arg1) {
    s32 temp_r4;

    temp_r4 = arg1 >> 0xC;
    UpdateScrollOffsetFromWidgetY();
    if (temp_r4 >= 0xE) {
        SetControlVisibility(((void *)arg0) + 0x431AC, 1);
        SetControlVisibility(((void *)arg0) + 0x4331C, 1);
    }
    if ((temp_r4 >= 6) && (temp_r4 <= 0x5A)) {
        LoadTileResourceAt(&target_021a0af8, 0, ((void *)arg0) + 0x4281C);
        LoadTileResourceAt(&target_021a0b48, 0, ((void *)arg0) + 0x42830);
        M2C_FIELD(arg0, u8 *, 0x44FE0) = 0U;
    } else if (M2C_FIELD(arg0, u8 *, 0x44FE0) != 0) {
        LoadTileResourceAt(&target_021a0af8, 0, ((void *)arg0) + 0x4286C);
        LoadTileResourceAt(&target_021a0b48, 0, ((void *)arg0) + 0x42880);
    } else {
        LoadTileResourceAt(&target_021a0af8, 0, ((void *)arg0) + 0x427CC);
        LoadTileResourceAt(&target_021a0b48, 0, ((void *)arg0) + 0x427E0);
    }
    if (temp_r4 < 0x51) {
        return;
    }
    SetAnimationIfChanged(((void *)arg0) + 0x43104, 0xE);
}

void UpdateSceneScrollTiles(void *arg0, s32 arg1) {
    s32 temp_r4;

    temp_r4 = arg1 >> 0xC;
    UpdateScrollOffsetFromWidgetY();
    if ((temp_r4 >= 6) && (temp_r4 <= 0x5A)) {
        LoadTileResourceAt(&target_021a0af8, 0, ((void *)arg0) + 0x42844);
        LoadTileResourceAt(&target_021a0b48, 0, ((void *)arg0) + 0x42858);
        M2C_FIELD(arg0, u8 *, 0x44FE0) = 0U;
    } else if (M2C_FIELD(arg0, u8 *, 0x44FE0) != 0) {
        LoadTileResourceAt(&target_021a0af8, 0, ((void *)arg0) + 0x4286C);
        LoadTileResourceAt(&target_021a0b48, 0, ((void *)arg0) + 0x42880);
    } else {
        LoadTileResourceAt(&target_021a0af8, 0, ((void *)arg0) + 0x427CC);
        LoadTileResourceAt(&target_021a0b48, 0, ((void *)arg0) + 0x427E0);
    }
    if (temp_r4 <= 0x10) {
        LoadTileResourceAt(&target_021a0ae4, 0, ((void *)arg0) + 0x4272C);
    } else if (temp_r4 <= 0x11) {
        LoadTileResourceAt(&target_021a0ae4, 0, ((void *)arg0) + 0x42740);
    } else if (temp_r4 <= 0x12) {
        LoadTileResourceAt(&target_021a0ae4, 0, ((void *)arg0) + 0x42754);
    } else if (temp_r4 <= 0x51) {
        LoadTileResourceAt(&target_021a0ae4, 0, ((void *)arg0) + 0x42768);
    } else if (temp_r4 <= 0x52) {
        LoadTileResourceAt(&target_021a0ae4, 0, ((void *)arg0) + 0x4277C);
    } else if (temp_r4 <= 0x53) {
        LoadTileResourceAt(&target_021a0ae4, 0, ((void *)arg0) + 0x42790);
    } else {
        LoadTileResourceAt(&target_021a0ae4, 0, ((void *)arg0) + 0x4272C);
    }
    if (temp_r4 < 0x4C) {
        return;
    }
    SetAnimationIfChanged(((void *)arg0) + 0x42E24, (s16) (M2C_FIELD(arg0, s32 *, 0x411F4) + 0x1D));
}

