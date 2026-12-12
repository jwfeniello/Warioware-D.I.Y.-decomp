/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawBarChart main_020427e8_usa_DrawBarChart
#define GetRecordBarChartValue target_02042d84
#define _s32_div_f target_020b3f68
#define CopyTilesWithDefault target_01ff87cc
/* NAMES END */
typedef unsigned char u8;
extern "C" {unsigned GetRecordBarChartValue(u8*,int,int,int,int,int),_s32_div_f(unsigned,unsigned);
void CopyTilesWithDefault(u8*,int,int);}

extern "C" void DrawBarChart(u8* scene,int a,int b,int c,int d){
int left=3,selected=-1,height=0;u8* marker=*(u8**)(scene+0x2ac);if(marker)selected=marker[0xbc];
for(int i=0;i<12 && (selected==-1 || i<=selected);i++,left+=12){
unsigned value=GetRecordBarChartValue(scene,a,b,c,d,i);if(!value)continue;
if(value>150)value=150;
int h=_s32_div_f(80*value,150);
int top=80-h;int col=left/8,dx=left-col*8,row=top/8;unsigned aMask,bMask;bMask=aMask=0;int dy=top-row*8;if(i==selected)height=h;
for(int bit=7;bit>=0;--bit){aMask=(aMask<<4)+(bit<dx || bit>=dx+7?0:15);bMask=(bMask<<4)+(bit+8<dx+7?15:0);}
unsigned* pair=*(unsigned**)(scene+0x13c)+(row*18+col)*8;
for(int r=row;r<10;r++){unsigned* first=pair+dy;unsigned* second=first+8;for(int y=dy;y<8;y++){*first++|=aMask;*second++|=bMask;}pair+=144;dy=0;}
}
marker=*(u8**)(scene+0x2ac);
if(marker && selected>=0 && selected<12){*(short*)(marker+20)=31+selected*12;*(short*)(marker+22)=109-height;}
CopyTilesWithDefault(scene+0x138,*(int*)(scene+0xd8),0x6000);}