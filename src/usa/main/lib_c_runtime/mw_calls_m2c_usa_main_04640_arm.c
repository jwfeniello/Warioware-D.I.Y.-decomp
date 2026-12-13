/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_020b7040 main_020b7040_usa_m2c
#define __sinit_020b7000 main_020b7000_usa_m2c
#define __sinit_020b716c main_020b716c_usa_m2c
#define __sinit_020b70ac main_020b70ac_usa_m2c
#define __sinit_020b7014 main_020b7014_usa_m2c
#define __sinit_020b70c0 main_020b70c0_usa_m2c
#define __sinit_020b7140 main_020b7140_usa_m2c
#define __sinit_020b70ec main_020b70ec_usa_m2c
#define __sinit_020b6fd8 main_020b6fd8_usa_m2c
#define __sinit_020b7054 main_020b7054_usa_m2c
#define __sinit_020b7080 main_020b7080_usa_m2c
#define __sinit_020b6fac main_020b6fac_usa_m2c
#define __sinit_020b6fc0 main_020b6fc0_usa_m2c
#define __sinit_020b712c main_020b712c_usa_m2c
#define __sinit_020b7198 main_020b7198_usa_m2c
#define __sinit_020b6f98 main_020b6f98_usa_m2c
#define __sinit_020b6fec main_020b6fec_usa_m2c
#define __sinit_020b7100 main_020b7100_usa_m2c
#define RegisterGlobalDestructor target_020b649c
#define gSound target_020ca010
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
#define gMessageBank target_021a2760
#define gSaveManager target_021a2d24
#define gTutorialScript target_021cc990
#define DoNothing_02002780 target_02002780
#define ClearFieldC00 target_02002890
#define ConstructWithArg target_02002bf0
#define DestroyAndReturn_02003b3c target_02003b3c
#define DestroyAndReturn_02004de0 target_02004de0
#define InitColorTableEntries target_02004f60
#define InitSoundManager target_02005bf8
#define ClearSoundStateFields target_02006c98
#define ZeroSixWords target_020077e8
#define ConstructStaticArray7x12 target_02007da8
#define DoNothing_0200814c target_0200814c
#define ConstructStaticArray8x20 target_02009ae8
#define DoNothing_0200ac5c target_0200ac5c
#define ClearMessageBanks target_0200c25c
#define DestructLidStateHolder target_020268fc
#define ConstructGameApp target_02027bb8
#define InitSaveManagerState target_0202a788
#define ConstructScriptSceneState target_02034964
#define gRandom target_01ffe200
#define DestroySoundSubsystem target_02006bfc
#define DestroyAndReturn_02007808 target_02007808
#define ConstructArray7 target_02008034
#define ConstructArray8 target_02009e10
#define DestructAndReturnSelf_0200c288 target_0200c288
#define ConstructWithTypeInfo_020283d8 target_020283d8
#define DestructAndReturnSelf_0202a7f8 target_0202a7f8
#define DestructBufferObject target_020349dc
#define gDmaQueue target_020c88a4
#define gScreens target_020c94f4
#define gKeyInput target_020c975c
#define gTouchInput target_020c97d8
#define gBackupDevice target_0219f920
#define gOamSystem target_021a0b70
#define gLid target_021a2b3c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

 DoNothing_02002780();
 ClearFieldC00();
 ConstructWithArg();
 DestroyAndReturn_02003b3c();
 DestroyAndReturn_02004de0();
 InitColorTableEntries();
 InitSoundManager();
 ClearSoundStateFields();
 ZeroSixWords();
 ConstructStaticArray7x12();
 DoNothing_0200814c();
 ConstructStaticArray8x20();
 DoNothing_0200ac5c();
 ClearMessageBanks();
 DestructLidStateHolder();
 ConstructGameApp();
 InitSaveManagerState();
 ConstructScriptSceneState();
 RegisterGlobalDestructor();
extern M2C_UNK gRandom;
extern M2C_UNK DestroySoundSubsystem;
extern M2C_UNK DestroyAndReturn_02007808;
extern M2C_UNK ConstructArray7;
extern M2C_UNK ConstructArray8;
extern M2C_UNK DestructAndReturnSelf_0200c288;
extern M2C_UNK ConstructWithTypeInfo_020283d8;
extern M2C_UNK DestructAndReturnSelf_0202a7f8;
extern M2C_UNK DestructBufferObject;
extern M2C_UNK target_020c88a0;
extern M2C_UNK gDmaQueue;
extern M2C_UNK gScreens;
extern M2C_UNK gKeyInput;
extern M2C_UNK gTouchInput;
extern M2C_UNK target_020ca004;
extern M2C_UNK gSound;
extern M2C_UNK gBackupDevice;
extern M2C_UNK target_021a0a0c;
extern M2C_UNK target_021a0a18;
extern M2C_UNK target_021a0a60;
extern M2C_UNK gPalettes;
extern M2C_UNK target_021a0ac0;
extern M2C_UNK target_021a0ac4;
extern M2C_UNK gBgLayers;
extern M2C_UNK gOamSystem;
extern M2C_UNK target_021a2754;
extern M2C_UNK gMessageBank;
extern M2C_UNK gLid;
extern M2C_UNK target_021a2cc8;
extern M2C_UNK target_021a2cd4;
extern M2C_UNK target_021a2d18;
extern M2C_UNK gSaveManager;
extern M2C_UNK target_021cc984;
extern M2C_UNK gTutorialScript;

void __sinit_020b7040(void) {
    ClearSoundStateFields(&gBackupDevice);
}

void __sinit_020b7000(void) {
    InitColorTableEntries(&gTouchInput);
}

void __sinit_020b716c(void) {
    InitSaveManagerState(&gSaveManager);
    RegisterGlobalDestructor(&gSaveManager, &DestructAndReturnSelf_0202a7f8, (s32) &target_021a2d18);
}

void __sinit_020b70ac(void) {
    DoNothing_0200814c(&target_021a0ac0);
}

void __sinit_020b7014(void) {
    InitSoundManager(&gSound);
    RegisterGlobalDestructor(&gSound, &DestroySoundSubsystem, (s32) &target_020ca004);
}

void __sinit_020b70c0(void) {
    ConstructStaticArray8x20(&gBgLayers);
    RegisterGlobalDestructor(&gBgLayers, &ConstructArray8, (s32) &target_021a0ac4);
}

void __sinit_020b7140(void) {
    ConstructGameApp(&target_021a2cd4);
    RegisterGlobalDestructor(&target_021a2cd4, &ConstructWithTypeInfo_020283d8, (s32) &target_021a2cc8);
}

void __sinit_020b70ec(void) {
    DoNothing_0200ac5c(&gOamSystem);
}

void __sinit_020b6fd8(void) {
    DestroyAndReturn_02003b3c(&gScreens);
}

void __sinit_020b7054(void) {
    ZeroSixWords(&target_021a0a18);
    RegisterGlobalDestructor(&target_021a0a18, &DestroyAndReturn_02007808, (s32) &target_021a0a0c);
}

void __sinit_020b7080(void) {
    ConstructStaticArray7x12(&gPalettes);
    RegisterGlobalDestructor(&gPalettes, &ConstructArray7, (s32) &target_021a0a60);
}

void __sinit_020b6fac(void) {
    ClearFieldC00(&gDmaQueue);
}

void __sinit_020b6fc0(void) {
    ConstructWithArg(&gRandom, 0);
}

void __sinit_020b712c(void) {
    DestructLidStateHolder(&gLid);
}

void __sinit_020b7198(void) {
    ConstructScriptSceneState(&gTutorialScript);
    RegisterGlobalDestructor(&gTutorialScript, &DestructBufferObject, (s32) &target_021cc984);
}

void __sinit_020b6f98(void) {
    DoNothing_02002780(&target_020c88a0);
}

void __sinit_020b6fec(void) {
    DestroyAndReturn_02004de0(&gKeyInput);
}

void __sinit_020b7100(void) {
    ClearMessageBanks(&gMessageBank);
    RegisterGlobalDestructor(&gMessageBank, &DestructAndReturnSelf_0200c288, (s32) &target_021a2754);
}

