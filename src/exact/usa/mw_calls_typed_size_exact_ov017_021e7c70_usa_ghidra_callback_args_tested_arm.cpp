/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowGraphicsEditorConfirmPrompt ov017_021e7c70_usa_ghidra_callback_args
#define ClosePromptAndRestoreState target_021eca38
#define GetMessageString target_0200c3cc
#define ConfigurePromptPositions_02038a28 target_02038a28
#define gMessageBank target_021a2760
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define ActivateButtonAndPlaySound target_02037bd4
#define ApplyGraphicsSelection target_021f1dd4
#define EnableGraphicsEditorLayerFlags target_021ecac0
#define InitTextStringBuffer target_0200c034
#define FreeTextStringBuffer target_0200c05c
#define SetMessageArg target_0200c250
#define ExpandTextMarkers target_0200c084
#define GetObjectNameString target_02031018
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

struct Key {
    u32 v[2];
};

#pragma always_inline on
static inline Key KeyAdj(const Key &k)
{
    Key r;
    r.v[0] = k.v[0];
    r.v[1] = k.v[1] - 0x70;
    return r;
}

struct Table {
    u8 pad0[0x238];
    Key k238;
    u8 pad240[0x250 - 0x240];
    Key k250;
    Key k258;
    Key k260;
    Key k268;
    u8 pad270[0x4a0 - 0x270];
    Key k4a0;
    u8 pad4a8[0x4b8 - 0x4a8];
    Key k4b8;
    u8 pad4c0[0x4c8 - 0x4c0];
    Key k4c8;
};

struct Self {
    u8 pad0[0x2b00];
    u8 buf[0x1cd94 - 0x2b00];
    u32 w1cd94;
    u8 pad1cd98[0x1cdcf - 0x1cd98];
    u8 b1cdcf;
};

struct Text {
    u32 a;
    u8 *str;
    u8 rest[0x44];
};

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();

extern "C" {
s32 FinishGraphicsToolStep_021f4ea4(Self *);
void ActivateButtonAndPlaySound(Self *, u32 *, int, int, int);
void ApplyGraphicsSelection(Self *);
void EnableGraphicsEditorLayerFlags(Self *);
void ClosePromptAndRestoreState(Self *);
u8 *GetMessageString(void *, int);
void ConfigurePromptPositions_02038a28(Self *, u8 *, u8 *, int, Key, Key, Callback);
void InitTextStringBuffer(Text *);
void FreeTextStringBuffer(Text *);
void SetMessageArg(Text *, int, u32);
void ExpandTextMarkers(Text *, u8 *);
u32 GetObjectNameString(s32, s32, s32);
extern u8 gMessageBank[];
extern s32 target_021a2bcc;
extern s32 target_021a2c24;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern u32 target_021a2c94;
extern u8 target_021cad24[];
extern Table target_02202600;
}

extern "C" void ShowGraphicsEditorConfirmPrompt(Self *self, u32 *arg)
{
    Text text;

    if (FinishGraphicsToolStep_021f4ea4(self) != 0)
        return;
    ActivateButtonAndPlaySound(self, arg, self->b1cdcf, 1, 0);
    ApplyGraphicsSelection(self);
    FinishGraphicsToolStep_021f4ea4(self);
    self->w1cd94 = 0;
    if (target_021a2c24 == 1) {
        EnableGraphicsEditorLayerFlags(self);
        return;
    }
    switch (target_021a2c94) {
    case 0:
        ConfigurePromptPositions_02038a28(self, self->buf, GetMessageString(gMessageBank, 0xe0014), 0x200,
                        KeyAdj(target_02202600.k268), KeyAdj(target_02202600.k260), 0);
        ClosePromptAndRestoreState(self);
        break;
    case 3:
    case 4:
    case 5:
        ConfigurePromptPositions_02038a28(self, self->buf, GetMessageString(gMessageBank, 0xe0015), 0x200,
                        KeyAdj(target_02202600.k258), KeyAdj(target_02202600.k250), 0);
        ClosePromptAndRestoreState(self);
        break;
    case 1:
        InitTextStringBuffer(&text);
        SetMessageArg(&text, 3, GetObjectNameString(*(s32 *)(target_021cad24 + 0xb2c), target_021a2bcc, target_021a2c8c));
        ExpandTextMarkers(&text, GetMessageString(gMessageBank, 0xe001a));
        ConfigurePromptPositions_02038a28(self, self->buf, text.str, 0x200,
                        KeyAdj(target_02202600.k4c8), KeyAdj(target_02202600.k4b8), 0);
        ClosePromptAndRestoreState(self);
        FreeTextStringBuffer(&text);
        break;
    case 2:
        ConfigurePromptPositions_02038a28(self, self->buf, GetMessageString(gMessageBank, target_021a2c88 + 0xe0016), 0x200,
                        KeyAdj(target_02202600.k238), KeyAdj(target_02202600.k4a0), 0);
        ClosePromptAndRestoreState(self);
        break;
    }
}
