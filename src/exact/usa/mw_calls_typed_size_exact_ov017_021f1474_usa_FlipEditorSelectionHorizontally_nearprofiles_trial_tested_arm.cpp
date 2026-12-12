/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FlipSelectionBufferHorizontally ov017_021f1474_usa_FlipEditorSelectionHorizontally_v0
#define AllocWithFlags target_02002730
#define Copy32 target_02095540
#define FreeHeapLocked target_0200274c
/* NAMES END */
typedef unsigned char u8;typedef unsigned short u16;extern "C"{u8* AllocWithFlags(int,int);void Copy32(const void*,void*,unsigned),FreeHeapLocked(void*);}

extern "C" void FlipSelectionBufferHorizontally(u8* s){int rounded;u8* tmp;int h;int w;h=*(unsigned short*)(s+0x1de52);w=*(unsigned short*)(s+0x1de50);int y;int x;u8* row;int size=w*h;rounded=((size+3)/4)*4;tmp=AllocWithFlags(size,0);for(y=0;y<h;++y){x=0;row=(s+0x1de54)+y*w;for(;x<w;++x)(tmp+(w*(y+1)-x))[-1]=row[x];}Copy32(tmp,s+0x1de54,rounded);FreeHeapLocked(tmp);}
