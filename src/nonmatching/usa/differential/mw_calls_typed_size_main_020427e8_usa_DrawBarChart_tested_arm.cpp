typedef unsigned char u8;
extern "C" {unsigned target_02042d84(u8*,int,int,int,int,int),target_020b3f68(unsigned,unsigned);
void target_01ff87cc(u8*,int,int);}

extern "C" void main_020427e8_usa_DrawBarChart(u8* scene,int a,int b,int c,int d){
int left=3,selected=-1,height=0;u8* marker=*(u8**)(scene+0x2ac);if(marker)selected=marker[0xbc];
for(int i=0;i<12 && (selected==-1 || i<=selected);i++,left+=12){
unsigned value=target_02042d84(scene,a,b,c,d,i);if(!value)continue;
if(value>150)value=150;
int h=target_020b3f68(80*value,150);
int top=80-h;int col=left/8,dx=left-col*8,row=top/8,dy=top-row*8;
if(i==selected)height=h;unsigned aMask=0,bMask=0;
for(int bit=7;bit>=0;--bit){aMask=(aMask<<4)+(bit>=dx && bit<dx+7?15:0);bMask=(bMask<<4)+(bit+8<dx+7?15:0);}
unsigned* pair=*(unsigned**)(scene+0x13c)+(row*18+col)*8;
for(;row<10;row++){unsigned* first=pair+dy;unsigned* second=first+8;for(;dy<8;dy++){*first++|=aMask;*second++|=bMask;}pair+=144;dy=0;}
}
marker=*(u8**)(scene+0x2ac);
if(marker && selected>=0 && selected<12){*(short*)(marker+20)=31+selected*12;*(short*)(marker+22)=109-height;}
target_01ff87cc(scene+0x138,*(int*)(scene+0xd8),0x6000);}