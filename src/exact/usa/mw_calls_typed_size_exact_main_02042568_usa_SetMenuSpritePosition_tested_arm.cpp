/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetMenuSpritePosition main_02042568_usa_SetMenuSpritePosition
/* NAMES END */
typedef unsigned char u8;extern "C" const short target_020b806e[],target_020b808c[],target_020b80d0[];
struct Marker {u8 pad[20];short x,y;};struct Point {short x,y;};

extern "C" void SetMenuSpritePosition(u8* menu,int item,Marker* p){if(!p || item<0 || item>=6)return;int mode=*(int*)(menu+0x1c8);p->x=target_020b806e[mode]+target_020b80d0[item];p->y=target_020b808c[mode];}