/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HideEditorPanelWithMotion main_02039864_usa_linear_guards
#define StartWidgetMotionDefault target_0200d75c
#define gSceneSteps target_020c1478
#define UpdateAnimationTimer target_0200d814
#define SaveWidgetPositionAndReset target_0200ee98
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

typedef struct {
    u32 function;
    s32 adjust;
} Callback;

typedef struct {
    u8 pad0[0xe14];
    u8 timer[0x14];      /* 0xe14 */
    u16 mode;            /* 0xe28 */
    s16 value;           /* 0xe2a */
    u8 pad1[0xc];
    u8 anim[0x16];       /* 0xe38 */
    u16 savedValue;      /* 0xe4e */
    u8 pad2[0x78];
    Callback callback;   /* 0xec8 */
} Guards;

extern Callback gSceneSteps[];
extern void StartWidgetMotionDefault(void *, s32, s32, s32, s32, s32);
extern void UpdateAnimationTimer(void *);
extern void SaveWidgetPositionAndReset(void *);

void HideEditorPanelWithMotion(Guards *g) {
    s16 value;
    u16 count;
    Callback cb;
    SaveWidgetPositionAndReset(g->timer);
    value = g->value;
    count = (32 - value) / 2;
    if (count < 1) {
        count = 1;
    }
    g->mode = 2;
    g->value = 0;
    g->savedValue = value;
    UpdateAnimationTimer(g->anim);
    StartWidgetMotionDefault(g->anim, 0, -1, 0, value, 1);
    StartWidgetMotionDefault(g->anim, count, -1, 0, 32, 0);
    cb = gSceneSteps[22];
    cb.adjust -= 0x70;
    g->callback = cb;
}
