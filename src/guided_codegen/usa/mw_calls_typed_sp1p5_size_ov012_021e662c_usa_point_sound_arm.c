/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetCursorAndCheckStack ov012_021e662c_usa_point_sound
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define GetStackEntryFromTop target_021e66a8
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern int target_020ca010,target_021ecd00;
extern int ResetMenuSoundState(),ShowControlWithParams(),ActivateButtonAndPlaySound();

extern int GetStackEntryFromTop();

void ResetCursorAndCheckStack(void *arg0,void *arg1) {
struct Point { s32 x,y; } point;
ShowControlWithParams((u8*)arg0+123924,2,16,1,1);
point.x=M2C_FIELD(&target_021ecd00,s32 *,184);
point.y=M2C_FIELD(&target_021ecd00,s32 *,188)-0x70;
*(struct Point*)((u8*)arg0+124104)=point;
if(GetStackEntryFromTop(arg0,0)==3) return;
ResetMenuSoundState(&target_020ca010,16);
}
