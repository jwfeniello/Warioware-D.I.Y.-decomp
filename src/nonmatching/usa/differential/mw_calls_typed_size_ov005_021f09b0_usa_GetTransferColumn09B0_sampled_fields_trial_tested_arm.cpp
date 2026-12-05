typedef unsigned char u8; extern "C" u8* target_021a2b90;struct ColumnLayout{u8 prefix[272];u8 column[1];};

extern "C" u8* ov005_021f09b0_usa_GetTransferColumn09B0_v0(void*,int i){u8* s=target_021a2b90;int width=(unsigned)((ColumnLayout*)0)->column;int count=*(volatile int*)(s+5576);u8* result=(s+7768)+(width*count+i*4);if((unsigned)result&3)result+=(4-(unsigned)result)&3;return result;}
