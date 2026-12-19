/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSongOverviewMarks ov012_021e914c_usa_DrawSongStepMasks_v0
#define gSaveManagerHigh target_021cad24
#define SetSpriteAnimationIndex target_0200aa2c
#define gSaveWriteRecord target_021cb850
/* NAMES END */
typedef unsigned char u8;

struct Save {
    u8 pad[0xb961];
    signed char melody[4][8][4], drums[4][8][4];
};

struct Widget {
    u8 before[200], image[168];
};

extern "C" {
extern Save *gSaveWriteRecord;
extern u8 gSaveManagerHigh[];
extern short target_021ea19c[];
void SetSpriteAnimationIndex(u8 *, short);
}

extern "C" void UpdateSongOverviewMarks(u8 *scene) {
    int bar;
    int track;
    for (bar = 0; bar < 8; bar++) {
        for (track = 0; track < 4; track++) {
            int mask = 0;
            for (int step = 3; step >= 0; step--) {
                mask <<= 1;
                if ((*((Save **)(gSaveManagerHigh + 0xb2c)))->melody[track][bar][step] != -1)
                    mask |= 1;
            }
            SetSpriteAnimationIndex(((Widget *)(scene + 0x1152c))[bar + (track * 8 + 4)].image,
                                    mask + target_021ea19c[track]);
        }
        int mask = 0;
        for (int step = 3; step >= 0; step--) {
            int drum = 0;
            mask <<= 1;
            for (; drum < 4; drum++)
                if ((*((Save **)(gSaveManagerHigh + 0xb2c)))->drums[drum][bar][step] != -1)
                    break;
            if (drum != 4)
                mask |= 1;
        }
        SetSpriteAnimationIndex(((Widget *)(scene + 0x1152c))[bar + 36].image, mask + 353);
    }
}
