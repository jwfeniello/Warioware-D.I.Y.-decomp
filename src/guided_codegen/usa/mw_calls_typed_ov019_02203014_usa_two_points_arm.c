/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupScrolledPanelSlideA ov019_02203014_usa_two_points
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern int target_020c94f4,target_0220b5e0;
extern void SetControlPositionAndRefresh(),MoveWidgetToAbsolutePositionAlt();

void SetupScrolledPanelSlideA(void *actor, void *p){struct Point {s32 x,y;} first,second;
s16 y=(s16)-M2C_FIELD(&target_020c94f4,s32 *,0xb4); s16 x=(s16)(-M2C_FIELD(actor,s32 *,0x2b85c)*8);
SetControlPositionAndRefresh(p,y,x);MoveWidgetToAbsolutePositionAlt(p,-256,x,7,2);
first.x=M2C_FIELD(&target_0220b5e0,s32 *,2104);
first.y=M2C_FIELD(&target_0220b5e0,s32 *,2108)-0x70;
*(struct Point*)((u8*)p+92)=first;
second.x=M2C_FIELD(&target_0220b5e0,s32 *,2072);
second.y=M2C_FIELD(&target_0220b5e0,s32 *,2076)-0x70;
*(struct Point*)((u8*)p+180)=second;
}
