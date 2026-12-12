/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadCardSector main_02002cf0_usa_ReadCardSector
#define WriteCardCommand target_02002c8c
/* NAMES END */
typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
struct Dma {volatile unsigned source,destination,control;};
#define CARD_CONTROL (*(volatile u32*)0x040001a4)
#define CARD_DATA (*(volatile u32*)0x04100010)
extern "C" int WriteCardCommand(u32,u32);
#pragma always_inline on
static inline void ReadBytes(u8* dst){for(int i=0;i<128;++i){while(!(CARD_CONTROL&0x800000)){}u32 word=CARD_DATA;dst[0]=word;dst[1]=word>>8;dst[2]=word>>16;dst[3]=word>>24;dst+=4;}}
static inline void ReadHalves(u16* dst){for(int i=0;i<128;++i){while(!(CARD_CONTROL&0x800000)){}u32 word=CARD_DATA;*dst++=word;*dst++=word>>16;}}
static inline void ReadWords(u32* dst){for(int i=0;i<128;++i){while(!(CARD_CONTROL&0x800000)){}*dst++=CARD_DATA;}}

extern "C" int ReadCardSector(unsigned address,u8* dst,int channel,unsigned flags){
  u32 sector=address>>9;
  if(channel==-1){
    if(!WriteCardCommand(sector<<1 | 0xb7000000,0))return 0;
    CARD_CONTROL=flags|0xa1000000;
    if((unsigned)dst&1) ReadBytes(dst);
    else if((unsigned)dst&2) ReadHalves((u16*)dst);
    else ReadWords((u32*)dst);
    while(CARD_CONTROL&0x80000000u){}
  }else{
    Dma* dma=(Dma*)0x040000b0+channel;
    dma->control=0;dma->source=0x04100010;dma->destination=(unsigned)dst;dma->control=0xaf000001;
    if(!WriteCardCommand(sector<<1 | 0xb7000000,0))return 0;
    CARD_CONTROL=flags|0xa1800000;
    while(CARD_CONTROL&0x80000000u){}
    dma->control=0;
  }
  return 1;
}



