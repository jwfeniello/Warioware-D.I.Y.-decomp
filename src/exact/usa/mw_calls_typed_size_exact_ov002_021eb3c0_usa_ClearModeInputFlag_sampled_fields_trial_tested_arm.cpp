/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearModeInputFlag ov002_021eb3c0_usa_ClearModeInputFlag_v0
/* NAMES END */
typedef unsigned char u8;extern "C" unsigned target_020c94f4[];

extern "C" void ClearModeInputFlag(u8* scene){unsigned* p=target_020c94f4;int mode=*(int*)(scene+0x2dc78);switch(mode){case 4096:p[4]&=~1u;return;}if(mode<4096)p[4]&=~8u;}
