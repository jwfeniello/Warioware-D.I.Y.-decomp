/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitProfileSprites ov030_02238fe0_usa_InitProfileSprites
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;

struct Pt {
    u16 x, y;
};

struct Oam {
    u16 xy[2], attr;
};

struct Screen {
    void *pad[3], *canvas;
    Oam *primary[5], *secondary[5];
    u8 gap[10];
    u16 primaryTiles[3], secondaryTiles[4];
    u8 pad2, count;
};

struct State {
    u16 pad, id;
    Screen *screen;
};

extern "C" {
extern State target_02255738;
extern u8 target_0224eaf8[], target_0224eafc[], target_0224ecac[];
extern Pt target_0224ecce[];

struct Sprites {
    void *pad;
    void *icons[3];
    void *markers[3];
};

extern Sprites *target_0225576c[];
Oam *target_022427ac(int, int);
void target_02242718(int, int, Oam *);
int target_0208f7e8(int, int);
void target_022433a8(void *, int), target_02232dc4(int, int), target_02232f3c(int, int),
    target_02243454(void *), target_02232fc8();
int target_0223c9e4(int);
void *target_022427d8(int, int, int);
void target_02242540(void *, int, int, int), target_02242630(void *, int, int);
}

extern "C" void InitProfileSprites() {
    for (int i = 0; i < 3; i++) {
        int type = target_0223c9e4(i);
        if (type == 255)
            type = 3;
        else {
            {
                void *sprite = target_022427d8(0, 17, 1);
                target_0225576c[1]->markers[i] = sprite;
            }
            target_02242540(target_0225576c[1]->markers[i], -1, target_0224ecce[i + 3].x,
                            target_0224ecce[i + 3].y);
            target_02242630(target_0225576c[1]->markers[i], -1, 3);
        }
        {
            void *sprite = target_022427d8(0, target_0224ecac[type], 1);
            target_0225576c[1]->icons[i] = sprite;
        }
        target_02242540(target_0225576c[1]->icons[i], -1, target_0224ecce[i].x,
                        target_0224ecce[i].y);
        target_02242630(target_0225576c[1]->icons[i], -1, 3);
    }
}
