/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_SetError target_02215b6c
#define CPS_GetSslHandshakePriority target_0207fe50
#define DWC_InitInetEx target_02215d24
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

struct Conn {
    s32 field0;     /* 0x00 */
    u16 state;      /* 0x04 */
    u16 field6;     /* 0x06 */
    u16 field8;     /* 0x08 */
    u16 fieldA;     /* 0x0a */
    u8 flagC;       /* 0x0c */
    u8 padD[3];
    s32 phase;      /* 0x10 */
    u8 sub14[4];    /* 0x14 */
};

struct Ctx {
    s32 err;
    Conn *conn;
};

extern "C" {
extern Ctx target_02252850;
void target_02215f40(void);
void DWCi_SetError(s32 a, s32 b);
s32 target_0220c578(void);
s32 CPS_GetSslHandshakePriority(void);
void target_02216230(void);
void DWC_InitInetEx(Conn *c, u32 a, s32 b, u32 d);
void target_0220f8b0(void *p, s32 v);
}

extern "C" s32 ov030_0221605c_usa_Function(void)
{
    Conn *c = target_02252850.conn;
    s32 r;

    if (c == 0) {
        return 0;
    }
    switch (c->phase) {
    case 1:
        return 2;
    case 2:
        return 2;
    case 3:
        target_02215f40();
        DWCi_SetError(5, target_02252850.err);
        target_02252850.conn->state = 7;
        target_02252850.conn->phase = 4;
        return 7;
    case 4:
        return 7;
    case 5:
        return 5;
    }
    if (c->state == 1) {
        return 1;
    }
    r = target_0220c578();
    if (r == 5) {
        target_02252850.conn->state = 4;
        target_02252850.conn->field6 = 1;
        target_02252850.conn->flagC = 1;
        return 4;
    }
    if (r >= 0) {
        return 2;
    }
    if (r >= -10) {
        target_02252850.conn->flagC = 1;
        DWCi_SetError(9, (s32)0xffff3be9);
        target_02252850.conn->state = 8;
        return 8;
    }
    c = target_02252850.conn;
    if (c->flagC == 0) {
        u32 f8 = c->field8;
        s32 t = CPS_GetSslHandshakePriority();
        target_02252850.err = r;
        target_02216230();
        DWC_InitInetEx(c, f8, 1, (u16)t);
        target_0220f8b0(target_02252850.conn->sub14, 1);
        target_02252850.conn->phase = 1;
        target_02252850.conn->field0 = 0;
        return 2;
    }
    if (target_02252850.err < r) {
        r = target_02252850.err;
    }
    DWCi_SetError(5, r);
    target_02252850.conn->state = 7;
    return 7;
}
