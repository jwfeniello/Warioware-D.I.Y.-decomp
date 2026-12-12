/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CycleObjectAnimationPreview ov012_021e690c_usa_CycleObjectAnimationPreview_v0
#define SetSpriteAnimationIndex target_0200aa2c
#define gSaveManagerHigh target_021cad24
#define DynamicCast target_020b6384
#define GetObjectFrameTiles_02031498 target_02031498
#define GetObjectArtFrameCount target_02031458
#define GetSpriteTileNumber target_0200aa84
#define WritePackedTileRegion target_01ff8bc4
#define UploadSpriteTilesToVram target_020087c8
/* NAMES END */
typedef unsigned char u8;struct Canvas{int header;u8*pixels;int bytes;u8 rest[28];};struct Widget{u8 prefix[200],image[168];};extern "C"{extern u8 gSaveManagerHigh[],target_020c0544[],target_020c0588[];extern int target_021a2c98;u8*DynamicCast(u8*,u8*,u8*,int),*GetObjectFrameTiles_02031498(u8*,int,int,int);int GetObjectArtFrameCount(u8*,int,int),GetSpriteTileNumber(u8*);void WritePackedTileRegion(Canvas*,u8*),UploadSpriteTilesToVram(int,u8*,int,int,int),SetSpriteAnimationIndex(u8*,short);}

extern "C" void CycleObjectAnimationPreview(u8*s,u8*b){u8* control=b;if(control)control=DynamicCast(control,target_020c0544,target_020c0588,-1);if(!control)return;u8**owner=(u8**)(gSaveManagerHigh+0xb2c);int count=GetObjectArtFrameCount(*owner,target_021a2c98,b[188]);if(!count)return;
if(count==1)((int*)(s+0x1e804))[b[188]]=0;else{int*frames=(int*)(s+0x1e804);frames[b[188]]++;int idx=b[188];while(frames[idx]>count-1)frames[idx]-=count;while(frames[idx]<0)frames[idx]+=count;}
int slot=b[188];int current=((int*)(s+0x1e804))[slot];WritePackedTileRegion(&((Canvas*)(s+0x24d8))[slot],GetObjectFrameTiles_02031498(*owner,target_021a2c98,slot,current));int shift=((unsigned short)GetSpriteTileNumber(((Widget*)(s+0xed44))[b[188]].image))<<7;Canvas*c=&((Canvas*)(s+0x24d8))[b[188]];UploadSpriteTilesToVram(40,c->pixels,shift,c->bytes,0);for(int i=0;i<4;i++){SetSpriteAnimationIndex(((Widget(*)[4])(s+0xf304))[b[188]][i].image,i<count?i+222:i+230);}SetSpriteAnimationIndex(((Widget(*)[4])(s+0xf304))[b[188]][current].image,current+226);}
