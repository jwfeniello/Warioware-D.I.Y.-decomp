/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearObjectAndShowControl_021fbfd0 ov017_021fbfd0_usa_point_sound
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ClearGameObject target_02030328
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern int target_020ca010,target_02205524;
extern int ResetMenuSoundState(),ShowControlWithParams(),ActivateButtonAndPlaySound();

extern int target_021a2c64;

extern int target_021cad24;

extern int ClearGameObject();

void ClearObjectAndShowControl_021fbfd0(void *arg0,void *arg1) {
struct Point { s32 x,y; } point;
ClearGameObject(M2C_FIELD(&target_021cad24,s32 *,0xb2c),*(&target_021a2c64));
ShowControlWithParams((u8*)arg0+63448,2,16,1,1);
point.x=M2C_FIELD(&target_02205524,s32 *,304);
point.y=M2C_FIELD(&target_02205524,s32 *,308)-0x70;
*(struct Point*)((u8*)arg0+63628)=point;
ResetMenuSoundState(&target_020ca010,16);
}
