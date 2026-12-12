/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshMenuRecordAvailability ov002_021e4874_usa_RefreshMenuRecordAvailability
#define gSaveManager target_021a2d24
#define IsValidArchiveHeader target_0202da58
#define SetAnimationActive target_0200ee2c
#define gNoCallback target_020bfc00
#define UpdateSaveLoad target_0202c054
#define gSaveManagerHigh target_021cad24
#define SetAnimationCallback target_0200ee5c
#define RestartControlAnimation target_0200f274
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
#define gMessageBank target_021a2760
#define GetMenuBadgeIndex target_021ec6dc
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptWindow_0203812c target_0203812c
#define MoveControlToControl target_0200ef78
/* NAMES END */
typedef unsigned char u8;struct Receiver{u8 base[56];};struct Parent{int entry;};struct Scene:Receiver,Parent{};typedef void(Scene::*Action)();typedef void(Parent::*Callback)();extern "C"{extern Action target_021ecd00[];extern Callback gNoCallback;extern u8 gSaveManager[],target_021b5d24[],target_021a5d24[],gSaveManagerHigh[],target_021a2b66,target_020ca010[];extern int target_021a2ca8,target_021a2c98;void target_0202f1a8(u8*,u8*,int,int,u8*),SetAnimationCallback(u8*,int,Callback),RestartControlAnimation(u8*,int),ShowControlWithParams(u8*,int,int,int,int),ResetMenuSoundState(u8*,int);}
extern "C"{extern Action target_021ef7c0[];extern int target_021a2cc4;extern u8 gMessageBank[],target_021a5a97[];int GetMenuBadgeIndex(u8*,int),GetMessageString(u8*,int),IsValidArchiveHeader(u8*);u8 UpdateSaveLoad(u8*,u8*);int IsValidArchiveHeader(u8*);void ActivateButtonAndPlaySound(u8*,u8*,int,int,int),SetSelectionPromptLayout(u8*,int,int,int,int,int,int,int,int,u8*,int,int,int,int,int,int,int),ConfigurePromptWindow_0203812c(u8*,u8*,Callback,Callback,Callback,Callback,Callback),MoveControlToControl(u8*,u8*),SetAnimationActive(u8*,int);}
struct Flags{u8 a:3,loaded:1,refresh:1,b:3;};

extern "C" void RefreshMenuRecordAvailability(u8*s,u8*w){u8*record=gSaveManager+0x3000;((Flags*)(s+0x2dc52))->loaded=UpdateSaveLoad(gSaveManager,record);if(!((Flags*)(s+0x2dc52))->loaded)return;((Flags*)(s+0x2dc52))->refresh=1;*(Callback*)(w+92)=gNoCallback;if(!record||!IsValidArchiveHeader(record)){SetAnimationActive(s+0x10f0c,0);s[0x10f2c]|=128;}else{SetAnimationActive(s+0x10f0c,1);s[0x10f2c]&=~128;}}