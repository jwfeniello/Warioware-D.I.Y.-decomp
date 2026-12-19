/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSceneRecordScreen ov020_021de4e0_usa_ConstructSceneRecordScreen
#define ConstructSpriteB target_02011758
#define ConstructSceneBase_021de8a0 target_021de8a0
#define ConstructDisplayContainerB target_0200feb4
#define ConstructPaletteResource target_02007930
#define ConstructArrayElements target_020b5f70
#define ConstructImageBuffer target_01ff81c4
#define InitSoundHandle target_02005b54
#define ConstructTilemap target_02008c18
#define DestructSprite target_02012898
#define ConstructShelfMedia target_0203d4f4
#define DestructShelfMedia target_0203d6e4
#define ConstructSceneBase target_02035084
#define ConstructMicrogameRuntime_01ff9bc0 target_01ff9bc0
#define ConstructDisplayFade target_02011f90
#define ConstructMicrogameDisplay target_02033220
#define ResetRecordBuffer_021e4de0 target_021e4de0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021e7cbc[];
void ConstructSceneBase(u8 *, u8 *);
void ConstructArrayElements(u8 *, int, int, void (*)(u8 *), void (*)(u8 *));
void ConstructImageBuffer(u8 *), ConstructMicrogameRuntime_01ff9bc0(u8 *), InitSoundHandle(u8 *),
    ConstructPaletteResource(u8 *), ConstructTilemap(u8 *), ConstructDisplayContainerB(u8 *),
    ConstructSpriteB(u8 *), ConstructDisplayFade(u8 *), DestructSprite(u8 *),
    ConstructMicrogameDisplay(u8 *), ConstructShelfMedia(u8 *), DestructShelfMedia(u8 *),
    ConstructSceneBase_021de8a0(u8 *), ResetRecordBuffer_021e4de0(u8 *);
}

extern "C" u8 *ConstructSceneRecordScreen(u8 *s, u8 *vt) {
    ConstructSceneBase(s, vt + 4);
    *(int **)s = *(int **)vt;
    int *t = *(int **)s;
    *(int *)(s + t[-3]) = *(int *)(vt + 28);
    *(u8 **)(s + 56) = target_021e7cbc;
    ConstructImageBuffer(s + 0x2508);
    ConstructImageBuffer(s + 0x2530);
    ConstructImageBuffer(s + 0x2558);
    ConstructImageBuffer(s + 0x2580);
    ConstructPaletteResource(s + 0x25A8);
    ConstructPaletteResource(s + 0x25B4);
    ConstructPaletteResource(s + 0x25C0);
    ConstructPaletteResource(s + 0x25CC);
    ConstructPaletteResource(s + 0x25D8);
    ConstructPaletteResource(s + 0x25E4);
    ConstructTilemap(s + 0x25F0);
    ConstructTilemap(s + 0x2604);
    ConstructTilemap(s + 0x2618);
    ConstructDisplayContainerB(s + 0x262C);
    ConstructDisplayContainerB(s + 0x2704);
    ConstructSpriteB(s + 0x27DC);
    ConstructSpriteB(s + 0x294C);
    ConstructSpriteB(s + 0x2ABC);
    ConstructDisplayContainerB(s + 0x2C2C);
    ConstructArrayElements(s + 0x2D04, 0x28, 0x170, ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(s + 0x6684);
    ConstructArrayElements(s + 0x675C, 3, 0x170, ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(s + 0x6BAC);
    ConstructDisplayContainerB(s + 0x6C84);
    ConstructArrayElements(s + 0x6D5C, 2, 0x170, ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(s + 0x703C);
    ConstructSpriteB(s + 0x7114);
    ConstructSpriteB(s + 0x7284);
    ConstructSpriteB(s + 0x73F4);
    ConstructSpriteB(s + 0x7564);
    ConstructSpriteB(s + 0x76D4);
    ConstructArrayElements(s + 0x7844, 0x30, 0x174, ConstructShelfMedia, DestructShelfMedia);
    ConstructArrayElements(s + 0xBE04, 8, 0x174, ConstructShelfMedia, DestructShelfMedia);
    ConstructSceneBase_021de8a0(s + 0xC9A4);
    ConstructSceneBase_021de8a0(s + 0xCA80);
    ConstructSceneBase_021de8a0(s + 0xCB5C);
    ConstructSceneBase_021de8a0(s + 0xCC38);
    ConstructSceneBase_021de8a0(s + 0xCD14);
    ConstructSceneBase_021de8a0(s + 0xCDF0);
    ConstructSceneBase_021de8a0(s + 0xCECC);
    ConstructSceneBase_021de8a0(s + 0xCFA8);
    ConstructSceneBase_021de8a0(s + 0xD084);
    ConstructSceneBase_021de8a0(s + 0xD160);
    ConstructSceneBase_021de8a0(s + 0xD23C);
    ConstructSceneBase_021de8a0(s + 0xD318);
    ConstructSpriteB(s + 0xD3F4);
    ConstructDisplayFade(s + 0xD564);
    ConstructMicrogameRuntime_01ff9bc0(s + 0xD640);
    ConstructMicrogameDisplay(s + 0x3F824);
    ResetRecordBuffer_021e4de0(s + 0x409AC);
    InitSoundHandle(s + 0x411C0);
    InitSoundHandle(s + 0x411C8);
    InitSoundHandle(s + 0x411D0);
    *(int *)(s + 0x24C8) = 0;
    *(int *)(s + 0x24CC) = 0;
    *(int *)(s + 0x24D0) = 0;
    *(int *)(s + 0x24D4) = 0;
    *(int *)(s + 0x24D8) = 0;
    *(int *)(s + 0x24DC) = 0;
    *(int *)(s + 0x24E0) = 0;
    *(int *)(s + 0x24E4) = 0;
    *(int *)(s + 0x24E8) = 0;
    *(int *)(s + 0x24EC) = 0;
    *(int *)(s + 0x24F0) = 0;
    *(int *)(s + 0x24F4) = 0;
    *(int *)(s + 0x24F8) = 0;
    *(int *)(s + 0x24FC) = 0;
    *(int *)(s + 0x2500) = 0;
    *(int *)(s + 0x2504) = 0;
    *(u8 *)(s + 0x411D8) = 0;
    *(int *)(s + 0x411DC) = 0;
    *(int *)(s + 0x411E0) = 0;
    *(int *)(s + 0x411E4) = 0;
    *(int *)(s + 0x411E8) = 0;
    *(int *)(s + 0x411EC) = 0;
    *(int *)(s + 0x411F0) = 0;
    *(int *)(s + 0x411F4) = 0;
    *(int *)(s + 0x411F8) = 0;
    *(int *)(s + 0x411FC) = 0;
    *(int *)(s + 0x41200) = 0;
    *(int *)(s + 0x41204) = 0;
    *(u8 *)(s + 0x41208) = 0;
    *(int *)(s + 0x4120C) = 0;
    *(int *)(s + 0x41210) = 0;
    *(int *)(s + 0x41214) = 0;
    *(int *)(s + 0x41220) = 0;
    *(int *)(s + 0x41290) = 2;
    return s;
}