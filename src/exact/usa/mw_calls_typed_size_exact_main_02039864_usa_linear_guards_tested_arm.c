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

extern Callback target_020c1478[];
extern void target_0200d75c(void *, s32, s32, s32, s32, s32);
extern void target_0200d814(void *);
extern void target_0200ee98(void *);

void main_02039864_usa_linear_guards(Guards *g) {
    s16 value;
    u16 count;
    Callback cb;
    target_0200ee98(g->timer);
    value = g->value;
    count = (32 - value) / 2;
    if (count < 1) {
        count = 1;
    }
    g->mode = 2;
    g->value = 0;
    g->savedValue = value;
    target_0200d814(g->anim);
    target_0200d75c(g->anim, 0, -1, 0, value, 1);
    target_0200d75c(g->anim, count, -1, 0, 32, 0);
    cb = target_020c1478[22];
    cb.adjust -= 0x70;
    g->callback = cb;
}
