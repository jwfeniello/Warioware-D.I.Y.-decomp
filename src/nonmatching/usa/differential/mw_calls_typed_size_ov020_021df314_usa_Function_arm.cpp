/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartWidgetMotionDefault target_0200d75c
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadSceneResourceDefault target_02007a58
#define LoadCanvasCharFileWithFormat target_01ff8540
#define LoadScreenTilemap target_02009380
#define SetSpriteAnimParams target_020118bc
#define LoadPaletteFile_02007a6c target_02007a6c
#define SetSpriteAnimationIndex target_0200aa2c
#define NextMicrogameRandomValue target_01ff8024
#define LoadTwoResources target_0200136c
#define LoadPaletteResourceAt target_02007a24
#define StartRandomWidgetMotion target_021e4624
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define LoadValidatedArchiveRecordB target_0202bddc
#define FillTileGrid_02009718 target_02009718
#define LoadSceneCharResource target_0200aff0
#define ShowControlWithParams target_02012198
#define NNS_G2dFontInitAuto target_02089fc4
#define LoadFile target_02001304
#define LoadCanvasCharFile target_01ff863c
#define ResetMicrogameRuntime target_01ff9ccc
#define AllocateWorkBuffers target_02005dc0
#define LoadSoundDataWhenIdle target_02005fb0
#define SetupSpriteWithResource target_02007a40
#define LoadBackgroundDefault target_02007f08
#define ResetBackgroundLayers target_02009b20
#define ResetAllBackgroundLayers target_02009bc8
#define SetControlVisibility target_0200ea20
#define ResetRecordBuffer_021e4e04 target_021e4e04
#define SelectAvailableMenuSlot target_021e7f0c
#define SetSceneTimerFields target_021e089c
#define ShutdownSceneThread target_021e08a8
#define ConfigureSceneDisplay target_021e3108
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

struct MethodTable43 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual void reserved_3();
    virtual void reserved_4();
    virtual void reserved_5();
    virtual void reserved_6();
    virtual void reserved_7();
    virtual void reserved_8();
    virtual void reserved_9();
    virtual void reserved_10();
    virtual void reserved_11();
    virtual void reserved_12();
    virtual void reserved_13();
    virtual void reserved_14();
    virtual void reserved_15();
    virtual void reserved_16();
    virtual void reserved_17();
    virtual void reserved_18();
    virtual void reserved_19();
    virtual void reserved_20();
    virtual void reserved_21();
    virtual void reserved_22();
    virtual void reserved_23();
    virtual void reserved_24();
    virtual void reserved_25();
    virtual void reserved_26();
    virtual void reserved_27();
    virtual void reserved_28();
    virtual void reserved_29();
    virtual void reserved_30();
    virtual void reserved_31();
    virtual void reserved_32();
    virtual void reserved_33();
    virtual void reserved_34();
    virtual void reserved_35();
    virtual void reserved_36();
    virtual void reserved_37();
    virtual void reserved_38();
    virtual void reserved_39();
    virtual void reserved_40();
    virtual void reserved_41();
    virtual void reserved_42();
    virtual M2C_UNK invoke(...);
};
struct MethodTable2 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual M2C_UNK invoke(...);
};
extern "C" M2C_UNK LoadCanvasCharFileWithFormat(...);
extern "C" M2C_UNK LoadCanvasCharFile(...);
extern "C" M2C_UNK ResetMicrogameRuntime(...);
extern "C" M2C_UNK LoadTwoResources(...);
extern "C" M2C_UNK AllocateWorkBuffers(...);
extern "C" M2C_UNK LoadSoundDataWhenIdle(...);
extern "C" M2C_UNK LoadPaletteResourceAt(...);
extern "C" M2C_UNK SetupSpriteWithResource(...);
extern "C" M2C_UNK LoadSceneResourceDefault(...);
extern "C" M2C_UNK LoadPaletteFile_02007a6c(...);
extern "C" M2C_UNK LoadBackgroundDefault(...);
extern "C" M2C_UNK LoadScreenTilemap(...);
extern "C" M2C_UNK FillTileGrid_02009718(...);
extern "C" M2C_UNK ResetBackgroundLayers(...);
extern "C" M2C_UNK ResetAllBackgroundLayers(...);
extern "C" M2C_UNK SetSpriteAnimationIndex(...);
extern "C" M2C_UNK LoadSceneCharResource(...);
extern "C" M2C_UNK StartWidgetMotionDefault(...);
extern "C" M2C_UNK SetControlVisibility(...);
extern "C" M2C_UNK AttachChildToVector_02010eb0(...);
extern "C" M2C_UNK SetSpriteAnimParams(...);
extern "C" M2C_UNK ShowControlWithParams(...);
extern "C" M2C_UNK NNS_G2dFontInitAuto(...);
extern "C" M2C_UNK StartRandomWidgetMotion(...);
extern "C" M2C_UNK ResetRecordBuffer_021e4e04(...);
extern "C" M2C_UNK target_01ffe200;
extern "C" M2C_UNK target_020ca010;
extern "C" M2C_UNK target_021a0a6c;
extern "C" M2C_UNK target_021a0ad0;
extern "C" M2C_UNK target_021a2d24;
extern "C" M2C_UNK target_021cad24;
extern "C" M2C_UNK target_021e763c;
extern "C" M2C_UNK target_021e77e0;
extern "C" M2C_UNK target_021e7ddc;
extern "C" M2C_UNK target_021e7de8;
extern "C" M2C_UNK target_021e7dfc;
extern "C" M2C_UNK target_021e7e10;
extern "C" M2C_UNK target_021e7e24;
extern "C" M2C_UNK target_021e7e38;
extern "C" M2C_UNK target_021e7e4c;
extern "C" M2C_UNK target_021e7e60;
extern "C" M2C_UNK target_021e7e74;
extern "C" M2C_UNK target_021e7e84;
extern "C" M2C_UNK target_021e7e94;
extern "C" M2C_UNK target_021e7ea4;
extern "C" M2C_UNK target_021e7eb4;
extern "C" M2C_UNK target_021e7ec4;
extern "C" M2C_UNK target_021e7ed4;
extern "C" M2C_UNK target_021e7ee4;
extern "C" M2C_UNK target_021e7ef8;
extern "C" M2C_UNK SelectAvailableMenuSlot;
extern "C" M2C_UNK target_021e7f20;
extern "C" M2C_UNK target_021e7f30;
extern "C" M2C_UNK target_021e7f40;
extern "C" M2C_UNK target_021e7f50;
extern "C" M2C_UNK target_021e7f64;
extern "C" M2C_UNK target_021e7f78;
extern "C" M2C_UNK target_021e7f8c;
extern "C" M2C_UNK target_021e7f9c;
extern "C" M2C_UNK target_021e7fac;
extern "C" M2C_UNK target_021e7fbc;
extern "C" M2C_UNK target_021e7fcc;
extern "C" M2C_UNK target_021e7fdc;
extern "C" M2C_UNK target_021e7fec;
extern "C" M2C_UNK target_021e7ffc;
extern "C" M2C_UNK target_021e8008;
extern "C" M2C_UNK target_021e801c;
extern "C" M2C_UNK target_021e8030;
extern "C" M2C_UNK target_021e8044;
extern "C" M2C_UNK target_021e804c;
extern "C" M2C_UNK target_021e8060;
extern "C" s32 target_020c0b70;
extern "C" u32 target_021a2c38;
extern "C" u32 target_021a2c78;
extern "C" u32 target_021a2c80;
extern "C" s32 NextMicrogameRandomValue(...);
extern "C" s32 LoadFile(...);
extern "C" s32 GetSpriteShapeSizeIndex(...);
extern "C" s32 LoadAndRegisterPaletteFile(...);
extern "C" s32 LoadAndRegisterTextureFile(...);
extern "C" s32 LoadValidatedArchiveRecordB(...);
extern "C" void SetSceneTimerFields(...);
extern "C" void ShutdownSceneThread(...);
extern "C" void ConfigureSceneDisplay(...);

extern "C" void ov020_021df314_usa_Function(void *arg0) {
    u32 sp1C[0x40];
    s32 sp18;
    s32 sp14;
    void *sp10;
    void *spC;
    void *sp8;
    s16 var_r0;
    s16 var_r4;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r2;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r8;
    s32 var_r10;
    s32 var_r4_2;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r7;
    s32 var_r8;
    s8 var_r5;
    u32 temp_r0_5;
    void *temp_r0;
    void *temp_r0_2;
    void *temp_r10;
    void *temp_r11;
    void *temp_r11_2;
    void *temp_r7;
    void *var_r1;
    void *var_r1_2;
    void *var_r2;
    void *var_r3;

    ShutdownSceneThread(arg0);
    LoadTwoResources(&target_021e7ddc);
    LoadSceneCharResource(0x30, &target_021e7de8, 0, 1);
    ResetBackgroundLayers(&target_021a0ad0);
    ResetAllBackgroundLayers(&target_021a0ad0);
    LoadCanvasCharFileWithFormat(((u8 *)arg0) + 0x2508, &target_021e7dfc, 0, 1);
    LoadCanvasCharFileWithFormat(((u8 *)arg0) + 0x2530, &target_021e7e10, 0, 1);
    switch (target_021a2c38) {
    case 7:
    case 8:
    case 9:
    case 11:
        break;
    default:
        LoadCanvasCharFileWithFormat(((u8 *)arg0) + 0x2558, &target_021e7e60, 0, 1);
        break;
    case 2:
    case 10:
        switch (target_021a2c80) {
        default:
            LoadCanvasCharFileWithFormat(((u8 *)arg0) + 0x2558, &target_021e7e38, 0, 1);
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            LoadCanvasCharFileWithFormat(((u8 *)arg0) + 0x2558, &target_021e7e24, 0, 1);
            break;
        }
        break;
    case 3:
        LoadCanvasCharFileWithFormat(((u8 *)arg0) + 0x2558, &target_021e7e4c, 0, 1);
        break;
    }
    LoadCanvasCharFile(((u8 *)arg0) + 0x2580, &target_021e7e74, 0, 1);
    LoadSceneResourceDefault(((u8 *)arg0) + 0x25A8, &target_021e7e84, 0);
    LoadSceneResourceDefault(((u8 *)arg0) + 0x25B4, &target_021e7e94, 0);
    LoadSceneResourceDefault(((u8 *)arg0) + 0x25C0, &target_021e7ea4, 0);
    LoadSceneResourceDefault(((u8 *)arg0) + 0x25CC, &target_021e7eb4, 0);
    LoadSceneResourceDefault(((u8 *)arg0) + 0x25D8, &target_021e7ec4, 0);
    if (target_021a2c38 != 7) {
        LoadSceneResourceDefault(((u8 *)arg0) + 0x25E4, &target_021e7ed4, 0);
    }
    switch (target_021a2c38) {
    case 2:
    case 10:
        switch (target_021a2c80) {
        default:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            LoadPaletteFile_02007a6c(((u8 *)arg0) + 0x25A8, &target_021e7ee4, 0, 0, 0x40);
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            SetupSpriteWithResource(((u8 *)arg0) + 0x25A8, 0x94, ((u8 *)arg0) + 0x25E4, ((target_021a2c80 * 0x10) + 1) * 2, 0xA);
            break;
        case 5:
        case 14:
        case 18:
            LoadPaletteFile_02007a6c(((u8 *)arg0) + 0x25A8, &target_021e7ee4, 0, 0, 0x40);
            break;
        case 6:
        case 15:
        case 19:
            LoadPaletteFile_02007a6c(((u8 *)arg0) + 0x25A8, &target_021e7ee4, 0, 0x40, 0x40);
            break;
        case 7:
        case 16:
        case 20:
            LoadPaletteFile_02007a6c(((u8 *)arg0) + 0x25A8, &target_021e7ee4, 0, 0x80, 0x40);
            break;
        case 8:
        case 17:
        case 21:
            LoadPaletteFile_02007a6c(((u8 *)arg0) + 0x25A8, &target_021e7ee4, 0, 0x80, 0x40);
            break;
        }
        break;
    case 3:
        LoadSceneResourceDefault(((u8 *)arg0) + 0x25A8, &target_021e7ef8, 0);
        break;
    default:
        LoadSceneResourceDefault(((u8 *)arg0) + 0x25A8, &SelectAvailableMenuSlot, 0);
        break;
    }
    LoadScreenTilemap(((u8 *)arg0) + 0x25F0, &target_021e7f20, 0, 0);
    LoadScreenTilemap(((u8 *)arg0) + 0x2604, &target_021e7f30, 0, 0);
    FillTileGrid_02009718(((u8 *)arg0) + 0x25F0, 0xC);
    FillTileGrid_02009718(((u8 *)arg0) + 0x2604, 0xC);
    switch (target_021a2c38) {
    case 7:
    case 8:
    case 9:
    case 11:
        break;
    default:
        LoadScreenTilemap(((u8 *)arg0) + 0x2618, &target_021e7f78, 0, 0);
        break;
    case 2:
    case 10:
        switch (target_021a2c80) {
        default:
            LoadScreenTilemap(((u8 *)arg0) + 0x2618, &target_021e7f50, 0, 0);
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            LoadScreenTilemap(((u8 *)arg0) + 0x2618, &target_021e7f40, 0, 0);
            break;
        }
        break;
    case 3:
        LoadScreenTilemap(((u8 *)arg0) + 0x2618, &target_021e7f64, 0, 0);
        break;
    }
    FillTileGrid_02009718(((u8 *)arg0) + 0x2618, 9);
    M2C_FIELD(arg0, s32 *, 0x24C8) = LoadAndRegisterPaletteFile(((u8 *)arg0) + 0x24D0, &target_021e7f8c, 0);
    M2C_FIELD(arg0, s32 *, 0x24CC) = LoadAndRegisterTextureFile(((u8 *)arg0) + 0x24D4, &target_021e7f9c, 0);
    M2C_FIELD(arg0, s32 *, 0x24D8) = LoadAndRegisterPaletteFile(((u8 *)arg0) + 0x24E0, &target_021e7fac, 0);
    M2C_FIELD(arg0, s32 *, 0x24DC) = LoadAndRegisterTextureFile(((u8 *)arg0) + 0x24E4, &target_021e7fbc, 0);
    M2C_FIELD(arg0, s32 *, 0x24E8) = LoadAndRegisterPaletteFile(((u8 *)arg0) + 0x24F0, &target_021e7fcc, 0);
    M2C_FIELD(arg0, s32 *, 0x24EC) = LoadAndRegisterTextureFile(((u8 *)arg0) + 0x24F4, &target_021e7fdc, 0);
    LoadPaletteResourceAt((0xC * GetSpriteShapeSizeIndex(0x14)) + (s32) &target_021a0a6c, 0x120, ((u8 *)arg0) + 0x25A8);
    LoadPaletteResourceAt((0xC * GetSpriteShapeSizeIndex(0x24)) + (s32) &target_021a0a6c, 0x120, ((u8 *)arg0) + 0x25A8);
    LoadPaletteResourceAt((0xC * GetSpriteShapeSizeIndex(0x18)) + (s32) &target_021a0a6c, 0x120, ((u8 *)arg0) + 0x25B4);
    LoadPaletteResourceAt((0xC * GetSpriteShapeSizeIndex(0x28)) + (s32) &target_021a0a6c, 0x120, ((u8 *)arg0) + 0x25B4);
    ((MethodTable2 *)(((u8 *)(arg0) + 0x3F824)))->invoke();
    M2C_FIELD(arg0, s32 *, 0x3F834) = 9;
    M2C_FIELD(arg0, s32 *, 0x3F838) = 9;
    M2C_FIELD(arg0, void **, 0x40904) = (void *) (((u8 *)arg0) + 0x2C2C);
    ResetMicrogameRuntime(((u8 *)arg0) + 0xD640, NextMicrogameRandomValue(&target_01ffe200));
    SetSceneTimerFields(((u8 *)arg0) + 0xD640, target_020c0b70);
    switch (target_021a2c38) {
    case 2:
    case 10:
        switch (target_021a2c80) {
        default:
            break;
        case 0:
            M2C_FIELD(arg0, s16 *, 0x409A4) = 0xBE;
            M2C_FIELD(arg0, s16 *, 0x409A6) = 0xBF;
            break;
        case 1:
            M2C_FIELD(arg0, s16 *, 0x409A4) = 0xC0;
            M2C_FIELD(arg0, s16 *, 0x409A6) = 0xC1;
            break;
        case 2:
            M2C_FIELD(arg0, s16 *, 0x409A4) = 0xC2;
            M2C_FIELD(arg0, s16 *, 0x409A6) = 0xC3;
            break;
        case 3:
            M2C_FIELD(arg0, s16 *, 0x409A4) = 0xC4;
            M2C_FIELD(arg0, s16 *, 0x409A6) = 0xC5;
            break;
        case 4:
            M2C_FIELD(arg0, s16 *, 0x409A4) = 0xC6;
            M2C_FIELD(arg0, s16 *, 0x409A6) = 0xC7;
            break;
        }
        break;
    case 8:
        if (*(&target_021e763c + M2C_FIELD(&target_021cad24, s32 *, 0xB54)) == 0) {
            M2C_FIELD(arg0, s16 *, 0x409A4) = -1;
            M2C_FIELD(arg0, s16 *, 0x409A6) = -1;
        }
        break;
    }
    LoadTwoResources(&target_021e7ddc);
    LoadBackgroundDefault(&target_021a0a6c, 0x38, &target_021e7fec, 0);
    LoadTwoResources(&target_021e7ffc);
    LoadSceneCharResource(0x30, &target_021e8008, 0x18000, 1);
    if (target_021a2c38 != 7) {
        M2C_FIELD(arg0, s32 *, 0x24F8) = LoadAndRegisterPaletteFile(((u8 *)arg0) + 0x2500, &target_021e801c, 0);
        M2C_FIELD(arg0, s32 *, 0x24FC) = LoadAndRegisterTextureFile(((u8 *)arg0) + 0x2504, &target_021e8030, 0);
    }
    var_r3 = arg0;
    if (arg0 != NULL) {
        var_r3 = ((u8 *)arg0) + 0x38;
    }
    M2C_FIELD(arg0, void **, 0x275C) = var_r3;
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x2704);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x2C2C);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x6684);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x6BAC);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x6C84);
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x262C);
    if ((target_021a2c38 != 2) && (target_021a2c38 != 0xA)) {

    } else {
        AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0x703C);
    }
    if ((target_021a2c38 != 6) && (target_021a2c38 != 0xB)) {
        AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0xD3F4);
    }
    AttachChildToVector_02010eb0(((u8 *)arg0) + 0x38, ((u8 *)arg0) + 0xD564);
    if ((target_021a2c38 != 2) && (target_021a2c38 != 0xA)) {

    } else {
        var_r4 = 5;
        switch ((u32) target_021a2c38) {
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
            break;
        case 0:
            break;
        case 1:
        case 2:
        case 10:
            switch (target_021a2c80) {
            default:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 17:
                var_r4 = 6;
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                var_r4 = 1;
                break;
            case 5:
            case 14:
            case 18:
                var_r4 = 6;
                break;
            case 6:
            case 15:
            case 19:
                var_r4 = 7;
                break;
            case 7:
            case 16:
            case 20:
                var_r4 = 8;
                break;
            }
            break;
        case 3:
            var_r4 = 4;
            break;
        }
        var_r2 = arg0;
        if (arg0 != NULL) {
            var_r2 = ((u8 *)arg0) + 0x38;
        }
        M2C_FIELD(arg0, void **, 0x7094) = var_r2;
        M2C_FIELD(arg0, s32 *, 0x7098) = (s32) M2C_FIELD(&target_021e77e0, s32 *, 0x60);
        M2C_FIELD(arg0, s32 *, 0x709C) = (s32) M2C_FIELD(&target_021e77e0, s32 *, 0x64);
        switch (target_021a2c80) {
        default:
            StartWidgetMotionDefault(((u8 *)arg0) + 0x7060, 0, -1, 0, 0x180, 1);
            StartWidgetMotionDefault(((u8 *)arg0) + 0x7060, 0x118, -1, 0, 0x180, 1);
            StartWidgetMotionDefault(((u8 *)arg0) + 0x7060, 0x12E, -1, 0, 0x90, 1);
            StartWidgetMotionDefault(((u8 *)arg0) + 0x7138, 0, -1, 0, 0, 0);
            StartWidgetMotionDefault(((u8 *)arg0) + 0x7138, 0xBE, -1, 0, 0, 1);
            StartWidgetMotionDefault(((u8 *)arg0) + 0x7138, 0xDC, -1, 0xC8, 0, 0);
            StartWidgetMotionDefault(((u8 *)arg0) + 0x7138, 0xE6, var_r4, -0xC8, 0, 1);
            StartWidgetMotionDefault(((u8 *)arg0) + 0x7138, 0x104, -1, 0, 0, 0);
            StartWidgetMotionDefault(((u8 *)arg0) + 0x76F8, 0, -1, 0xC8, 0, 0);
            StartWidgetMotionDefault(((u8 *)arg0) + 0x76F8, 0x96, -1, 0xC8, 0, 1);
            StartWidgetMotionDefault(((u8 *)arg0) + 0x76F8, 0xB4, -1, 0, 0, 1);
            StartWidgetMotionDefault(((u8 *)arg0) + 0x76F8, 0xBE, -1, 0, 0, 1);
            StartWidgetMotionDefault(((u8 *)arg0) + 0x76F8, 0xDC, -1, 0xC8, 0, 0);
            StartWidgetMotionDefault(((u8 *)arg0) + 0x76F8, 0xE6, 0xA, -0xC8, 0, 1);
            StartWidgetMotionDefault(((u8 *)arg0) + 0x76F8, 0x104, -1, 0, 0, 0);
            StartWidgetMotionDefault(((u8 *)arg0) + 0x76F8, 0x118, 0, 0, 0, 0);
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            StartWidgetMotionDefault(((u8 *)arg0) + 0x7060, 0, -1, 0, 0x180, 1);
            StartWidgetMotionDefault(((u8 *)arg0) + 0x7060, 0x94, -1, 0, 0x180, 1);
            StartWidgetMotionDefault(((u8 *)arg0) + 0x7060, 0xB4, -1, 0, 0, 1);
            break;
        }
        SetSpriteAnimParams(((u8 *)arg0) + 0x7284, M2C_FIELD(arg0, s32 *, 0x24F0), M2C_FIELD(arg0, s32 *, 0x24F4), 0);
        M2C_FIELD(arg0, s16 *, 0x73F0) = 0x28;
        SetSpriteAnimationIndex(((u8 *)arg0) + 0x734C, var_r4);
        M2C_FIELD(arg0, s16 *, 0x7298) = 0x80;
        M2C_FIELD(arg0, s16 *, 0x729A) = -0x3C;
        AttachChildToVector_02010eb0(((u8 *)arg0) + 0x703C, ((u8 *)arg0) + 0x7284);
        SetSpriteAnimParams(((u8 *)arg0) + 0x7114, M2C_FIELD(arg0, s32 *, 0x24F0), M2C_FIELD(arg0, s32 *, 0x24F4), 0);
        M2C_FIELD(arg0, s16 *, 0x7280) = 0x18;
        SetSpriteAnimationIndex(((u8 *)arg0) + 0x71DC, 1);
        M2C_FIELD(arg0, s16 *, 0x7128) = 0x80;
        M2C_FIELD(arg0, s16 *, 0x712A) = -0xFC;
        AttachChildToVector_02010eb0(((u8 *)arg0) + 0x703C, ((u8 *)arg0) + 0x7114);
        switch (target_021a2c80) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
        default:
            SetSpriteAnimParams(((u8 *)arg0) + 0x76D4, M2C_FIELD(arg0, s32 *, 0x24F0), M2C_FIELD(arg0, s32 *, 0x24F4), 0);
            M2C_FIELD(arg0, s16 *, 0x7840) = 0x18;
            SetSpriteAnimationIndex(((u8 *)arg0) + 0x779C, 9);
            M2C_FIELD(arg0, s16 *, 0x76E8) = 0x80;
            M2C_FIELD(arg0, s16 *, 0x76EA) = -0xEF;
            AttachChildToVector_02010eb0(((u8 *)arg0) + 0x703C, ((u8 *)arg0) + 0x76D4);
            SetSpriteAnimParams(((u8 *)arg0) + 0x7564, M2C_FIELD(arg0, s32 *, 0x24F0), M2C_FIELD(arg0, s32 *, 0x24F4), 0);
            M2C_FIELD(arg0, s16 *, 0x76D0) = 0x28;
            SetSpriteAnimationIndex(((u8 *)arg0) + 0x762C, 3);
            M2C_FIELD(arg0, s16 *, 0x7578) = 0x80;
            M2C_FIELD(arg0, s16 *, 0x757A) = -0xA;
            AttachChildToVector_02010eb0(((u8 *)arg0) + 0x703C, ((u8 *)arg0) + 0x7564);
            SetSpriteAnimParams(((u8 *)arg0) + 0x73F4, M2C_FIELD(arg0, s32 *, 0x24F0), M2C_FIELD(arg0, s32 *, 0x24F4), 0);
            M2C_FIELD(arg0, s16 *, 0x7560) = 0x18;
            SetSpriteAnimationIndex(((u8 *)arg0) + 0x74BC, 3);
            M2C_FIELD(arg0, s16 *, 0x7408) = 0x80;
            M2C_FIELD(arg0, s16 *, 0x740A) = -0xCA;
            AttachChildToVector_02010eb0(((u8 *)arg0) + 0x703C, ((u8 *)arg0) + 0x73F4);
            break;
        }
        var_r4_2 = 0;
        do {
            var_r5 = 0;
            temp_r2 = var_r4_2 * 0x22E0;
            temp_r7 = ((u8 *)arg0) + 0x7844 + temp_r2;
            spC = ((u8 *)arg0) + 0x3C;
            temp_r10 = ((u8 *)arg0) + temp_r2;
            sp10 = ((u8 *)arg0) + 0x2000;
            var_r6 = 0;
loop_194:
            temp_r8 = var_r5 * 0x174;
            temp_r11 = ((u8 *)temp_r10) + temp_r8;
            var_r1 = arg0;
            if (arg0 != NULL) {
                var_r1 = ((u8 *)arg0) + 0x38;
            }
            M2C_FIELD(temp_r11, void **, 0x789C) = var_r1;
            temp_r0 = ((u8 *)temp_r7) + temp_r8;
            sp8 = temp_r0;
            SetSpriteAnimParams(temp_r0, M2C_FIELD(sp10, s32 *, 0x500), 0, 0x300);
            M2C_FIELD(temp_r11, s8 *, 0x7900) = var_r5;
            temp_r11_2 = ((u8 *)temp_r10) + temp_r8;
            M2C_FIELD(temp_r0, u16 *, 0x164) = (u16) ((M2C_FIELD(temp_r0, u16 *, 0x164) & ~0xC00) | 0x400);
            if (var_r4_2 == 0) {
                var_r0 = 0x20;
            } else {
                var_r0 = 0x10;
            }
            M2C_FIELD(temp_r11_2, s16 *, 0x79B0) = (s16) (var_r0 | 8);
            SetControlVisibility(((u8 *)temp_r7) + temp_r8, 0);
            AttachChildToVector_02010eb0(((u8 *)spC) + 0x7000, ((u8 *)temp_r7) + temp_r8);
            M2C_FIELD(temp_r11_2, s32 *, 0x784C) = 0;
            temp_r0_2 = ((u8 *)arg0) + temp_r8;
            var_r5 += 1;
            sp14 = M2C_FIELD(&target_021e77e0, s32 *, 0xB0);
            temp_r0_3 = M2C_FIELD(&target_021e77e0, s32 *, 0xB4) - 0x70;
            M2C_FIELD(temp_r0_2, s32 *, 0x78F8) = (s32) M2C_FIELD(&target_021e77e0, s32 *, 0xB0);
            M2C_FIELD(temp_r0_2, s32 *, 0x78FC) = temp_r0_3;
            sp18 = temp_r0_3;
            if ((s32) var_r5 < 0x18) {
                goto loop_194;
            }
            var_r4_2 += 1;
        } while (var_r4_2 < 2);
        M2C_FIELD(arg0, s32 *, 0x41210) = 0;
        var_r7 = 0x18;
        var_r8 = 0x30;
        switch (target_021a2c78) {
        default:
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
loop_222:
            if (var_r6 < 0x12) {
                if ((s32) M2C_FIELD(arg0, s32 *, 0x41210) >= 0x18) {

                } else {
                    if (LoadValidatedArchiveRecordB(&target_021a2d24, sp1C, 0, 1, (target_021a2c78 * 0x12) + var_r6) != 0) {
                        temp_r3 = M2C_FIELD(arg0, s32 *, 0x41210) * 0x174;
                        StartRandomWidgetMotion(arg0, ((u8 *)arg0) + 0x7844 + temp_r3, ((u8 *)arg0) + 0x9B24 + temp_r3, sp1C, var_r7, var_r8);
                        var_r7 = (s32) (u16) (var_r7 + ((NextMicrogameRandomValue(&target_01ffe200) & 3) + 2 + ((s32) (var_r6 + ((u32) (var_r6 >> 2) >> 0x1D)) >> 3)));
                        var_r8 = (s32) (u16) (var_r7 + 0x18);
                        M2C_FIELD(arg0, s32 *, 0x41210) = (s32) (M2C_FIELD(arg0, s32 *, 0x41210) + 1);
                    }
                    var_r6 += 1;
                    goto loop_222;
                }
            }
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
loop_229:
            if ((var_r6 < 0x12) && ((s32) M2C_FIELD(arg0, s32 *, 0x41210) < 0x18)) {
                if (LoadValidatedArchiveRecordB(&target_021a2d24, sp1C, 0, 0, ((target_021a2c78 - 9) * 0x12) + var_r6) != 0) {
                    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x41210) * 0x174;
                    StartRandomWidgetMotion(arg0, ((u8 *)arg0) + 0x7844 + temp_r3_2, ((u8 *)arg0) + 0x9B24 + temp_r3_2, sp1C, var_r7, var_r8);
                    var_r7 = (s32) (u16) (var_r7 + ((NextMicrogameRandomValue(&target_01ffe200) & 3) + 2 + ((s32) (var_r6 + ((u32) (var_r6 >> 2) >> 0x1D)) >> 3)));
                    var_r8 = (s32) (u16) (var_r7 + 0x18);
                    M2C_FIELD(arg0, s32 *, 0x41210) = (s32) (M2C_FIELD(arg0, s32 *, 0x41210) + 1);
                }
                var_r6 += 1;
                goto loop_229;
            }
            break;
        }
        if ((s32) target_021a2c78 <= 0x13) {
            if ((s32) target_021a2c78 < 0x13) {
                if ((s32) target_021a2c78 <= 8) {
                    temp_r0_4 = target_021a2c78 - 5;
                    if (temp_r0_4 >= 0) {
                        switch (temp_r0_4) {
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                            break;
                        }
                        goto block_248;
                    }
                } else if (target_021a2c78 != 0x12) {

                } else {
                    goto block_248;
                }
            } else {
                goto block_248;
            }
        } else if ((s32) target_021a2c78 <= 0x14) {
            if (target_021a2c78 != 0x14) {

            } else {
                goto block_248;
            }
        } else if (target_021a2c78 == 0x15) {
block_248:
            var_r6_2 = 0;
loop_252:
            if ((var_r6_2 < 0x5A) && ((s32) M2C_FIELD(arg0, s32 *, 0x41210) < 0x18)) {
                if (LoadValidatedArchiveRecordB(&target_021a2d24, sp1C, 0, 1, var_r6_2) != 0) {
                    temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x41210) * 0x174;
                    StartRandomWidgetMotion(arg0, ((u8 *)arg0) + 0x7844 + temp_r3_3, ((u8 *)arg0) + 0x9B24 + temp_r3_3, sp1C, var_r7, var_r8);
                    temp_r3_4 = M2C_FIELD(arg0, s32 *, 0x41210);
                    var_r7 = (s32) (u16) (var_r7 + ((NextMicrogameRandomValue(&target_01ffe200) & 3) + 2 + ((s32) (temp_r3_4 + ((u32) (temp_r3_4 >> 2) >> 0x1D)) >> 3)));
                    M2C_FIELD(arg0, s32 *, 0x41210) = (s32) (M2C_FIELD(arg0, s32 *, 0x41210) + 1);
                    var_r8 = (s32) (u16) (var_r7 + 0x18);
                }
                var_r6_2 += 1;
                goto loop_252;
            }
        }
        temp_r0_5 = target_021a2c78 - 0xE;
        switch (temp_r0_5) {
        default:
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            var_r10 = 0;
loop_270:
            if ((var_r10 < 0x5A) && ((s32) M2C_FIELD(arg0, s32 *, 0x41210) < 0x18)) {
                if (LoadValidatedArchiveRecordB(&target_021a2d24, sp1C, 0, 0, var_r10) != 0) {
                    temp_r3_5 = M2C_FIELD(arg0, s32 *, 0x41210) * 0x174;
                    StartRandomWidgetMotion(arg0, ((u8 *)arg0) + 0x7844 + temp_r3_5, ((u8 *)arg0) + 0x9B24 + temp_r3_5, sp1C, var_r7, var_r8);
                    temp_r3_6 = M2C_FIELD(arg0, s32 *, 0x41210);
                    var_r7 = (s32) (u16) (var_r7 + ((NextMicrogameRandomValue(&target_01ffe200) & 3) + 2 + ((s32) (temp_r3_6 + ((u32) (temp_r3_6 >> 2) >> 0x1D)) >> 3)));
                    M2C_FIELD(arg0, s32 *, 0x41210) = (s32) (M2C_FIELD(arg0, s32 *, 0x41210) + 1);
                    var_r8 = (s32) (u16) (var_r7 + 0x18);
                }
                var_r10 += 1;
                goto loop_270;
            }
            break;
        }
    }
    var_r1_2 = arg0;
    if (arg0 != NULL) {
        var_r1_2 = ((u8 *)arg0) + 0x38;
    }
    M2C_FIELD(arg0, void **, 0xD5BC) = var_r1_2;
    M2C_FIELD(arg0, u8 *, 0xD585) = (u8) ((M2C_FIELD(arg0, u8 *, 0xD585) & ~1) | 1);
    if (target_021a2c38 == 1) {
        ShowControlWithParams(((u8 *)arg0) + 0xD564, 1, 1, 1, 1);
    } else {
        ShowControlWithParams(((u8 *)arg0) + 0xD564, 1, 0x10, 1, 1);
    }
    ResetRecordBuffer_021e4e04(((u8 *)arg0) + 0x409AC);
    M2C_FIELD(arg0, void **, 0x409AC) = arg0;
    LoadTwoResources(&target_021e8044);
    M2C_FIELD(arg0, s32 *, 0x41214) = LoadFile(&target_021e804c, 0);
    NNS_G2dFontInitAuto(((u8 *)arg0) + 0x41218, M2C_FIELD(arg0, s32 *, 0x41214));
    M2C_FIELD(arg0, s32 *, 0x41220) = LoadFile(&target_021e8060, 0);
    NNS_G2dFontInitAuto(((u8 *)arg0) + 0x41224, M2C_FIELD(arg0, s32 *, 0x41220));
    ((MethodTable43 *)(arg0))->invoke();
    ConfigureSceneDisplay(arg0);
    if ((target_021a2c38 == 2) && (target_021a2c78 == 1)) {
        AllocateWorkBuffers(&target_020ca010);
        LoadSoundDataWhenIdle(&target_020ca010, 1, 0x26);
    }
}

