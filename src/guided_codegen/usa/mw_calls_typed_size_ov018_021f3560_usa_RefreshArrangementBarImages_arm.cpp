/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshArrangementBarImages ov018_021f3560_usa_RefreshArrangementBarImages
#define SetSpriteAnimationIndex target_0200aa2c
#define SelectSoundPanelLayout target_021f75bc
#define GetArrangementBarX target_021f44b0
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define DrawGlyphToImageBuffer target_02039a64
#define IsArrangementMode5 target_021f7928
#define IsArrangementModeAtMost2 target_021f79a0
#define SetControlVisibility target_0200ea20
#define SetArrangementStripSpritePosition target_021f4464
/* NAMES END */
typedef unsigned char u8; struct W{u8 pre[200],image[168];}; extern "C" {extern u8 *target_021a2c1c,target_0220b5dc[]; int IsArrangementMode5(u8*),IsArrangementModeAtMost2(u8*); short GetArrangementBarX(u8*,int); void SetControlVisibility(void*,int),SetArrangementStripSpritePosition(u8*,int,short,short),SetSpriteAnimationIndex(void*,short),MoveWidgetToAbsolutePositionAlt(void*,short,short,int,int),SelectSoundPanelLayout(u8*,int);int DrawGlyphToImageBuffer(u8*,u8*,void*,int);}
struct Row{short x;char pad[62];};extern "C" const short target_0220b5de[];

extern "C" void RefreshArrangementBarImages(u8*s){for(int i=target_021a2c1c[6]-1;i>=0;--i){W*w=&((W*)(s+0xe66c))[i+25];SetSpriteAnimationIndex(w->image,(short)(i+0x153));if(!DrawGlyphToImageBuffer(s,(target_021a2c1c+7)+i*276,w->image,1))SetSpriteAnimationIndex(w->image,0x14f);}int end=target_021a2c1c[2];if(end){short x=target_0220b5de[(end+24)*32]+8;short y=GetArrangementBarX(s,end-1);MoveWidgetToAbsolutePositionAlt(s+0x108ec,x,y-9,0,4);if(*(int*)(s+0x1c5cc)!=1)SelectSoundPanelLayout(s,1);}else if(*(int*)(s+0x1c5cc)!=1)SelectSoundPanelLayout(s,0);}
