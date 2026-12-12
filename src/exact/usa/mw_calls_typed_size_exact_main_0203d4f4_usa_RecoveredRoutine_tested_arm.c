/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RecoveredRoutine_0203d4f4 main_0203d4f4_usa_RecoveredRoutine
#define ConstructWidgetList_02011718 target_02011718
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
extern int target_020c1d28;
void ConstructWidgetList_02011718();
struct Flags { u8 a:1; u8 b:2; u8 c:1; u8 d:1; u8 e:1; u8 f:1; u8 g:1; };
struct Obj { void *vt; u8 pad[0x16c]; s8 x170; s8 x171; struct Flags fl; s8 x173; };

void * RecoveredRoutine_0203d4f4(struct Obj *arg0) {
    ConstructWidgetList_02011718();
    arg0->vt = &target_020c1d28;
    arg0->x170 = 0;
    arg0->x171 = 0;
    arg0->fl.a = 0;
    arg0->fl.b = 0;
    arg0->fl.c = 0;
    arg0->fl.d = 0;
    arg0->fl.e = 0;
    arg0->fl.f = 0;
    arg0->x173 = 0;
    return arg0;
}
