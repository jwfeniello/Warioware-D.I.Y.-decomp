/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SeekControlAnimationToEnd main_0200e360_usa_dispatch_events
#define SeekKeyframeToEnd target_0200d3d8
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned char u8; struct Receiver {};typedef void (Receiver::*Callback)(void*);struct Flags {unsigned char reserved:3, first:1,second:1;};extern "C" void SeekKeyframeToEnd(void*),PlaySoundEffect(void*,short);
extern "C" void SeekControlAnimationToEnd(u8 *self){
if(!*(void **)(self+0x48))return; SeekKeyframeToEnd(self+0x24);if(!*(void **)(self+0x58))return;
if((*(Callback *)(self+0xa4))) for(int i=0;i<*(short *)(self+0x3c);++i) ((*(Receiver **)(self+0x58))->*(*(Callback *)(self+0xa4)))(self);
if((*(Callback *)(self+0xac)) && ((Flags *)(self+0x40))->first) ((*(Receiver **)(self+0x58))->*(*(Callback *)(self+0xac)))(self);
if((*(Callback *)(self+0xb4)) && ((Flags *)(self+0x40))->second) ((*(Receiver **)(self+0x58))->*(*(Callback *)(self+0xb4)))(self);

}
