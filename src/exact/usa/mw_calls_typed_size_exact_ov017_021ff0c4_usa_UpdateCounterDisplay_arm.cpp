/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateCounterDisplay ov017_021ff0c4_usa_UpdateCounterDisplay
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define GetObjectAnimationCapacity target_02031200
#define GetObjectAnimationByte16 target_02031458
#define SetEntryAnimation target_02011960
#define SetControlPositionAndRefresh target_0200ef44
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SeekControlAnimationToEnd target_0200e360
#define SetAnimationCallback target_0200ee5c
/* NAMES END */
// NAME: mw_calls_typed_size_ov017_021ff0c4_usa_UpdateCounterDisplay_arm
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef short s16;

struct Pair { u32 a, b; };

extern "C" {
extern s32 *target_021cb850;
extern s32 *target_021a2ba4;
extern Pair target_020bfc00;
s32 GetObjectAnimationCapacity(s32 *a, s32 *b, s32 c);
s32 GetObjectAnimationByte16(s32 *a, s32 *b, s32 c);
void SetEntryAnimation(void *p, int a, int b);
void SetControlVisibility(void *p, int on);
void SetSpriteAnimationIndex(void *p, s16 v);
void SetControlPositionAndRefresh(void *p, int a, int b);
void MoveWidgetToAbsolutePositionAlt(void *p, int a, int b, int c, int d);
void SeekControlAnimationToEnd(void *p);
void SetAnimationCallback(void *p, int a, Pair v);
}

struct Sub { u8 pad[0x14]; u16 v; };
struct Ent { u8 pad0[0x24]; Sub sub; u8 pad3a[0xc8 - 0x3a]; u8 objc8[0x170 - 0xc8]; };
struct Self {
    u8 pad0[0xa280];
    u8 oa280[0xa358 - 0xa280];
    Ent e[4];
    u8 pada918[0xfbcc - 0xa918];
    s32 fbcc;
    s32 fbd0;
};

extern "C" void UpdateCounterDisplay(Self *self, int a1, int a2, int a3, int a4)
{
    int f4 = a4;
    s32 n, cnt;

    s32 *volatile *gp = &target_021cb850;
    n = GetObjectAnimationCapacity(*gp, target_021a2ba4, self->fbd0);
    cnt = GetObjectAnimationByte16(*gp, target_021a2ba4, self->fbd0);
    SetEntryAnimation(&self->e[0], 0, (cnt >= 1 && f4 == 0) ? cnt - 1 : 4);
    if (n == 0) n = self->fbcc;
    if (f4 != 0) n = self->fbcc * cnt;
    SetControlVisibility(&self->e[0], n != 0 ? 1 : 0);
    SetControlVisibility(&self->e[1], n != 0 ? 1 : 0);
    SetControlVisibility(&self->e[2], n != 0 ? 1 : 0);
    SetControlVisibility(&self->e[3], n != 0 ? 1 : 0);
    if (n != 0) {
        Sub *p;
        p = &self->e[1].sub;
        p->v = (cnt == 1 && f4 == 0) ? 0 : 0xb;
        p = &self->e[2].sub;
        p->v = (cnt == 1 && f4 == 0) ? 0 : 0xb;
        p = &self->e[3].sub;
        p->v = (cnt == 1 && f4 == 0) ? 0 : 0xb;
        SetSpriteAnimationIndex(self->e[1].objc8, (s16)(n % 10 + 0xa9));
        SetSpriteAnimationIndex(self->e[2].objc8, (s16)(n / 10 % 10 + 0xa9));
        SetSpriteAnimationIndex(self->e[3].objc8, (s16)(n / 100 % 10 + 0xa9));
        SetControlVisibility(&self->e[1], 1);
        SetControlVisibility(&self->e[2], n >= 10);
        SetControlVisibility(&self->e[3], n >= 100);
    }
    if (a2 != 0) {
        SetControlPositionAndRefresh(self->oa280, 0, a1);
        MoveWidgetToAbsolutePositionAlt(self->oa280, 0x48, a1, 8, 4);
        SeekControlAnimationToEnd(self->oa280);
    }
    SetAnimationCallback(self->oa280, a3, target_020bfc00);
}
