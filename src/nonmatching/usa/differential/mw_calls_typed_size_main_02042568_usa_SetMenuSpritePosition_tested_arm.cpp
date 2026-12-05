typedef unsigned char u8;extern "C" short target_020b806e[],target_020b808c[],target_020b80d0[];
struct Marker {u8 pad[20];short x,y;};struct Point {short x,y;};

extern "C" void main_02042568_usa_SetMenuSpritePosition(u8* menu,int item,Marker* p){if(!p || item<0 || item>=6)return;int mode=*(int*)(menu+0x1c8);int base=target_020b806e[mode];int y=((volatile short*)target_020b808c)[mode];int dx=((volatile short*)target_020b80d0)[item];p->x=base+dx;p->y=y;}