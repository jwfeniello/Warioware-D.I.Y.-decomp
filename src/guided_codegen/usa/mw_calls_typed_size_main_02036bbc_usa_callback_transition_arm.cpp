/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConfirmControlWithAction128 main_02036bbc_usa_callback_transition
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8; struct Receiver {};
typedef int (Receiver::*Callback)(void *); struct Point {int x,y;}; extern "C" u8 target_020c1478[]; extern "C" void SetControlVisibility(void*,int),PlaySoundEffect(void*,int);
struct Header {char prefix[0x38];}; struct Base {int field;}; struct Scene : Header, Base {}; typedef void (Base::*BaseAction)(); typedef void (Scene::*SceneAction)();
extern "C" void ConfirmControlWithAction128(u8 *self){
 if((*(Callback *)(self+0x188))){if(!((*(Receiver **)(self+0x154))->*(*(Callback *)(self+0x188)))(self+0x19c))return;}
 SetControlVisibility(self+0x554,0);
 SetControlVisibility(self+0x6c4,0);
 SetControlVisibility(self+0x834,0);
 void *p=*(void **)(self+0x150);
 if(p)SetControlVisibility(p,0);
 *(int *)(self+0x1a8)=0;
*(BaseAction *)(self+0x1f8)=static_cast<BaseAction>(*(SceneAction *)(target_020c1478+0x128));
 PlaySoundEffect(self+0x120,7);
 PlaySoundEffect(self+0x120,*(short *)(self+0x196));
}
