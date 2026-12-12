/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleTouchButtonPress ov007_021e2094_usa_sprite_points
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define ActivateButtonAndPlaySound target_02037bd4
#define PlaySoundEffect target_02005ba4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern int target_021e5260,gTouchInput;extern void ActivateButtonAndPlaySound(),PlaySoundEffect();extern u16 *GetTouchPosition();

void HandleTouchButtonPress(void *actor, void *p){ struct Point {s32 x,y;} first,second;
ActivateButtonAndPlaySound(actor,p,0,1,0);
first.x=M2C_FIELD(&target_021e5260,s32 *,152);
first.y=M2C_FIELD(&target_021e5260,s32 *,156)-112;
*(struct Point*)((u8*)p+116)=first;
second.x=M2C_FIELD(&target_021e5260,s32 *,0);
second.y=M2C_FIELD(&target_021e5260,s32 *,4)-112;
*(struct Point*)((u8*)p+92)=second;
M2C_FIELD(actor,s32 *,73556)=GetTouchPosition(&gTouchInput)[0];
M2C_FIELD(actor,s32 *,73560)=GetTouchPosition(&gTouchInput)[1];
M2C_FIELD(actor,s32 *,73564)=M2C_FIELD(p,s16 *,20);
PlaySoundEffect((u8*)actor+62288,56);
}
