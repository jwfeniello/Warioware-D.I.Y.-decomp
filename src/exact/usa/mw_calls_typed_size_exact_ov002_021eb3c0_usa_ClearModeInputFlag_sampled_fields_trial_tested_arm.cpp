typedef unsigned char u8;extern "C" unsigned target_020c94f4[];

extern "C" void ov002_021eb3c0_usa_ClearModeInputFlag_v0(u8* scene){unsigned* p=target_020c94f4;int mode=*(int*)(scene+0x2dc78);switch(mode){case 4096:p[4]&=~1u;return;}if(mode<4096)p[4]&=~8u;}
