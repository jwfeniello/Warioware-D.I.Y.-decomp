/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleSceneSoundInput ov007_021e0c18_usa_ReleaseRecordSlotDrag_v0
#define gNoCallback target_020bfc00
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define PlaySoundEffectAlt target_02005bb0
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;typedef MemberCallbackRecord CB;extern "C"{extern CB gNoCallback;extern const short*const target_021e5478[];extern const short target_021e5c00[];void PlaySoundEffectAlt(u8*,int),PlaySoundEffect(u8*,int),MoveWidgetToAbsolutePositionAlt(u8*,short,short,int,int);}

extern "C" void HandleSceneSoundInput(u8*s,u8*w){
  int index=w[0xbc]-1;
  int*record=(int*)(s+0xf368+index*12);
  short y=target_021e5c00[34];
  *(CB*)(w+0x74)=gNoCallback;
  *(CB*)(w+0x5c)=gNoCallback;
  u8* fieldBase=s+0xf3d8;
  MoveWidgetToAbsolutePositionAlt(w,target_021e5478[*(int*)(fieldBase)-1][*record],y,8,4);
  MoveWidgetToAbsolutePositionAlt(s+0x4fb4,target_021e5478[*(int*)(fieldBase)-1][*record],y,8,4);
  for(int i=0;i<10;++i){int id=*(int*)(s+i*12+0xf368);if(id>=0)(s+(i+1)*368)[0x40c2]=id+1;}
  (s+(index+1)*368)[0x40c2]=0;
  PlaySoundEffectAlt(s+0xf358,8);
  PlaySoundEffect(s+0xf350,240);
}

