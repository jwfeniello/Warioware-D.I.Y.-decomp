/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepBlendFade ov030_02242ab8_usa_StepBlendFade
#define SetBlendFadeBrightness target_02091460
#define FX_DivS32 target_0208f7e8
#define DWCi_TSKlDelete target_02244c28
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;

// Fade state stepped once per frame.
struct Fade {
    u8 pad0[4];
    s16 frame;
    u16 duration;
    u8 mode;
    u8 active;
};

struct FadeTable {
    s8 finalLevel[4];
    u8 flags[4];
};

extern "C" {
extern FadeTable target_0224efec;
extern Fade *target_022557e0;
int FX_DivS32(int, int);
void SetBlendFadeBrightness(volatile void *, int);
void DWCi_TSKlDelete(int, int);
}

#pragma optimize_for_size off
extern "C" void StepBlendFade(int owner, Fade *fade) {
    FadeTable table;
    table.flags[0] = target_0224efec.flags[0];
    table.flags[1] = target_0224efec.flags[1];
    table.flags[2] = target_0224efec.flags[2];
    table.flags[3] = target_0224efec.flags[3];
    table.finalLevel[0] = ((u8 *)target_0224efec.finalLevel)[0];
    table.finalLevel[1] = ((u8 *)target_0224efec.finalLevel)[1];
    table.finalLevel[2] = ((u8 *)target_0224efec.finalLevel)[2];
    table.finalLevel[3] = ((u8 *)target_0224efec.finalLevel)[3];
    fade->frame++;
    int level = FX_DivS32(fade->frame << 4, fade->duration);
    u8 flags = table.flags[fade->mode];
    if (flags & 1)
        level = 0x10 - level;
    if (flags & 0x10)
        level = -level;
    if (fade == target_022557e0)
        SetBlendFadeBrightness((volatile void *)0x4001050, level);
    else
        SetBlendFadeBrightness((volatile void *)0x4000050, level);
    if (fade->frame < fade->duration)
        return;
    if (fade == target_022557e0)
        SetBlendFadeBrightness((volatile void *)0x4001050, table.finalLevel[fade->mode]);
    else
        SetBlendFadeBrightness((volatile void *)0x4000050, table.finalLevel[fade->mode]);
    fade->active = 0;
    DWCi_TSKlDelete(1, owner);
}
