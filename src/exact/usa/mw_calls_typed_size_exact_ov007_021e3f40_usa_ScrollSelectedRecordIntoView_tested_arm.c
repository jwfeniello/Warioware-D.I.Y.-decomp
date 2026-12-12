/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollSelectedRecordIntoView ov007_021e3f40_usa_ScrollSelectedRecordIntoView
#define gNoCallback target_020bfc00
#define SetEntryAnimation target_02011960
#define PlaySoundEffectAlt target_02005bb0
/* NAMES END */
typedef unsigned char u8;
typedef struct Callback { int fn, adjust; } Callback;
typedef struct Obj { u8 pad0[0x5c]; Callback cbB; u8 pad1[0x10]; Callback cbA; u8 pad2[0x170 - 0x7c]; } Obj;
extern Callback gNoCallback;
void SetEntryAnimation(void *, int, int), PlaySoundEffectAlt(void *, int);

typedef struct Scene {
    u8 pad[0x51fc];
    Obj objs[61];
    u8 pad2[0x1192c - 0x51fc - 61 * 0x170];
    int scrollTarget;   /* 0x1192c */
    int scroll;         /* 0x11930 */
    int scrollFrom;     /* 0x11934 */
    int unk11938;
    int scrollSpeed;    /* 0x1193c */
    int first;          /* 0x11940 */
} Scene;

void ScrollSelectedRecordIntoView(Scene *sc)
{
    u8 *s = (u8 *)sc;
    int row = ((int *)(s + 0x11c44))[*(int *)(s + 0x11c40)];
    int first = sc->first;
    int i;
    if (row >= first && row <= first + 4) return;
    for (i = 0; i < 9; i++) {
        sc->objs[i + 50].cbA = gNoCallback;
        sc->objs[i + 50].cbB = gNoCallback;
        SetEntryAnimation(&sc->objs[i + 50], 0, 0);
    }
    *(int *)(s + 0x11964) = 0;
    if (!s[0x19038]) {
        PlaySoundEffectAlt(s + 0xf350, 1);
        s[0x19038] = 1;
    }
    sc->objs[59].cbA = gNoCallback;
    sc->objs[59].cbB = gNoCallback;
    SetEntryAnimation(&sc->objs[59], 0, 0);
    sc->objs[60].cbA = gNoCallback;
    sc->objs[60].cbB = gNoCallback;
    SetEntryAnimation(&sc->objs[60], 0, 0);
    if (row < sc->first)
        sc->scroll = row * 16;
    else
        sc->scroll = (row - 4) * 16;
    sc->scrollSpeed = 8;
    sc->scrollFrom = sc->scrollTarget;
}
