/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateButtonAndResetCursorG ov008_021e16d0_usa_point_sound
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern int target_020ca010,target_021e5540;
extern int ResetMenuSoundState(),ShowControlWithParams(),ActivateButtonAndPlaySound();

void ActivateButtonAndResetCursorG(void *arg0,void *arg1) {
struct Point { s32 x,y; } point;
ActivateButtonAndPlaySound(arg0,arg1,0,1,0);
ShowControlWithParams((u8*)arg0+195140,2,16,1,1);
point.x=M2C_FIELD(&target_021e5540,s32 *,32);
point.y=M2C_FIELD(&target_021e5540,s32 *,36)-0x70;
*(struct Point*)((u8*)arg0+195320)=point;
ResetMenuSoundState(&target_020ca010,16);
}
