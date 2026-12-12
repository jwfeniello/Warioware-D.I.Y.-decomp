/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSceneRecordSelections ov016_021e0464_usa_LoadSceneRecordSelections_v0
#define gSaveManagerHigh target_021cad24
#define SelectFourCharacterLabel target_021e05c4
/* NAMES END */
typedef unsigned char u8;extern "C"{extern u8 gSaveManagerHigh[],target_021a2d5f[],target_021a2d4c[];extern int target_021a2c90;void SelectFourCharacterLabel(u8*,u8*,const u8*);}
struct Rec{u8 pad[0x35];u8 n1[19];u8 n2[19];};
#pragma always_inline on
static inline void CopyName(u8* out,const u8* name){if(((int)name|0)&&out) for(int i=0;i<19;i++)*out++=*name++;}
extern "C" void LoadSceneRecordSelections(u8* s){(*(u8**)(s+0xc6bc))=*(u8**)(gSaveManagerHigh+0xb2c);if((*(u8**)(s+0xc6bc))){
{Rec* r=(Rec*)(*(u8**)(s+0xc6bc));r->n2[18]=0;CopyName(r->n2,target_021a2d5f);}
{Rec* r=(Rec*)(*(u8**)(s+0xc6bc));r->n1[18]=0;CopyName(r->n1,target_021a2d4c);}
{u8* argument1=(*(u8**)(s+0xc6bc))+0xcf;SelectFourCharacterLabel(s,argument1,target_021a2d4c);}(*(int*)(s+0xc6c8))=(*(u8**)(s+0xc6bc))[168];(*(int*)(s+0xc6cc))=(*(u8**)(s+0xc6bc))[166];(*(int*)(s+0xc6d0))=(*(u8**)(s+0xc6bc))[169];(*(int*)(s+0xc6d4))=(*(u8**)(s+0xc6bc))[167];(*(int*)(s+0xc6d8))=(*(u8**)(s+0xc6bc))[232];}(*(int*)(s+0xc6c8))%=8;(*(int*)(s+0xc6d0))%=8;(*(int*)(s+0xc6d4))%=8;if(target_021a2c90==2)(*(int*)(s+0xc6cc))=0;(*(int*)(s+0xc6cc))%=8;}
