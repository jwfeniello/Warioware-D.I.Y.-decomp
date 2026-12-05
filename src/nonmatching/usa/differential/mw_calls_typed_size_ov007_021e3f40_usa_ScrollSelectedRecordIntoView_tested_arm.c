typedef _Bool bool;
#define false 0
#define true 1
typedef struct Callback Callback;
typedef unsigned char u8;extern u8 target_020c97d8[];unsigned short*target_020059b4(void*);void target_02005ba4(void*,int);
struct Callback{int fn,adjust;};extern Callback target_020bfc00;void target_02011960(void*,int,int),target_02005bb0(void*,int);

void ov007_021e3f40_usa_ScrollSelectedRecordIntoView(u8*s){int first=*(int*)(s+0x11940);int row=((int*)(s+0x11c44))[*(int*)(s+0x11c40)];if(row>=first&&row<=first+4)return;for(int i=0;i<9;i++){u8*base=s+i*368;*(Callback*)(base+0x9a50)=target_020bfc00;*(Callback*)(base+0x9a38)=target_020bfc00;target_02011960(s+0x99dc+i*368,0,0);}*(int*)(s+0x11964)=0;if(!s[0x19038]){target_02005bb0(s+0xf350,1);s[0x19038]=1;}*(Callback*)(s+0xa740)=target_020bfc00;*(Callback*)(s+0xa728)=target_020bfc00;target_02011960(s+0xa6cc,0,0);*(Callback*)(s+0xa8b0)=target_020bfc00;*(Callback*)(s+0xa898)=target_020bfc00;target_02011960(s+0xa83c,0,0);*(int*)(s+0x11930)=row<*(int*)(s+0x11940)?row*16:(row-4)*16;*(int*)(s+0x1193c)=8;*(int*)(s+0x11934)=*(int*)(s+0x1192c);}