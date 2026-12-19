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
#define gExceptionTableEnd main_020b6f98_usa_m2c
#define __sinit_020b6fec main_020b6fec_usa_m2c
#define __sinit_020b7100 main_020b7100_usa_m2c
#define __register_global_object target_020b649c
#define gSaveManager target_021a2d24
#define gSound target_020ca010
#define gBgLayers target_021a0ad0
#define gGameApp target_021a2cd4
#define gFontSet target_021a0a18
#define gPalettes target_021a0a6c
#define gTutorialScript target_021cc990
#define gMessageBank target_021a2760
#define ConstructBackupDevice target_02006c98
#define ConstructTouchInput target_02004f60
#define ConstructSaveManager target_0202a788
#define ConstructEmptyObject_021a0ac0 target_0200814c
#define InitSoundManager target_02005bf8
#define ConstructBgLayers target_02009ae8
#define ConstructGameApp target_02027bb8
#define ConstructOamSystem target_0200ac5c
#define ConstructDisplaySettings target_02003b3c
#define ConstructFontSet target_020077e8
#define ConstructPaletteBuffers target_02007da8
#define ClearDmaQueue target_02002890
#define ConstructGlobalRandom target_02002bf0
#define ConstructLid target_020268fc
#define ConstructTutorialScript target_02034964
#define ConstructMainHeap target_02002780
#define ConstructGlobalKeyInput target_02004de0
#define ClearMessageBanks target_0200c25c
#define DestructSaveManager target_0202a7f8
#define DestructSoundSystem target_02006bfc
#define DestructBgLayers target_02009e10
#define DestructGameApp target_020283d8
#define DestructFontSet target_02007808
#define DestructPaletteBuffers target_02008034
#define DestructTutorialScript target_020349dc
#define DestructMessageBanks target_0200c288
#define gBackupDevice target_0219f920
#define gTouchInput target_020c97d8
#define gEmptyObject target_021a0ac0
#define gOamSystem target_021a0b70
#define gScreens target_020c94f4
#define gDmaQueue target_020c88a4
#define gRandom target_01ffe200
#define gLid target_021a2b3c
#define gMainHeap target_020c88a0
#define gKeyInput target_020c975c
#define gSaveManagerDestructorNode target_021a2d18
#define gSoundDestructorNode target_020ca004
#define gBgLayersDestructorNode target_021a0ac4
#define gGameAppDestructorNode target_021a2cc8
#define gFontSetDestructorNode target_021a0a0c
#define gPalettesDestructorNode target_021a0a60
#define gTutorialScriptDestructorNode target_021cc984
#define gMessageBankDestructorNode target_021a2754
/* NAMES END */
/* The constructors of the game's global objects. __call_static_initializers
 * runs them in the order of their addresses, not in the order of this file;
 * the objects with a destructor are registered for the end of the program, with
 * a list entry of 12 bytes each. */

extern void __register_global_object(void *object, void (*destructor)(), void *entry);

extern void ConstructBackupDevice();
extern void ConstructTouchInput();
extern void ConstructSaveManager();
extern void ConstructEmptyObject_021a0ac0();
extern void InitSoundManager();
extern void ConstructBgLayers();
extern void ConstructGameApp();
extern void ConstructOamSystem();
extern void ConstructDisplaySettings();
extern void ConstructFontSet();
extern void ConstructPaletteBuffers();
extern void ClearDmaQueue();
extern void ConstructGlobalRandom();
extern void ConstructLid();
extern void ConstructTutorialScript();
extern void ConstructMainHeap();
extern void ConstructGlobalKeyInput();
extern void ClearMessageBanks();
extern void DestructSaveManager();
extern void DestructSoundSystem();
extern void DestructBgLayers();
extern void DestructGameApp();
extern void DestructFontSet();
extern void DestructPaletteBuffers();
extern void DestructTutorialScript();
extern void DestructMessageBanks();
extern unsigned char gBackupDevice[];
extern unsigned char gTouchInput[];
extern unsigned char gSaveManager[];
extern unsigned char gEmptyObject[];
extern unsigned char gSound[];
extern unsigned char gBgLayers[];
extern unsigned char gGameApp[];
extern unsigned char gOamSystem[];
extern unsigned char gScreens[];
extern unsigned char gFontSet[];
extern unsigned char gPalettes[];
extern unsigned char gDmaQueue[];
extern unsigned char gRandom[];
extern unsigned char gLid[];
extern unsigned char gTutorialScript[];
extern unsigned char gMainHeap[];
extern unsigned char gKeyInput[];
extern unsigned char gMessageBank[];
extern unsigned char gSaveManagerDestructorNode[12];
extern unsigned char gSoundDestructorNode[12];
extern unsigned char gBgLayersDestructorNode[12];
extern unsigned char gGameAppDestructorNode[12];
extern unsigned char gFontSetDestructorNode[12];
extern unsigned char gPalettesDestructorNode[12];
extern unsigned char gTutorialScriptDestructorNode[12];
extern unsigned char gMessageBankDestructorNode[12];

void __sinit_020b7040(void) {
    ConstructBackupDevice(gBackupDevice);
}

void __sinit_020b7000(void) {
    ConstructTouchInput(gTouchInput);
}

void __sinit_020b716c(void) {
    ConstructSaveManager(gSaveManager);
    __register_global_object(gSaveManager, DestructSaveManager, gSaveManagerDestructorNode);
}

void __sinit_020b70ac(void) {
    ConstructEmptyObject_021a0ac0(gEmptyObject);
}

void __sinit_020b7014(void) {
    InitSoundManager(gSound);
    __register_global_object(gSound, DestructSoundSystem, gSoundDestructorNode);
}

void __sinit_020b70c0(void) {
    ConstructBgLayers(gBgLayers);
    __register_global_object(gBgLayers, DestructBgLayers, gBgLayersDestructorNode);
}

void __sinit_020b7140(void) {
    ConstructGameApp(gGameApp);
    __register_global_object(gGameApp, DestructGameApp, gGameAppDestructorNode);
}

void __sinit_020b70ec(void) {
    ConstructOamSystem(gOamSystem);
}

void __sinit_020b6fd8(void) {
    ConstructDisplaySettings(gScreens);
}

void __sinit_020b7054(void) {
    ConstructFontSet(gFontSet);
    __register_global_object(gFontSet, DestructFontSet, gFontSetDestructorNode);
}

void __sinit_020b7080(void) {
    ConstructPaletteBuffers(gPalettes);
    __register_global_object(gPalettes, DestructPaletteBuffers, gPalettesDestructorNode);
}

void __sinit_020b6fac(void) {
    ClearDmaQueue(gDmaQueue);
}

void __sinit_020b6fc0(void) {
    ConstructGlobalRandom(gRandom, 0);
}

void __sinit_020b712c(void) {
    ConstructLid(gLid);
}

void __sinit_020b7198(void) {
    ConstructTutorialScript(gTutorialScript);
    __register_global_object(gTutorialScript, DestructTutorialScript, gTutorialScriptDestructorNode);
}

void gExceptionTableEnd(void) {
    ConstructMainHeap(gMainHeap);
}

void __sinit_020b6fec(void) {
    ConstructGlobalKeyInput(gKeyInput);
}

void __sinit_020b7100(void) {
    ClearMessageBanks(gMessageBank);
    __register_global_object(gMessageBank, DestructMessageBanks, gMessageBankDestructorNode);
}
