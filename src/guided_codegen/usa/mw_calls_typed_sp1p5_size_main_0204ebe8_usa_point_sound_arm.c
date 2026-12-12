/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeSlotAndResetSoundPos_Cursor80 main_0204ebe8_usa_point_sound
#define ResetMenuSoundState target_02005f8c
#define ShowControlWithParams target_02012198
#define gMessageBank target_021a2760
#define FreeResourceSlot target_0200c390
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern int target_020ca010,target_020c28d0;
extern int ResetMenuSoundState(),ShowControlWithParams(),ActivateButtonAndPlaySound();

extern int gMessageBank;

extern int FreeResourceSlot();

void FreeSlotAndResetSoundPos_Cursor80(void *arg0,void *arg1) {
struct Point { s32 x,y; } point;
FreeResourceSlot(&gMessageBank,25);
ShowControlWithParams((u8*)arg0+48244,2,16,1,1);
point.x=M2C_FIELD(&target_020c28d0,s32 *,128);
point.y=M2C_FIELD(&target_020c28d0,s32 *,132)-0x70;
*(struct Point*)((u8*)arg0+48424)=point;
ResetMenuSoundState(&target_020ca010,16);
}
