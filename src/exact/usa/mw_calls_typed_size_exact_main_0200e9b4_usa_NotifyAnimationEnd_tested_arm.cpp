typedef unsigned char u8;class Receiver;typedef void (Receiver::*Callback)(u8*);struct Key{unsigned short frame;u8 data[10];};extern "C" void target_0200ee2c(u8*);

struct Track{Key*keys;int count;Key&Last(){return keys[count-1];}};
extern "C" void main_0200e9b4_usa_NotifyAnimationEnd(u8* self){Receiver* receiver=*(Receiver**)(self+0x58);if(!receiver)return;if(!*(Callback*)(self+0xb4))return;int count=*(int*)(self+0x48);if(!count)return;struct Track*t=(struct Track*)(self+0x44);if(*(int*)(self+0x24)<(t->Last().frame<<12))return;(receiver->*(*(Callback*)(self+0xb4)))(self);}