/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PM_SetLCDPower target_0209c234
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

struct Point {
    u16 x, y;
};

struct Input {
    char pad[0x28];
    struct Point pressed, released;
    char tail[8];
    unsigned char active : 1;
};

struct State {
    u8 folded;
    struct Input *input;
};
extern struct State target_022557ec;
extern int PM_SetLCDPower(int);

void ov030_0224406c_usa_DWCi_IPTlCheckFold(void) {
    if (target_022557ec.folded) {
        if (!((*(volatile u16 *)0x027fffa8 & 0x8000) >> 15) && PM_SetLCDPower(1))
            target_022557ec.folded = 0;
    } else {
        if (((*(volatile u16 *)0x027fffa8 & 0x8000) >> 15) && PM_SetLCDPower(0))
            target_022557ec.folded = 1;
    }
}
