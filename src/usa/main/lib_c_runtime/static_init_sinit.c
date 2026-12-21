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
