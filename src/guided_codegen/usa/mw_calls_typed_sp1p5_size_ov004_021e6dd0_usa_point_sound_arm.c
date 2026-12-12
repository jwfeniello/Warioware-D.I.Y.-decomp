/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEntryAndResetSoundPos_Cursor1C8 ov004_021e6dd0_usa_point_sound
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))

extern int target_020ca010,target_021eb480;
extern int ResetMenuSoundState(),ShowControlWithParams(),ActivateButtonAndPlaySound();

void SelectEntryAndResetSoundPos_Cursor1C8(void *arg0,void *arg1) {
struct Point { s32 x,y; } point;
VOL_FIELD(arg0,s8 *,0x23a9c) = 0;
ActivateButtonAndPlaySound(arg0,arg1,0,1,0);
ShowControlWithParams((u8*)arg0+145888,2,16,1,1);
point.x=M2C_FIELD(&target_021eb480,s32 *,456);
point.y=M2C_FIELD(&target_021eb480,s32 *,460)-0x70;
*(struct Point*)((u8*)arg0+146068)=point;
ResetMenuSoundState(&target_020ca010,16);
}
