/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshRuleFrameIcons ov015_021e13f8_usa_RefreshRuleFrameIcons_v0
#define SetControlVisibility target_0200ea20
#define SetSpritePosition_021dedc4 target_021dedc4
#define GetRuleFrameEntry target_021e1a2c
#define GetRuleFrameSizeCategory target_021e19c0
#define SetSpriteAnimationIndex target_0200aa2c
#define gSaveManagerHigh target_021cad24
#define IsSceneRecordSlotFree target_02030b08
#define RenderRuleFramePreview target_021e15c8
#define CopyObjectFrameTiles target_0202fd88
#define MarkRuleFrameSelected target_020307e8
#define DrawRuleBackgroundPreview target_021e1088
#define UpdateRuleFrameControlVisibility target_021e1954
#define RenderRulePreviewLayers target_021e1860
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8;struct Widget{u8 pad[200],image[156];unsigned short low:10,priority:2,high:4;u8 tail[10];};struct Frame{int object,animation,frame;short x,y,w,h,px,py;};extern "C"{extern u8 gSaveManagerHigh[];extern int target_020c0b68;Frame* GetRuleFrameEntry(u8*,int);int GetRuleFrameSizeCategory(u8*,int),IsSceneRecordSlotFree(u8*,int);void SetControlVisibility(Widget*,int),SetSpriteAnimationIndex(u8*,short),SetSpritePosition_021dedc4(Widget*,short,short),RenderRuleFramePreview(u8*,u8*,Frame*),CopyObjectFrameTiles(u8*,u8*,int,int,int),MarkRuleFrameSelected(u8*,int),target_021e13f8(u8*),DrawRuleBackgroundPreview(u8*),UpdateRuleFrameControlVisibility(u8*),RenderRulePreviewLayers(u8*,int),PlaySoundEffect(u8*,int);}

extern "C" void RefreshRuleFrameIcons(u8*s){
#define icons ((Widget*)(s+0x13efc))
for(int i=0;i<5;i++){
if(!GetRuleFrameEntry(s,i)){SetControlVisibility(&icons[i+1],0);SetControlVisibility(&icons[i+6],0);SetControlVisibility(&icons[i+11],0);}
else{
Widget*a=&icons[i+1];Widget*b;Widget*c;SetControlVisibility(a,1);
SetControlVisibility(&icons[i+6],1);
SetSpriteAnimationIndex(a->image,GetRuleFrameSizeCategory(s,i)+57);
bool visible=!IsSceneRecordSlotFree(*(u8**)(gSaveManagerHigh+0xb2c),i);
if(visible)SetControlVisibility(&icons[i+11],1);else SetControlVisibility(&icons[i+11],0);
c=&icons[i+11];
int style;switch(GetRuleFrameSizeCategory(s,i)){case 2:style=1;break;default:case 0:case 1:case 3:case 4:case 5:case 6:case 7:case 8:style=0;break;}
SetSpriteAnimationIndex(c->image,style+66);
Frame*f=GetRuleFrameEntry(s,i);
b=&icons[i+6];SetSpritePosition_021dedc4(a,f->px,f->py);SetSpritePosition_021dedc4(b,f->px,f->py);SetSpritePosition_021dedc4(c,f->px,f->py);
b->priority=1;RenderRuleFramePreview(s,b->image,f);}}}
