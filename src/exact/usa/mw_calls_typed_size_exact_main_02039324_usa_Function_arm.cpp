/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetWidgetValueAndAnimate main_02039324_usa_Function
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define CopyTilesWithDefault target_01ff87cc
#define SaveWidgetPositionAndReset target_0200ee98
#define CopyTilemapRectangle target_0200906c
#define FillTilemapSequence target_02009770
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;

extern "C" {
extern u8 target_021a0b48[];
void CopyTilesWithDefault(void *, int, int);
void SaveWidgetPositionAndReset(void *);
void UpdateAnimationTimer(void *);
void StartWidgetMotionDefault(void *, int, int, int, int, int);
void CopyTilemapRectangle(void *, int, int, int, int, void *, int, int);
void FillTilemapSequence(void *, int, int, int, int, int);
}

typedef void (*Method)(void *, int);

struct Obj {
    u8 pad0[0xe14];
    u8 anim[0x14];      /* 0xe14 */
    s16 mode;           /* 0xe28 */
    s16 cur;            /* 0xe2a */
    u8 pad1[0xc];       /* 0xe2c */
    u8 track[0x16];     /* 0xe38 */
    s16 start;          /* 0xe4e */
    u8 pad2[0x233c - 0xe50];
    u8 sound[0x50];     /* 0x233c */
    u8 slot[0x14];      /* 0x238c */
    u8 timer[0x14];     /* 0x23a0 */
    u8 *vtbl;           /* 0x23b4 */
    u8 pad3[0x10];      /* 0x23b8 */
    int c8, cc, d0, d4; /* 0x23c8 */
    int d8, dc, e0;     /* 0x23d8 */
    u8 e4, e5;          /* 0x23e4 */
};

extern "C" void SetWidgetValueAndAnimate(Obj *obj, int value) {
    u16 a;
    u16 b;
    int cur;
    int flag;
    obj->e4 = 2;
    (*(Method *)(obj->vtbl + 4))(obj->timer, 1);
    CopyTilesWithDefault(obj->sound, 0x26, 0x200);
    if (value == 0) {
        if (obj->d4 == 0)
            obj->d4 = obj->c8;
        obj->c8 = value;
        obj->cc = value;
        return;
    }
    obj->dc = 2;
    obj->e0 = 1;
    SaveWidgetPositionAndReset(obj->anim);
    cur = obj->cur;
    if (cur == 0x20) {
        obj->c8 = value;
        obj->cc = value;
        UpdateAnimationTimer(obj->track);
            if (obj->e5 && obj->cc == obj->d0)
            flag = 1;
        else
            flag = 0;
        CopyTilemapRectangle(target_021a0b48, 0, 0x14, 0x20, 4, obj->slot, 0, flag << 2);
        FillTilemapSequence(target_021a0b48, 4, 0x15, 0xd010, 0x1b, 3);
        return;
    }
    a = (u16)((0x20 - cur) / 4);
    obj->d4 = value;
    b = (u16)(a + 4);
    if (a < 1)
        a = 1;
    obj->mode = 2;
    obj->cur = 0;
    obj->start = cur;
    UpdateAnimationTimer(obj->track);
    StartWidgetMotionDefault(obj->track, 0, -1, 0, cur, 1);
    StartWidgetMotionDefault(obj->track, a, -1, 0, 0x1f, 0);
    StartWidgetMotionDefault(obj->track, b, -1, 0, 0x20, 0);
}
