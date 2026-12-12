/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define DrawMenuLabels_021f6c60 target_021f6c60
#define LoadEditorModePanelTilemapC target_021f7f14
#define LoadEditorModePanelTilemapB target_021f7e8c
#define DrawRuleIconSlotsTilemap target_021f7dc0
#define DrawEditorOptionCaption target_021fe924
#define ReadSignedRuleBits target_0202d6f8
#define GetAbsoluteX target_0200eed4
#define IsObjectRuleSlotUsed target_02030a34
#define IsSceneEnabled target_02039dbc
#define SetEditorInputMode1 target_022043bc
#define SetControlVisibility target_0200ea20
#define MoveControlToControl target_0200ef78
#define ShowSlidingEditorControl_02203498 target_02203498
#define ShowEditorCursorWidget target_02203568
#define SetAnimationActive target_0200ee2c
#define SeekControlAnimationToEnd target_0200e360
#define LoadEditorBackgrounds target_021f168c
#define ApplySpriteIfEnabled target_02005b84
#define DrawMenuRowMessages_021f6a54 target_021f6a54
#define LoadEditorToolbarTilesTop target_021f72fc
#define LoadEditorRowTilesNext target_021f7370
#define LoadEditorModePanelTilemapA target_021f7d38
#define RefreshObjectSlotEditButtons target_021fab54
#define RefreshObjectAnimationSlotPreviews target_021f8e24
#define ShowSlidingEditorControl_022032e4 target_022032e4
#define RefreshEditorRangeControls target_021fb614
#define PositionEditorList target_02203818
#define DrawEditorPromptBackground target_02038ca0
#define ResetEditorPanelControlVisibility target_021fc9c0
#define LoadEditorFrameTilemap target_021f80b0
#define GetMessageString target_0200c3cc
#define SetEditorControlByIndex target_02206510
#define GetObjectAnimationByte15 target_020310a4
#define ActivateEditorPanel_02203dd0 target_02203dd0
#define DrawObjectAnimationName target_021f1790
#define DrawMenuLabels_021f6f14 target_021f6f14
#define LoadEditorOptionTilemap_021f80f8 target_021f80f8
#define RefreshAnimationFrameControls target_021f9654
#define ActivateEditorPanel_02203ea0 target_02203ea0
#define ActivateEditorPanel_02203d00 target_02203d00
#define RefreshEditorActionFocus target_021ff8c8
#define CountActiveMicrogameObjects target_020313b4
#define DrawMenuLabels_021f6d74 target_021f6d74
#define DrawRuleActionIconSlotsTilemap target_021f7f9c
#define ShowEditorActionChoiceHelp target_021ffb18
/* NAMES END */
typedef unsigned char u8;extern "C"{extern u8* target_021cb850;int ReadRuleBits(u8*,int,int),ClampUnsigned_021e389c(int,int,int),ReadSignedRuleBits(u8*,int,int),GetAbsoluteX(u8*),IsObjectRuleSlotUsed(u8*,int,int),IsSceneEnabled();void SetEditorInputMode1(u8*),SetControlVisibility(u8*,int),MoveControlToControl(u8*,u8*),ShowSlidingEditorControl_02203498(u8*,u8*,int,int),ShowEditorCursorWidget(u8*),SetAnimationActive(u8*,int),SeekControlAnimationToEnd(u8*),LoadEditorBackgrounds(u8*,int),ApplySpriteIfEnabled(u8*,int),DrawMenuRowMessages_021f6a54(u8*),LoadEditorToolbarTilesTop(u8*),LoadEditorRowTilesNext(u8*),LoadEditorModePanelTilemapA(u8*),RefreshObjectSlotEditButtons(u8*),RefreshObjectAnimationSlotPreviews(u8*);}
struct Flags{unsigned char low:7,active:1;};extern "C"{extern u8 target_021cad24[],target_021a2760[];void ShowSlidingEditorControl_022032e4(u8*,u8*,int,int),RefreshEditorRangeControls(u8*),PositionEditorList(u8*),DrawEditorPromptBackground(u8*,u8*,int),ResetEditorPanelControlVisibility(u8*),LoadEditorFrameTilemap(u8*);int GetMessageString(u8*,int),SetEditorControlByIndex(u8*,int,int,int);}
extern "C"{int GetObjectAnimationByte15(u8*,int,int);void ActivateEditorPanel_02203dd0(u8*),DrawObjectAnimationName(u8*,int,int),DrawMenuLabels_021f6f14(u8*),LoadEditorOptionTilemap_021f80f8(u8*),RefreshAnimationFrameControls(u8*);}
struct OptionFlag{unsigned char set:1;};
extern "C"{void ActivateEditorPanel_02203ea0(u8*),ActivateEditorPanel_02203d00(u8*),RefreshEditorActionFocus(u8*);int CountActiveMicrogameObjects(u8*);}
extern "C"{void DrawMenuLabels_021f6d74(u8*,int,int,u8*),DrawRuleActionIconSlotsTilemap(u8*,int,u8*),ShowEditorActionChoiceHelp(u8*,int);}
struct WidgetBits{unsigned char a:3,focus:1,b:3,disabled:1;};
extern "C"{void DrawMenuLabels_021f6c60(u8*,int,int,u8*),LoadEditorModePanelTilemapC(u8*),LoadEditorModePanelTilemapB(u8*),DrawRuleIconSlotsTilemap(u8*,int,u8*),DrawEditorOptionCaption(u8*,int);}

extern "C" void ov019_021fe774_usa_RefreshEditorItemFocus_v0(u8* s){u8 disabled[10];int focus=0;for(int i=0;i<10;i++){u8* b=s+0x16898+i*368;disabled[i]=((WidgetBits*)(b+32))->disabled?1:0;if(((WidgetBits*)(b+32))->focus)focus=i+1;}int msg=-1;switch((*(int*)(s+177968))){case 14:msg=1311050;break;case 27:msg=1311092;break;case 30:msg=1310876;break;case 31:msg=1310947;break;case 49:msg=1310957;break;case 60:msg=1310970;break;case 61:msg=0x140102+8*ClampUnsigned_021e389c(ReadRuleBits(s+0x2b7a0+(*(int*)(s+178156))*12,4,8),0,7);break;case 62:msg=1310892;break;}if(focus){DrawMenuLabels_021f6c60(s,focus,msg,disabled);if(focus==10)LoadEditorModePanelTilemapC(s);else if(focus==8)LoadEditorModePanelTilemapB(s);else DrawRuleIconSlotsTilemap(s,focus,disabled);if(focus!=10)DrawEditorOptionCaption(s,focus);}}
