/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEntryAnimation target_02011960
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define DrawObjectSlotIconToCanvas target_0202cce8
#define DrawGlyphWithDefault target_01ff8724
#define DestructImageBuffer target_01ff81fc
#define IsObjectSlotEnabled target_021e9e64
#define GetFirstObjectFrameTiles target_02031504
#define FindObjectSlotIndex target_02030f50
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
typedef unsigned char u8;struct Image{int fields[10];};extern "C"{extern u8 *target_021cb850,target_021cad24[];void ConstructImageBuffer(Image*),InitCanvasSurface(Image*,int,unsigned),FillBufferRange(Image*,int),SetEntryAnimation(u8*,int,int),DrawObjectSlotIconToCanvas(u8*,Image*,int,int),DrawGlyphWithDefault(Image*,int,int),DestructImageBuffer(Image*);int IsObjectSlotEnabled(u8*,int),GetFirstObjectFrameTiles(u8*,int),FindObjectSlotIndex(u8*,int),GetSpriteTileNumber(u8*);}

extern "C" void ov012_021e7318_usa_RefreshCreationSlotPreviews_v0(u8* scene){Image image;ConstructImageBuffer(&image);InitCanvasSurface(&image,4,4);FillBufferRange(&image,0);int i;u8* badge;u8* slot;for(i=0;i<15;i++){if(IsObjectSlotEnabled(scene,i)){slot=scene+0x9a54+(i+1)*368;SetEntryAnimation(slot,1,0);}else{slot=scene+0x9a54+(i+1)*368;SetEntryAnimation(slot,2,0);slot[32]|=128;}badge=scene+0x487c+i*368;SetEntryAnimation(badge,1,0);badge[32]|=128;if(GetFirstObjectFrameTiles((*(&target_021cb850)),i)){SetEntryAnimation(slot,0,0);slot[32]&=~128;SetEntryAnimation(badge,0,0);badge[32]&=~128;u8* data=(*(&target_021cb850));DrawObjectSlotIconToCanvas(data,&image,i,FindObjectSlotIndex(data,i));DrawGlyphWithDefault(&image,24,GetSpriteTileNumber(slot+200)<<7);}}DestructImageBuffer(&image);}
