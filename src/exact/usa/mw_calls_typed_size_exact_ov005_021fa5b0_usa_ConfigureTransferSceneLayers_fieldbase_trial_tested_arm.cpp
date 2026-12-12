/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfigureTransferSceneLayers ov005_021fa5b0_usa_ConfigureTransferSceneLayers_v0
#define gBgLayers target_021a0ad0
#define gScreens target_020c94f4
#define FillTilemapRange target_02008e20
#define SetControlVisibility target_0200ea20
#define CopyTransferEntryData target_021fa554
/* NAMES END */
typedef unsigned char u8;extern "C"{extern u8 gScreens[],gBgLayers[];void FillTilemapRange(u8*,int),SetControlVisibility(u8*,int),CopyTransferEntryData(u8*,int,u8*);}

struct W{u8 b[0x170];};
extern "C" void ConfigureTransferSceneLayers(u8*s,int mode){
u8*g=gScreens;u8*layers=gBgLayers;u8*maps[8];u8 enabled[8],keep[8];
int previous=*(int*)(s+0x28d14);int mask=0;
for(int i=0;i<8;++i){maps[i]=0;enabled[i]=0;keep[i]=0;}
*(int*)(g+0x148)=1;*(int*)(g+0x158)=1;*(int*)(g+0x170)=3;*(int*)(g+0x188)=4;
(*(int*)(s+0x28d1c))++;
*(int*)(s+0x28d14)=mode;
switch(mode){
case 0:maps[4]=s+0x2887c;maps[7]=s+0x28890;mask=13;break;
case 1:maps[4]=s+0x2887c;keep[5]=1;mask=7;if(previous!=*(int*)(s+0x28d14))FillTilemapRange(layers+100,0);*(int*)(g+0x158)=6;break;
case 2:maps[4]=s+0x288a4;maps[7]=s+0x288b8;mask=9;break;}
SetControlVisibility((u8*)((W*)(s+0x3dc+0x2400)+3),0);
*(int*)(g+0x138)=mask|16;
if(mask&1)enabled[4]=1;if(mask&2)enabled[5]=1;if(mask&4)enabled[6]=1;if(mask&8)enabled[7]=1;
for(int i=4;i<8;++i){if(maps[i])CopyTransferEntryData(s,i,maps[i]);gBgLayers[i*20+16]=enabled[i];s[i+0x28d24]=enabled[i]&&keep[i];}}
