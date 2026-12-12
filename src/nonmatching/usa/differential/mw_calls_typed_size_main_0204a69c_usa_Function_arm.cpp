/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadMicrogameArchiveEntry_021e0270 target_021e0270
#define LoadSaveRecordSlot target_021ea050
#define GetMenuEntryStatus target_0202a48c
#define SetMenuEntryStatus target_0202a478
#define CallSceneManagerFunc0202fee4_021e029c target_021e029c
#define LoadMicrogameArchiveEntry_021ea0c0 target_021ea0c0
#define GetLatestDate target_0202d3c4
#define CallSceneManagerFunc0202fec0 target_021ea0a0
#define SetDailyRecordEntry target_0202a688
#define DynamicCast target_020b6384
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define WriteCanvasToEditTarget target_021f51f4
#define DrawPromptWindowFrame target_021ea640
#define OpenScriptTextWindow target_021ebde8
#define CopyObjectRuleActionToSave target_021e02bc
#define CopyMicrogameObjectData target_021ff720
#define CallSceneManagerFunc02030260 target_021e0250
#define CommitSaveWithWorkerSync target_0202c25c
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define DestructImageBuffer target_01ff81fc
#define DrawScaledObjectFrame target_0202ce24
#define CopyObjectFrameTilesToCanvas target_0202cf38
#define GetSceneRecordProgress target_0202a4b4
#define SetSceneRecordProgress target_0202a4a0
#define NextMicrogameRandomValue target_01ff8024
#define GenerateRecordPreviewAndCode target_020307fc
#define IncrementSaveCountersAndUpdate target_0202b3e8
#define SetWidgetByteA6DIfPrimary target_0202a4c8
#define ProcessDeviceEntryAndWait target_0202c288
#define InitEditorDefaultState target_021ed180
#define FreeSaveDataBuffer target_0202b2c0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

#define U8(b, o) (*(u8 *)((u8 *)(b) + (o)))
#define U32(b, o) (*(u32 *)((u8 *)(b) + (o)))
#define S32(b, o) (*(s32 *)((u8 *)(b) + (o)))
#define S16(b, o) (*(s16 *)((u8 *)(b) + (o)))

extern "C" u8 target_020c0544[], target_020c27f8[], target_020c27c8[], target_020c2840[];
extern "C" u8 target_020c27b0[], target_020c27e0[], target_020c2798[], target_020c2828[];
extern "C" u8 target_021cc990[], target_021cc99c[], target_021a4d24[], target_021a2d24[];
extern "C" u8 target_021cad24[], target_020b83c8[], target_020b8398[], target_021b5df3[];
extern "C" u8 target_01ffe200[];
extern "C" u32 target_021a5850;
extern "C" void *target_021cb850;

extern "C" void *DynamicCast(void *, void *, void *, int);
extern "C" void ResolveScriptVariableOperandU8(void *, u8 *, void *);
extern "C" void WriteCanvasToEditTarget(void *);
extern "C" void DrawPromptWindowFrame(void *);
extern "C" void OpenScriptTextWindow(void *, int);
extern "C" void CopyObjectRuleActionToSave(void *, int, int, int);
extern "C" void CallSceneManagerFunc0202fee4_021e029c(void *);
extern "C" void CopyMicrogameObjectData(void *, int);
extern "C" void LoadMicrogameArchiveEntry_021e0270(void *, int, int);
extern "C" void CallSceneManagerFunc02030260(void *);
extern "C" void LoadSaveRecordSlot(void *, int);
extern "C" void target_021ea080(void *);
extern "C" void CallSceneManagerFunc0202fec0(void *);
extern "C" void LoadMicrogameArchiveEntry_021ea0c0(void *, int, int);
extern "C" void target_021ea0ec(void *);
extern "C" int GetMenuEntryStatus(void *, int, int);
extern "C" void SetMenuEntryStatus(void *, int, int, int);
extern "C" void CommitSaveWithWorkerSync(void *);
extern "C" void ConstructImageBuffer(void *);
extern "C" void InitCanvasSurface(void *, int, int);
extern "C" void FillBufferRange(void *, int);
extern "C" void DestructImageBuffer(void *);
extern "C" void DrawScaledObjectFrame(void *, void *, int, int, int, int, int, int, int, int);
extern "C" void CopyObjectFrameTilesToCanvas(void *, void *, int, int, int, int, int);
extern "C" int GetLatestDate(void);
extern "C" void SetDailyRecordEntry(void *, int, int, int);
extern "C" int GetSceneRecordProgress(void *, int, int);
extern "C" void SetSceneRecordProgress(void *, int, int, int);
extern "C" int NextMicrogameRandomValue(void *);
extern "C" void GenerateRecordPreviewAndCode(u32, u32, int, int);
extern "C" void IncrementSaveCountersAndUpdate(void *);
extern "C" void SetWidgetByteA6DIfPrimary(void *, int, int, int);
extern "C" void ProcessDeviceEntryAndWait(void *, int, int);
extern "C" void InitEditorDefaultState(void *);
extern "C" void FreeSaveDataBuffer(void *);

#pragma always_inline on
static inline void *CAST(void *q, void *t)
{
    if (q)
        q = DynamicCast(q, target_020c0544, t, -1);
    return q;
}
#pragma always_inline off
#define Commit(v) { U8(target_021cad24, 0xb08) = (v); if (U8(target_021cad24, 0xb08)) CommitSaveWithWorkerSync(target_021a2d24); }

struct Save {
    u8 pad0[0x6c8];
    u32 f6c8;
    u8 pad1[0x2a82 - 0x6cc];
    u8 f2a82;
    u8 pad2[0x2b1d - 0x2a83];
    u8 f2b1d, f2b1e, f2b1f;
    u8 pad3[0x2b2c - 0x2b20];
    u32 f2b2c;
    u8 pad4[0x2c31 - 0x2b30];
    u8 f2c31;
};

extern "C" int main_0204a69c_usa_Function(u8 *self)
{
    u8 flag;
    u32 buf[10];
    void *p;
    Save *base;
    int i;

    if (self[0xd5] != 0)
        goto end;
    flag = 0;
    ResolveScriptVariableOperandU8(self, &flag, target_021cc99c);
    p = CAST(*(void **)(self + 8), target_020c27f8);
    if (p)
        WriteCanvasToEditTarget(p);
    p = CAST(*(void **)(self + 8), target_020c27c8);
    if (p) {
        DrawPromptWindowFrame(p);
        OpenScriptTextWindow(p, 0);
    }
    p = CAST(*(void **)(self + 8), target_020c2840);
    if (p)
        U8(p, 0x22458) = 0;

    switch (S32(target_021cc990, 0xd0)) {
    case 4:
        p = CAST(*(void **)(self + 8), target_020c27b0);
        if (p) {
            CopyObjectRuleActionToSave(p, 0, 1, 2);
            CallSceneManagerFunc0202fee4_021e029c(p);
        }
        break;
    case 7:
        p = CAST(*(void **)(self + 8), target_020c27e0);
        if (p)
            CopyMicrogameObjectData(p, 1);
        break;
    case 10:
        p = CAST(*(void **)(self + 8), target_020c27b0);
        if (p) {
            LoadMicrogameArchiveEntry_021e0270(p, 0, 2);
            LoadMicrogameArchiveEntry_021e0270(p, 1, 0);
            LoadMicrogameArchiveEntry_021e0270(p, 1, 1);
            CallSceneManagerFunc02030260(p);
            CallSceneManagerFunc0202fee4_021e029c(p);
        }
        break;
    case 11:
        p = CAST(*(void **)(self + 8), target_020c27b0);
        if (p) {
            LoadMicrogameArchiveEntry_021e0270(p, 0, 2);
            LoadMicrogameArchiveEntry_021e0270(p, 1, 1);
            CallSceneManagerFunc0202fee4_021e029c(p);
        }
        break;
    case 12:
        p = CAST(*(void **)(self + 8), target_020c27b0);
        if (p)
            LoadMicrogameArchiveEntry_021e0270(p, 1, 1);
        break;
    case 15:
        p = CAST(*(void **)(self + 8), target_020c2798);
        if (p) {
            LoadSaveRecordSlot(p, 0);
            LoadSaveRecordSlot(p, 1);
            LoadSaveRecordSlot(p, 2);
            target_021ea080(p);
            CallSceneManagerFunc0202fec0(p);
        }
        break;
    case 16:
    case 17:
        p = CAST(*(void **)(self + 8), target_020c2798);
        if (p) {
            LoadSaveRecordSlot(p, 2);
            CallSceneManagerFunc0202fec0(p);
        }
        break;
    case 18:
        p = CAST(*(void **)(self + 8), target_020c2798);
        if (p) {
            LoadSaveRecordSlot(p, 2);
            LoadMicrogameArchiveEntry_021ea0c0(p, 0, 1);
            LoadMicrogameArchiveEntry_021ea0c0(p, 2, 0);
            LoadMicrogameArchiveEntry_021ea0c0(p, 2, 1);
            target_021ea0ec(p);
        }
        break;
    case 19:
        p = CAST(*(void **)(self + 8), target_020c2798);
        if (p)
            target_021ea0ec(p);
        break;
    case 0x41:
        base = (Save *)target_021a2d24;
        if (U8(target_021a4d24, 0xa82) == 0) {
            base->f2a82 = 1;
            for (i = 0; i < 0x12; i++) {
                if (!GetMenuEntryStatus(base, 0, i))
                    SetMenuEntryStatus(base, 0, i, 3);
            }
            if (!GetMenuEntryStatus(base, 0, 0x5a))
                SetMenuEntryStatus(base, 0, 0x5a, 3);
        }
        base->f2b2c |= 0x2000;
        Commit(1)
        break;
    case 0x42:
        target_021a5850 |= 0x4000;
        Commit(1)
        break;
    case 0x43:
        if (flag == 0) {
            u8 *tbl = target_020b83c8;
            ConstructImageBuffer(buf);
            InitCanvasSurface(buf, 8, 8);
            FillBufferRange(buf, 0);
            void **gp = &target_021cb850; DrawScaledObjectFrame(*gp, buf, 0, 0, 0, 0, 0, 0x40, 0x40, 1);
            for (int j = 0; j < 9; j++) {
                u8 *e = tbl + j * 16;
                if (S32(e, 0x18) >= 0)
                    CopyObjectFrameTilesToCanvas(*gp, buf, S32(e, 0x18), S32(e, 0x1c),
                                    S32(e, 0x20), S16(e, 0x24), S16(e, 0x26));
            }
            DestructImageBuffer(buf);
        } else {
            u32 a, b;
            int c;
            base = (Save *)target_021a2d24;
            if (U8(target_021a4d24, 0xc31) == 0)
                base->f2c31 = 1;
            if (!GetMenuEntryStatus(base, 1, 0)) {
                base->f2c31 = 5;
                SetMenuEntryStatus(base, 1, 0, 1);
                SetDailyRecordEntry(base, 1, 0, GetLatestDate());
            }
            if (!GetMenuEntryStatus(base, 2, 0)) {
                for (i = 0; i < 0x5a; i += 0x12) {
                    SetMenuEntryStatus(base, 2, i, 1);
                    SetDailyRecordEntry(base, 2, i, GetLatestDate());
                }
            }
            if (base->f2b1d == 0)
                base->f2b1d = 1;
            if (base->f2b1e == 0)
                base->f2b1e = 1;
            if (base->f2b1f == 0)
                base->f2b1f = 1;
            if (!GetSceneRecordProgress(base, 0, 0))
                SetSceneRecordProgress(base, 0, 0, 1);
            base->f2b2c |= 0x8000;
            a = base->f6c8;
            b = U32(target_021cad24, 0xb2c);
            c = NextMicrogameRandomValue(target_01ffe200);
            GenerateRecordPreviewAndCode(b, a, c, GetLatestDate());
            {
                s8 *src = *(s8 **)(target_020b8398 + 0x18);
                u8 *dst = target_021b5df3;
                for (i = 0; i < 4; i++)
                    *dst++ = src[i];
            }
            IncrementSaveCountersAndUpdate(target_021a2d24);
            SetWidgetByteA6DIfPrimary(target_021a2d24, 0, 0, 3);
            ProcessDeviceEntryAndWait(target_021a2d24, 0, 0);
            Commit(1)
            p = CAST(*(void **)(self + 8), target_020c2828);
            if (p)
                InitEditorDefaultState(p);
        }
        break;
    }
    FreeSaveDataBuffer(target_021a2d24);
end:
    return 0;
}
