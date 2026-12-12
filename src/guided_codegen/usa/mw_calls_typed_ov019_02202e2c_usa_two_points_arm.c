/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupSuspendPanelSlide ov019_02202e2c_usa_two_points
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

void SetupSuspendPanelSlide(void *actor, void *p){struct Point {s32 x,y;} first,second;
s16 y=(s16)-M2C_FIELD(&target_020c94f4,s32 *,0xb4); s16 x=0;
SetControlPositionAndRefresh(p,y,x);MoveWidgetToAbsolutePositionAlt(p,(s16)(y-256),x,7,2);
first.x=M2C_FIELD(&target_0220b5e0,s32 *,1088);
first.y=M2C_FIELD(&target_0220b5e0,s32 *,1092)-0x70;
*(struct Point*)((u8*)p+92)=first;
second.x=M2C_FIELD(&target_0220b5e0,s32 *,1064);
second.y=M2C_FIELD(&target_0220b5e0,s32 *,1068)-0x70;
*(struct Point*)((u8*)p+180)=second;
}
