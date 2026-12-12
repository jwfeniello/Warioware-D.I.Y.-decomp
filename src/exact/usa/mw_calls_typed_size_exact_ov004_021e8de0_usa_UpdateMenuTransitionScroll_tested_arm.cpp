/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMenuTransitionScroll ov004_021e8de0_usa_UpdateMenuTransitionScroll
#define StartWidgetMotionDefault target_0200d75c
#define GetAbsoluteX target_0200eed4
#define GetSceneSelectionIndex_021ea560 target_021ea560
#define gScreens target_020c94f4
#define SetControlPositionAndRefresh target_0200ef44
#define DrawMenuRecordThumbnail target_021e4a68
#define DrawMenuTransitionPanelLabel target_021e54b8
#define UpdateAnimationTimer target_0200d814
#define GetAbsoluteY target_0200eeec
#define gPalettes target_021a0a6c
#define gBgLayers target_021a0ad0
#define gSaveManager target_021a2d24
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
#define GetSceneSelectionIndex_021ea4b8 target_021ea4b8
#define GetMenuSlotValue target_021e7c00
/* NAMES END */
typedef unsigned char u8;struct Receiver{u8 base[56];};struct Parent{int entry;};struct Scene:Receiver,Parent{};typedef void(Scene::*Action)();typedef void(Parent::*Callback)();extern "C"{extern Action target_021eb480[];extern u8 target_021f0db8[],gPalettes[],target_021f0e5c[],target_021f0e84[],gBgLayers[],target_021a2b73,target_021a2b5d,gSaveManager[],gSaveManagerHigh[];void LoadTwoResources(u8*),ReleaseWidgetBuffers(u8*),LoadSceneResourceDefault(u8*,u8*,int),LoadCharacterGraphicsFile(int,u8*,int,int),LoadTileResourceAt(u8*,int,u8*),SetWidgetListVisibility(u8*,int),SetControlVisibility(u8*,int),SetUpMenuTransitionPanels(u8*,int),ShowControlWithParams(u8*,int,int,int,int),CommitSaveWithWorkerSync(u8*),ShowMenuTransitionMessage(u8*,int);int GetSpriteShapeSizeIndex(int),GetSceneRecordProgress(u8*,int,int);}
extern "C"{extern u8 gTouchInput[],target_021a5d24[],target_021a4d24[];extern short target_021a2b76;extern int gEditLock;void RequestSceneMode(u8*,int),LoadSaveRecordToBuffer(u8*,u8*,int,int,int),PlaySoundEffect(u8*,int),ActivateButtonAndPlaySound(u8*,u8*,int,int,int),MoveSpriteToObjectPos(u8*,u8*,int,int),SetupMenuSlotSprite(u8*,int,int),SetMenuSlotHalfword(u8*,int,int,int),target_021e4764(u8*,int);short GetSceneSelectionIndex_021ea560(u8*,int),GetSceneSelectionIndex_021ea4b8(u8*,int),GetMenuSlotValue(u8*);}
extern "C"{extern u8 target_021a2b71;extern int gScreens[];void SetControlPositionAndRefresh(u8*,short,short),DrawMenuRecordThumbnail(u8*,int),DrawMenuTransitionPanelLabel(u8*,int),UpdateAnimationTimer(u8*),StartWidgetMotionDefault(u8*,int,int,int,int,int);short GetAbsoluteX(u8*),GetAbsoluteY(u8*);}

extern "C" void UpdateMenuTransitionScroll(u8*s,u8*w){int*g;u8 mode;u8 state=s[0x2b70];mode=target_021a2b5d;g=gScreens;switch(state){case 0:break;case 1:SetControlPositionAndRefresh(s+0x23b84,260,28);switch(mode){case 1:DrawMenuRecordThumbnail(s,GetSceneSelectionIndex_021ea560(s,mode));break;case 3:DrawMenuTransitionPanelLabel(s,target_021a2b71);break;}s[0x2b70]=0;UpdateAnimationTimer(s+0x23ba8);StartWidgetMotionDefault(s+0x23ba8,0,-1,0,0,4);StartWidgetMotionDefault(s+0x23ba8,12,-1,-256,0,0);break;}g[121]=-GetAbsoluteX(w);g[122]=-GetAbsoluteY(w);short x=GetAbsoluteX(w);if(x<0)x=0;if(x>255)x=255;g[127]=x;g[128]=28;g[129]=0;switch(mode){case 3:case 4:g[130]=132;break;case 1:g[130]=164;break;}}
