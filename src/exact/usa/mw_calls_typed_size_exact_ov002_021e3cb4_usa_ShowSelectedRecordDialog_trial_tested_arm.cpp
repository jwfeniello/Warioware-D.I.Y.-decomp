/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSelectedRecordDialog ov002_021e3cb4_usa_ShowSelectedRecordDialog_v0
#define gNoCallback target_020bfc00
#define GetMenuBadgeIndex target_021ec6dc
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptWindow_0203812c target_0203812c
#define MoveControlToControl target_0200ef78
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define SetAnimationCallback target_0200ee5c
#define RestartControlAnimation target_0200f274
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
#define UpdateSaveLoad target_0202c054
#define IsValidArchiveHeader target_0202da58
#define SetAnimationActive target_0200ee2c
/* NAMES END */
typedef unsigned char u8;struct Bits{u8 a:3;u8 b:1;};struct Receiver{u8 base[56];};struct Parent{int entry;};struct Scene:Receiver,Parent{};typedef void(Scene::*Action)();typedef void(Parent::*Callback)();extern "C"{extern Action target_021ecd00[];extern Callback gNoCallback;extern u8 gSaveManager[],target_021b5d24[],target_021a5d24[],gSaveManagerHigh[],target_021a2b66,target_020ca010[];extern int target_021a2ca8,target_021a2c98;void target_0202f1a8(u8*,u8*,int,int,u8*),SetAnimationCallback(u8*,int,Callback),RestartControlAnimation(u8*,int),ShowControlWithParams(u8*,int,int,int,int),ResetMenuSoundState(u8*,int);}
extern "C"{extern Action target_021ef7c0[];extern int target_021a2cc4;extern u8 gMessageBank[],target_021a5a97[];int GetMenuBadgeIndex(u8*,int),GetMessageString(u8*,int),UpdateSaveLoad(u8*,u8*),IsValidArchiveHeader(u8*);void ActivateButtonAndPlaySound(u8*,u8*,int,int,int),SetSelectionPromptLayout(u8*,int,int,int,int,int,int,int,int,u8*,int,int,int,int,int,int,int),ConfigurePromptWindow_0203812c(u8*,u8*,Callback,Callback,Callback,Callback),MoveControlToControl(u8*,u8*),SetAnimationActive(u8*,int);}

extern "C" void ShowSelectedRecordDialog(u8*s,u8*w){if(target_021a2cc4>=0&&target_021a2cc4<22&&((*(Bits*)(s+0x2dc53)).b)){int ok=GetMenuBadgeIndex(s,target_021a2cc4)!=-1;if(ok){ActivateButtonAndPlaySound(s,w,0,1,0);SetSelectionPromptLayout(s,6,4,20,13,9,7,14,6,s+0x2728,GetMessageString(gMessageBank,0x50060),0x300,0,1,2,11,12);ConfigurePromptWindow_0203812c(s,s+0xf544,static_cast<Callback>(target_021ef7c0[91]),gNoCallback,gNoCallback,gNoCallback);u8 id=target_021a5a97[GetMenuBadgeIndex(s,target_021a2cc4)];s[0xfe08]=id;MoveControlToControl(s+0xfd4c,s+0xf61c+id*368);}}}
