typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;
struct Dma {volatile unsigned source,destination,control;};
#define CARD_CONTROL (*(volatile u32*)0x040001a4)
#define CARD_DATA (*(volatile u32*)0x04100010)
extern "C" int target_02002c8c(u32,u32);
static inline void WaitForTransfer(){while(CARD_CONTROL&0x80000000u){}}


extern "C" int main_02002efc_usa_WriteCardPages(unsigned address,const u32* src,int channel,unsigned flags){if(channel==-1){for(u16 page=0;page<4;++page){if(!target_02002c8c(0x81000000|((address>>8)&0xfffff8),0))return 0;CARD_CONTROL=flags|0xe1000004;for(u16 i=0;i<128;++i){while(!(CARD_CONTROL&0x800000)){}CARD_DATA=*src++;}while(CARD_CONTROL&0x80000000u){}}}else{Dma* dma=(Dma*)0x040000b0+channel;for(u16 page=0;page<4;++page){dma->control=0;((Dma*)0x040000b0+channel)->source=(unsigned)(src+page*128);dma->destination=0x04100010;dma->control=0xae400001;if(!target_02002c8c(0x81000000|((address>>8)&0xfffff8),0))return 0;CARD_CONTROL=flags|0xe1000004;while(CARD_CONTROL&0x80000000u){}}dma->control=0;}return 1;}