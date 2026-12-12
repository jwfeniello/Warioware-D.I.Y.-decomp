/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateStorageNotificationState ov004_021e419c_usa_SelectMenuStorageMode_v0
#define CountMenuStorageEntries target_0202a29c
#define gSaveManager target_021a2d24
#define HasStorageNotification target_0202a328
#define InitMenuScene target_021dfe7c
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
#define gSaveManagerHigh target_021cad24
#define LoadTwoResources target_0200136c
#define ReleaseWidgetBuffers target_0203b2e8
#define LoadSceneResourceDefault target_02007a58
#define LoadCharacterGraphicsFile target_020088e0
#define LoadTileResourceAt target_02008fac
#define SetWidgetListVisibility target_020116a4
#define SetControlVisibility target_0200ea20
#define SetUpMenuTransitionPanels target_021e27e0
#define ShowControlWithParams target_02012198
#define CommitSaveWithWorkerSync target_0202c25c
#define ShowMenuTransitionMessage target_021e4cbc
#define GetSpriteShapeSizeIndex target_02007eb0
#define GetSceneRecordProgress target_0202a4b4
#define gTouchInput target_020c97d8
#define gEditLock target_021a2c24
#define RequestSceneMode target_02002298
#define LoadSaveRecordToBuffer target_0202be60
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
#define MoveSpriteToObjectPos target_0200f144
#define SetupMenuSlotSprite target_021e5a4c
#define SetMenuSlotHalfword target_0202a434
#define GetSceneSelectionIndex_021ea560 target_021ea560
#define GetSceneSelectionIndex_021ea4b8 target_021ea4b8
#define GetMenuSlotValue target_021e7c00
#define DrawCenteredTextPanel target_021de738
#define DrawCachedSpriteLabel target_021deb3c
#define GetMenuSlotStatePrimary target_0202a4d8
#define GetSaveGroupEntry target_0202a448
#define HideMenuSlotControls target_021e612c
#define ResetMenuSoundState target_02005f8c
/* NAMES END */
typedef unsigned char u8;struct Receiver{u8 base[56];};struct Parent{int entry;};struct Scene:Receiver,Parent{};typedef void(Scene::*Action)();typedef void(Parent::*Callback)();extern "C"{extern Action target_021eb480[];extern u8 target_021f0db8[],gPalettes[],target_021f0e5c[],target_021f0e84[],gBgLayers[],target_021a2b73,target_021a2b5d,gSaveManager[],gSaveManagerHigh[];void LoadTwoResources(u8*),ReleaseWidgetBuffers(u8*),LoadSceneResourceDefault(u8*,u8*,int),LoadCharacterGraphicsFile(int,u8*,int,int),LoadTileResourceAt(u8*,int,u8*),SetWidgetListVisibility(u8*,int),SetControlVisibility(u8*,int),SetUpMenuTransitionPanels(u8*,int),ShowControlWithParams(u8*,int,int,int,int),CommitSaveWithWorkerSync(u8*),ShowMenuTransitionMessage(u8*,int);int GetSpriteShapeSizeIndex(int),GetSceneRecordProgress(u8*,int,int);}
extern "C"{extern u8 gTouchInput[],target_021a5d24[],target_021a4d24[];extern short target_021a2b76;extern int gEditLock;void RequestSceneMode(u8*,int),LoadSaveRecordToBuffer(u8*,u8*,int,int,int),PlaySoundEffect(u8*,int),ActivateButtonAndPlaySound(u8*,u8*,int,int,int),MoveSpriteToObjectPos(u8*,u8*,int,int),SetupMenuSlotSprite(u8*,int,int),SetMenuSlotHalfword(u8*,int,int,int),target_021e4764(u8*,int);short GetSceneSelectionIndex_021ea560(u8*,int),GetSceneSelectionIndex_021ea4b8(u8*,int),GetMenuSlotValue(u8*);}
extern "C"{void DrawCenteredTextPanel(u8*,int,int,int,int,int,int,int,int,int,int,int,int,int),DrawCachedSpriteLabel(u8*,int,u8*,int,int,int);extern const int target_021ea6fc[];}
extern "C"{extern u8 target_021a2b62,target_021a2b5c,target_021a2cd4[],target_020ca010[];int GetMenuSlotStatePrimary(u8*,int,int),GetSaveGroupEntry(u8*,int,int),CountMenuStorageEntries(u8*,int),HasStorageNotification(u8*);void InitMenuScene(u8*),HideMenuSlotControls(u8*,int),ResetMenuSoundState(u8*,int);}

extern "C" void UpdateStorageNotificationState(u8*s){u8*d=gSaveManager;if(CountMenuStorageEntries(d,0)&&target_021a2b5d!=1){*(int*)(s+0x2c38)=1;target_021a2b5d=2;}else if(CountMenuStorageEntries(d,1))*(int*)(s+0x2c38)=3;else if(CountMenuStorageEntries(d,2))*(int*)(s+0x2c38)=4;else if(HasStorageNotification(d)&&target_021a2b5d!=1){*(int*)(s+0x2c38)=5;target_021a2b5d=2;}if(target_021a2b5d!=1){switch(target_021a2b5d){case 8:if(target_021a2b62==2)target_021a2b5d=5;break;}}InitMenuScene(s);target_021a2cd4[28]=0;*(int*)(target_021a2cd4+24)=0;}
