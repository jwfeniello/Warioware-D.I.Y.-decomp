typedef unsigned char u8;
typedef int s32;

struct Entry {
    u8 head[0xc8];
    u8 tail[0x170 - 0xc8];
};

struct Self {
    u8 pad0[0x89b4];
    Entry entries[5];
    u8 pad90e4[0x9984 - 0x90e4];
    s32 flag;
    s32 mode;
};

extern "C" {
extern u8 target_021a2d24[];
void target_02011960(Entry *p, s32 a, s32 b);
void target_0200aa2c(u8 *p, s32 v);
s32 target_02029620(u8 *g, s32 a, s32 i);
}

extern "C" void main_0203fe68_usa_Function(Self *self)
{
    s32 mode = self->mode;
    if (mode == 2) {
        mode = 0;
    }
    for (s32 i = 0; i < 5; i++) {
        Entry *b = &self->entries[i];
        target_02011960(b, mode, 0);
        if (self->flag == 0 && mode == 1) {
            target_02011960(b, self->mode, 0);
            if (target_021a2d24[0x2a82 + i] == 0) {
                target_0200aa2c(b->tail, 0xa4);
            } else if (target_02029620(target_021a2d24, 0, i) == 0) {
                target_02011960(b, 2, 0);
            }
        }
    }
}
