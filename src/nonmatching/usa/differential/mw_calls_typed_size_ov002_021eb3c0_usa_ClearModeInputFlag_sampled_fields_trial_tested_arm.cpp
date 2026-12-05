typedef unsigned char u8;extern "C" unsigned target_020c94f4[];

extern "C" void ov002_021eb3c0_usa_ClearModeInputFlag_v0(u8* scene){int mode=*(volatile int*)(scene+0x2dc78);if(mode==4096)target_020c94f4[4]&=~1u;else if(mode<4096)target_020c94f4[4]&=~8u;}
