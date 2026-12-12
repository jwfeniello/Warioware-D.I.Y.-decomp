/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpMenuTransitionDisplay ov004_021e9fa8_usa_SetUpMenuTransitionDisplay
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
#define LoadTwoResources target_0200136c
#define ReleaseWidgetBuffers target_0203b2e8
#define LoadSceneResourceDefault target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define LoadTileResourceAt target_02008fac
#define SetWidgetListVisibility target_020116a4
#define SetControlVisibility target_0200ea20
#define SetUpMenuTransitionPanels target_021e27e0
#define ShowControlWithParams target_02012198
#define GetSpriteShapeSizeIndex target_02007eb0
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define CommitSaveWithWorkerSync target_0202c25c
#define ShowMenuTransitionMessage target_021e4cbc
#define GetSceneRecordProgress target_0202a4b4
/* NAMES END */
typedef unsigned char u8;
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Callback)();
extern "C" {
extern Action target_021eb480[];
extern u8 target_021f0db8[], gPalettes[], target_021f0e5c[],
    target_021f0e84[], gBgLayers[], target_021a2b73, target_021a2b5d,
    gSaveManager[], gSaveManagerHigh[];
void LoadTwoResources(u8 *), ReleaseWidgetBuffers(u8 *),
    LoadSceneResourceDefault(u8 *, u8 *, int), LoadCharacterGraphicsFile(int, u8 *, int, int),
    LoadTileResourceAt(u8 *, int, u8 *), SetWidgetListVisibility(u8 *, int),
    SetControlVisibility(u8 *, int), SetUpMenuTransitionPanels(u8 *, int),
    ShowControlWithParams(u8 *, int, int, int, int), CommitSaveWithWorkerSync(u8 *),
    ShowMenuTransitionMessage(u8 *, int);
int GetSpriteShapeSizeIndex(int), GetSceneRecordProgress(u8 *, int, int);
}

extern "C" void SetUpMenuTransitionDisplay(u8 *s) {
  LoadTwoResources(target_021f0db8);
  ReleaseWidgetBuffers(s + 0x3fa8);
  LoadSceneResourceDefault(gPalettes + 12 * GetSpriteShapeSizeIndex(20), target_021f0e5c,
                  0);
  LoadCharacterGraphicsFile(20, target_021f0e84, 0, 1);
  LoadTileResourceAt(gBgLayers, 0, s + 0x2d18);
  SetWidgetListVisibility(s + 0xfa40, 1);
  SetControlVisibility(s + 0x15830, 0);
  SetUpMenuTransitionPanels(s, target_021a2b73);
  ShowControlWithParams(s + 0x239e0, 1, 16, 1, 1);
  *(Callback *)(s + 0x23a94) = static_cast<Callback>(target_021eb480[121]);
}
