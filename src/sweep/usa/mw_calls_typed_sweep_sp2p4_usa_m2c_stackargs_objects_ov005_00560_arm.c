/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResumeTransferPromptWhenIdle ov005_021fa304_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gNoCallback target_020bfc00
#define MarkTransferPromptRequestAndCheckIdle target_021fc1d8
#define SetTransferPromptCallback target_021fc004
#define FinishTransferPromptAndSave target_021fc4c8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK target_02205888;
extern s32 target_021a2b80;
s32 MarkTransferPromptRequestAndCheckIdle();
void SetTransferPromptCallback();
void FinishTransferPromptAndSave();

void ResumeTransferPromptWhenIdle(void *arg0) {
    if ((MarkTransferPromptRequestAndCheckIdle() != 0) && (M2C_FIELD(arg0, u8 *, 0x2551) != 0)) {
        M2C_FIELD(arg0, u8 *, 0x264C) = (u8) (M2C_FIELD(arg0, u8 *, 0x264C) & ~0x80);
        SetTransferPromptCallback(arg0, 0, M2C_FIELD(&gNoCallback, const Copy2 *, 0x0));
        FinishTransferPromptAndSave(arg0, target_021a2b80, M2C_FIELD(&target_02205888, const Copy2 *, 0x0));
    }
}

