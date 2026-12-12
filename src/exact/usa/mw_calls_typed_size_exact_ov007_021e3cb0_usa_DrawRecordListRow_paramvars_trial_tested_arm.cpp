/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRecordListRow ov007_021e3cb0_usa_DrawRecordListRow_v0
#define SetControlVisibility target_0200ea20
#define DrawGlyphWithDefault target_01ff8724
#define GetSpriteTileNumber target_0200aa84
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawSpriteText_0203753c target_0203753c
#define NNS_G2dCharCanvasInitForOBJ1D target_0208b0c4
#define SetRect_0203734c target_0203734c
#define DrawOrientedText target_020175e4
#define SetEntryAnimation target_02011960
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define FormatRecordLabelText target_02042e48
#define DestructImageBuffer target_01ff81fc
/* NAMES END */
typedef unsigned char u8;typedef void (*Clear)(u8*,int);extern "C"{extern u8 target_021a0a38[],target_021a0a30[];void DrawSpriteText_0203753c(u8*,u8*),NNS_G2dCharCanvasInitForOBJ1D(u8*,u8*,int,int,int),SetRect_0203734c(u8*,u8*,u8*,int,int),DrawOrientedText(u8*,int,int,int,int,u8*),SetSpriteAnimationIndex(u8*,short),SetControlVisibility(u8*,int),SetEntryAnimation(u8*,int,int),ConstructImageBuffer(u8*),InitCanvasSurface(u8*,int,int),FormatRecordLabelText(u8*,u8*,int),DrawGlyphWithDefault(u8*,int,int),DestructImageBuffer(u8*);int GetSpriteTileNumber(u8*);}

extern "C" void DrawRecordListRow(u8* s,int row){int item=*(int*)((s+row*4)+0x11944);if(item>=*(int*)(s+0x11384)||item<0){SetControlVisibility(s+0x51fc+(row)*0x170,0);SetControlVisibility(s+0x51fc+(2*row+6)*0x170,0);SetControlVisibility(s+0x51fc+(2*row+7)*0x170,0);SetControlVisibility(s+0x51fc+(row+18)*0x170,0);SetControlVisibility(s+0x51fc+(row+24)*0x170,0);SetControlVisibility(s+0x51fc+(row+30)*0x170,0);return;}u8* pair=s+item*8;int bank=*(int*)(pair+0x11388);int slot=*(int*)(pair+0x1138c);u8* type=s+bank*12;short frame;if(*(int*)(type+0xf360)==1)frame=*(int*)(type+0xf364)+113;else frame=*(int*)(type+0xf364)+108;u8* icon=s+0x51fc+(row)*0x170;SetSpriteAnimationIndex(icon+0xc8,frame);SetControlVisibility(icon,1);int number=slot+1;int dr=2*row;u8* digit=s+0x51fc+(dr+7)*0x170;SetControlVisibility(digit,1);if(number>9)SetControlVisibility(s+0x51fc+(dr+6)*0x170,1);else SetControlVisibility(s+0x51fc+(dr+6)*0x170,0);SetSpriteAnimationIndex(digit+0xc8,(short)(118+number%10));int rec=(bank*18+slot)*40;u8* cell0=s+0x51fc+(row+18)*0x170;int tile0=GetSpriteTileNumber(cell0+0xc8);DrawGlyphWithDefault(s+73656+rec,24,tile0*128);slot=(int)(s+0x51fc+(row+24)*0x170);int tile1=GetSpriteTileNumber((u8*)slot+0xc8);DrawGlyphWithDefault(s+80856+rec,24,tile1*128);u8* cell2=s+0x51fc+(row+30)*0x170;row=GetSpriteTileNumber(cell2+0xc8);DrawGlyphWithDefault(s+88056+rec,24,row*128);SetControlVisibility(cell0,1);SetControlVisibility((u8*)slot,1);SetControlVisibility(cell2,1);}
