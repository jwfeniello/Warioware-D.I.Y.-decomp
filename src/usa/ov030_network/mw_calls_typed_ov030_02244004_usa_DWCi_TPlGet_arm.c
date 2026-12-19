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

u8 ov030_02244004_usa_DWCi_TPlGet(struct Point *pos) {
    struct Input *input;
    if ((*(volatile u16 *)0x027fffa8 & 0x8000) >> 15)
        return 0;
    input = target_022557ec.input;
    if (!target_022557ec.input->active) {
        *pos = target_022557ec.input->released;
        return 0;
    }
    *pos = target_022557ec.input->pressed;
    return 1;
}
