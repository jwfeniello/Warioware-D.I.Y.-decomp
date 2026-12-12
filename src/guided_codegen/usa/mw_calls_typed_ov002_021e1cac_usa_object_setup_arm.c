/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowMenuNotificationAndSetPos ov002_021e1cac_usa_object_setup
#define gNoCallback target_020bfc00
#define ShowPendingMenuNotification target_021e77a8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Point {s32 x,y;};
extern struct Point gNoCallback;extern int target_021ef7c0;extern void ShowPendingMenuNotification();

void ShowMenuNotificationAndSetPos(void *actor,void *p){struct Point point;ShowPendingMenuNotification(actor);*(struct Point*)((u8*)p+180)=gNoCallback;point.x=M2C_FIELD(&target_021ef7c0,s32 *,1048);point.y=M2C_FIELD(&target_021ef7c0,s32 *,1052)-112;*(struct Point*)((u8*)p+92)=point;}
