/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTransferScreenAssets ov005_021ef884_usa_LoadTransferScreenAssets
#define LoadTwoResources target_0200136c
#define LoadSceneResourceDefault target_02007a58
#define LoadSceneCharResource target_0200aff0
#define GetSpriteShapeSizeIndex target_02007eb0
#define gPalettes target_021a0a6c
#define LoadCharacterGraphicsFile target_020088e0
#define LoadTransferColumnTiles target_021f0bf0
#define ConfigureTransferPrompt target_021fff34
#define StartTransferPromptAction target_021fc26c
#define ShowTransferMenuPrompt target_021fcb2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define PlaySoundEffect target_02005ba4
#define RequestTransferChannelItem target_021ff748
#define QueueTransferChannelRequest target_021ff5e0
#define SelectTransferDialogSprites target_021fc8ec
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
extern "C"{extern MemberCallbackRecord target_02204fa0[],target_02205fa0[],target_02205e38;void ConfigureTransferPrompt(u8*,int,int,MemberCallbackRecord),StartTransferPromptAction(u8*,MemberCallbackRecord),ShowTransferMenuPrompt(u8*,int,u8*,u8*),ConfigurePromptWindow_020386ec(u8*,u8*,MemberCallbackRecord),PlaySoundEffect(u8*,int),RequestTransferChannelItem(u8*,u8),QueueTransferChannelRequest(u8*,int,u8*,int);u8* SelectTransferDialogSprites(u8*,int);}
extern "C"{extern u8 gPalettes[], target_022082b4[],target_022082f0[],target_02208474[],target_02208310[],target_02208484[],target_022082d0[],target_02208494[],target_02208354[],target_022084a4[],target_022084b8[];void LoadTwoResources(u8*),LoadSceneResourceDefault(u8*,u8*,int),LoadCharacterGraphicsFile(int,u8*,int,int),LoadSceneCharResource(int,u8*,int,int),LoadTransferColumnTiles(u8*);int GetSpriteShapeSizeIndex(int);}

extern "C" void LoadTransferScreenAssets(u8* s,int show,int reset){u8* table;LoadTwoResources(target_022082b4);int entering=0;if(show&&reset)entering=1;int hide=!show;int leaving=0;if(hide){if(!reset)leaving=1;}s[0x25f5]=!leaving;table=gPalettes;u8* path=(!show)?target_022082f0:target_02208474;LoadSceneResourceDefault(table+GetSpriteShapeSizeIndex(20)*12,path,0);if(entering||leaving)LoadCharacterGraphicsFile(20,leaving?target_02208310:target_02208484,0,1);path=(!show)?target_022082d0:target_02208494;LoadSceneResourceDefault(table+GetSpriteShapeSizeIndex(24)*12,path,0);if(entering||leaving)LoadSceneCharResource(16,leaving?target_02208354:target_022084a4,0,1);if(show)LoadSceneCharResource(16,target_022084b8,0xe280,0);if(show)LoadTransferColumnTiles(s);LoadTwoResources(target_022082b4);}