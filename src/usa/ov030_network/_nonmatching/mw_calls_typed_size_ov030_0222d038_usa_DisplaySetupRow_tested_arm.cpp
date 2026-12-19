/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplaySetupRow ov030_0222d038_usa_DisplaySetupRow
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

struct Five {
    u8 count[5];
};

struct Layout {
    char pad[16];
    Five actors, sprites, extras;
};

extern "C" {
extern Layout target_0224e8d4;
extern u16 target_0224e926[], target_0224e8fc[], target_0224e904[];
extern unsigned **target_022556c0;
void target_022433bc(void *, int, int, void *, int);
void target_0224241c(void *, int, int, int);
void target_02242540(void *, int, int, int);
}

extern "C" void DisplaySetupRow(int row, int y) {
    Five sprites = target_0224e8d4.sprites, extras = target_0224e8d4.extras,
         actors = target_0224e8d4.actors;
    int base = row * 3;
    for (int i = 0; i < sprites.count[row]; i++) {
        int n = base + i;
        unsigned x = target_0224e926[n * 2];
        *target_022556c0[n + 4] &= 0xc1fffcff;
        *target_022556c0[n + 4] =
            (*target_022556c0[n + 4] & 0xfe00ff00) | (y & 255) | ((x & 511) << 16);
    }
    if (row < 4)
        target_022433bc(target_022556c0[row], target_0224e926[base * 2], y,
                        target_022556c0[row + 18], 2);
    for (int i = 0; i < extras.count[row]; i++) {
        unsigned x = target_0224e8fc[i * 2];
        *target_022556c0[i + 14] &= 0xc1fffcff;
        *target_022556c0[i + 14] =
            (*target_022556c0[i + 14] & 0xfe00ff00) | (y & 255) | ((x & 511) << 16);
    }
    for (int i = 0; i < actors.count[row]; i++) {
        target_0224241c(target_022556c0[i + 16], -1, 0, 0);
        target_02242540(target_022556c0[i + 16], -1, target_0224e904[i * 2], y);
    }
}
