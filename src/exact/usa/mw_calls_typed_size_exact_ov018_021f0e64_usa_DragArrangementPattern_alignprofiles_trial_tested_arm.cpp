#include "src/guided_codegen/usa/prompt_positions.h"
struct W{u8 data[368];};extern "C"{extern MemberCallbackRecord target_0220a244[];extern  short target_0220b5de[];extern const u8 target_0220b5dc[];extern u8 *target_021a2c1c;extern int target_021a2c24;
void target_02039864(u8*),target_02005bb0(void*,int),target_02005ba4(void*,int),target_021f66a4(u8*,int),target_021f6df4(u8*,int,int),target_0200f084(void*,short,short,unsigned short,int);
int target_021f7928(u8*),target_021f7a8c(u8*,int);short target_021f44b0(u8*,int),target_0200eed4(void*),target_0200eeec(void*);}
#define I(o) (*(int*)(s+(o)))
#define src I(0x1c608)
#define dst I(0x1c60c)
#define WIDGET(i) (&((W*)(s+0xe66c))[(i)+25])
#define CB(base,o) (*(MemberCallbackRecord*)((base)+(o)))
extern "C"{extern u8 target_020c97d8[];unsigned short*target_020059b4(void*);int target_021f7a48(u8*),target_021f7940(u8*),target_021f79a0(u8*);void target_02039814(u8*,int),target_0200aa2c(void*,int);}
extern "C"{extern u8 target_021a2b75;extern int target_021a2c0c;void target_02011960(void*,int,int),target_0200ea20(void*,int),target_020346e8(void*,int);}
#define S(o) (*(short*)(s+(o)))
extern "C"{extern int target_021a2bfc;void target_0200ef44(void*,short,short);}

extern "C" void ov018_021f0e64_usa_DragArrangementPattern_v0(u8*s){int out;int x=target_020059b4(target_020c97d8)[0]-I(0x1c618),y=target_020059b4(target_020c97d8)[1]-I(0x1c61c);target_0200f084(WIDGET(target_021a2bfc),x,y,0,4);int found=0,move=1;int cx=target_0200eed4(s+0x12fbc);int cy=target_0200eeec(s+0x12fbc);int xx;for(int i=0;i<target_021a2c1c[6];++i){xx=*(const short*)(target_0220b5dc+i*64+0x642)-10;int yy=target_021f44b0(s,i);target_02011960(&((W*)(s+0xe66c))[i],0,0);if(x>=xx-10&&x<=xx+10&&y>=yy-10&&y<=yy+10){cx=xx;cy=yy;dst=i;found=1;}}if(!found){out=0;int n=((unsigned)target_021a2c1c[6]>>1);int xx=target_0220b5de[(n+24)*32]+10;int yy=target_021f44b0(s,n-1);if(x<xx-10)out=1;if(x>xx+10)out=1;if(y<yy-10)out=1;if(y>yy+10)out=1;if(!out){cx=xx;cy=yy;found=1;dst=((unsigned)target_021a2c1c[6]>>1);}else{out=0;int n=target_021a2c1c[6];int xx=target_0220b5de[(n+24)*32]+10;int yy=target_021f44b0(s,n-1);if(x<xx-10)out=1;if(x>xx+10)out=1;if(y<yy-10)out=1;if(y>yy+10)out=1;if(!out){cx=xx;cy=yy;found=1;dst=target_021a2c1c[6];}}}if(x>4&&x<252&&y>16&&y<152){if(!found)move=0;found=1;}if(!found)dst=-1;if(dst!=-1){if(move){struct BF{u8 a:3;u8 b:1;};if(((BF*)(s+0x12fdc))->b)target_0200f084(s+0x12fbc,cx,cy,8,4);else target_0200ef44(s+0x12fbc,cx,cy);}target_0200ea20(s+0x12fbc,1);}else target_0200ea20(s+0x12fbc,0);for(int i=0;i<target_021a2c1c[6];++i){if(i==target_021a2bfc){u8*w=(u8*)WIDGET(i);*(unsigned short*)(w+0x164)&=~0xc00;w[0xde]=0;}else(s+(i+25)*368)[0xe74a]=3;(s+i*368)[0xe74a]=3;}s[0xc5ba]=2;s[0x1309a]=1;I(0x2244c)=x;I(0x22450)=y;}
