/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTextInputKey main_0203c0dc_usa_completion_callback
#define gFont target_021a0a38
#define DynamicCast target_020b6384
#define SetSpriteAnimationIndex target_0200aa2c
#define RenderTextInputCanvas target_0203c5c4
#define RefreshTextEditorLines target_0203c970
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8; struct Receiver {}; typedef void (Receiver::*Callback)(void *);
typedef void (*Fn)(void *); extern "C" u8 target_020c0544[],target_020c0588[],gFont[]; extern "C" u8 *DynamicCast(void *,void *,void *,int); extern "C" void SetSpriteAnimationIndex(void *,short),RenderTextInputCanvas(void*,void*),RefreshTextEditorLines(void*),PlaySoundEffect(void*,int);
extern "C" void HandleTextInputKey(u8 *self,u8 *p){
 if(p)p=DynamicCast(p,target_020c0544,target_020c0588,-1);
 SetSpriteAnimationIndex(p+0xc8,21);
 Fn fn=*(Fn *)(self+0xb648);
 if(fn){
  fn(self+0xb4e0);
  RenderTextInputCanvas(self,gFont);
  RefreshTextEditorLines(self);
 }
 PlaySoundEffect(self+0x6d8,7);
 Receiver *obj=*(Receiver **)(self+0x58);
 if(obj && (*(Callback *)(self+0xb640))) (obj->*(*(Callback *)(self+0xb640)))(self);
}
