typedef unsigned char u8; struct Receiver {};
typedef int (Receiver::*Callback)(void *); struct Point {int x,y;}; extern "C" u8 target_020c1478[]; extern "C" void target_0200ea20(void*,int),target_02005ba4(void*,int);
struct Header {char prefix[0x38];}; struct Base {int field;}; struct Scene : Header, Base {}; typedef void (Base::*BaseAction)(); typedef void (Scene::*SceneAction)();
extern "C" void main_02036bbc_usa_callback_transition(u8 *self){
 if((*(Callback *)(self+0x188))){if(!((*(Receiver **)(self+0x154))->*(*(Callback *)(self+0x188)))(self+0x19c))return;}
 target_0200ea20(self+0x554,0);
 target_0200ea20(self+0x6c4,0);
 target_0200ea20(self+0x834,0);
 void *p=*(void **)(self+0x150);
 if(p)target_0200ea20(p,0);
 *(int *)(self+0x1a8)=0;
*(BaseAction *)(self+0x1f8)=static_cast<BaseAction>(*(SceneAction *)(target_020c1478+0x128));
 target_02005ba4(self+0x120,7);
 target_02005ba4(self+0x120,*(short *)(self+0x196));
}
