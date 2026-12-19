/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectTransferDialogSprites ov005_021fc8ec_usa_SelectTransferDialogSprites_v0
#define IsTransferReceiveModeActive target_021ea9f4
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateSpriteImageMatrix target_0200a90c
#define JumpObjectMotionToStart target_0200e47c
#define SetMotionReverse target_0200ee2c
#define QueueOrPlaySoundEffect target_02201d50
/* NAMES END */
// NOTE: `nv` is only assigned in case 8 and is otherwise read uninitialized. This
// reproduces retail byte-for-byte (the register CodeWarrior allocates for it holds
// a leftover value on the other paths); see the *_firstminus12_* draft in
// build/matching/perm2/ for a well-defined variant that is 1 instruction off.
typedef unsigned char u8;

struct Pair {
    int ids[2];
};

struct Widget {
    u8 body[0x170];
};

struct Flags {
    u8 flip : 1;
};

extern "C" {
extern const Pair target_022038e0[];
void SetControlVisibility(void *, int), SetSpriteAnimationIndex(void *, int),
    UpdateSpriteImageMatrix(void *), JumpObjectMotionToStart(void *), SetMotionReverse(void *, int),
    QueueOrPlaySoundEffect(u8 *, int, int, int);
int IsTransferReceiveModeActive(u8 *);
}

extern "C" u8 *SelectTransferDialogSprites(u8 *s, int mode) {
    int nv;
    int first;
    u8 *w;
    u8 flip;
    unsigned i;
    flip = 0;
    Pair ids = target_022038e0[24];
    for (first = 0; first < 12; first++)
        SetControlVisibility(&((Widget *)(s + 0x26610))[first], 0);
    switch (mode) {
    case 0:
        return 0;
    case 1:
        ids.ids[0] = IsTransferReceiveModeActive(s) ? 1 : 0;
        break;
    case 2:
        ids.ids[0] = 2;
        break;
    case 3:
        ids.ids[0] = 2;
        flip = 1;
        break;
    case 4:
        ids.ids[0] = 3;
        break;
    case 5:
        ids.ids[0] = IsTransferReceiveModeActive(s) ? 5 : 4;
        break;
    case 6:
        ids.ids[0] = 7;
        flip = 1;
        break;
    case 7:
        ids.ids[0] = 6;
        break;
    case 8:
        ids.ids[nv = 0] = 6;
        flip = 1;
        break;
    case 9:
        ids.ids[0] = 3;
        flip = 1;
        break;
    case 10:
        ids.ids[0] = 7;
        break;
    case 11:
        ids.ids[0] = IsTransferReceiveModeActive(s) ? 11 : 10;
        ids.ids[1] = IsTransferReceiveModeActive(s) ? 9 : 8;
        QueueOrPlaySoundEffect(s, 312, 22, 1);
        break;
    }
    for (i = nv; i < 2; i++) {
        int id = ids.ids[i];
        if (id >= 0) {
            w = ((Widget *)(s + 0x26610))[id].body;
            SetControlVisibility(w, 1);
            u8 *sprite = w + 0xc8;
            SetSpriteAnimationIndex(sprite, *(short *)(sprite + 0x78));
            if (i == 0) {
                ((Flags *)(sprite + 0x17))->flip = flip;
                *(int *)(sprite + 12) = flip ? -4096 : 4096;
                *(int *)(sprite + 16) = 4096;
                UpdateSpriteImageMatrix(sprite);
            }
            JumpObjectMotionToStart(w);
            SetMotionReverse(w, nv);
        }
    }
    return s + 0x26538;
}
