typedef unsigned char u8;typedef unsigned short u16;extern "C"{u8* target_02002730(int,int);void target_02095540(const void*,void*,unsigned),target_0200274c(void*);}

extern "C" void ov017_021f1474_usa_FlipEditorSelectionHorizontally_v0(u8* s){int rounded;u8* tmp;int h;int w;h=*(unsigned short*)(s+0x1de52);w=*(unsigned short*)(s+0x1de50);int y;int x;u8* row;int size=w*h;rounded=((size+3)/4)*4;tmp=target_02002730(size,0);for(y=0;y<h;++y){x=0;row=(s+0x1de54)+y*w;for(;x<w;++x)(tmp+(w*(y+1)-x))[-1]=row[x];}target_02095540(tmp,s+0x1de54,rounded);target_0200274c(tmp);}
