/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitProfileSprites ov030_02238fe0_usa_InitProfileSprites
#define DWCi_CEINlSetExCell target_022427d8
#define DWCi_CELLlSetPosition target_02242540
#define InitProfileSprites_data_0224ecac target_0224ecac
#define DWCi_SETTINGlGetSetType target_0223c9e4
#define PrepareAccessPointSprites_data_0224eaf8 target_0224eaf8
#define PrepareAccessPointSprites_data_0224eafc target_0224eafc
#define DWCi_CEINlSetExObj target_022427ac
#define DWCi_CEINlSet target_02242718
#define FX_DivS32 target_0208f7e8
#define DWCi_FNTlClear target_022433a8
#define scenesetaplist_drawAp target_02232dc4
#define scenesetaplist_drapApObj target_02232f3c
#define scenesetaplist_setOffset target_02232fc8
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
extern u8 PrepareAccessPointSprites_data_0224eaf8[], PrepareAccessPointSprites_data_0224eafc[], InitProfileSprites_data_0224ecac[];
extern Pt target_0224ecce[];

struct Sprites {
    void *pad;
    void *icons[3];
    void *markers[3];
};

extern Sprites *target_0225576c[];
Oam *DWCi_CEINlSetExObj(int, int);
void DWCi_CEINlSet(int, int, Oam *);
int FX_DivS32(int, int);
void DWCi_FNTlClear(void *, int), scenesetaplist_drawAp(int, int), scenesetaplist_drapApObj(int, int),
    target_02243454(void *), scenesetaplist_setOffset();
int DWCi_SETTINGlGetSetType(int);
void *DWCi_CEINlSetExCell(int, int, int);
void DWCi_CELLlSetPosition(void *, int, int, int), target_02242630(void *, int, int);
}

extern "C" void InitProfileSprites() {
    for (int i = 0; i < 3; i++) {
        int type = DWCi_SETTINGlGetSetType(i);
        if (type == 255)
            type = 3;
        else {
            {
                void *sprite = DWCi_CEINlSetExCell(0, 17, 1);
                target_0225576c[1]->markers[i] = sprite;
            }
            DWCi_CELLlSetPosition(target_0225576c[1]->markers[i], -1, target_0224ecce[i + 3].x,
                            target_0224ecce[i + 3].y);
            target_02242630(target_0225576c[1]->markers[i], -1, 3);
        }
        {
            void *sprite = DWCi_CEINlSetExCell(0, InitProfileSprites_data_0224ecac[type], 1);
            target_0225576c[1]->icons[i] = sprite;
        }
        DWCi_CELLlSetPosition(target_0225576c[1]->icons[i], -1, target_0224ecce[i].x,
                        target_0224ecce[i].y);
        target_02242630(target_0225576c[1]->icons[i], -1, 3);
    }
}
