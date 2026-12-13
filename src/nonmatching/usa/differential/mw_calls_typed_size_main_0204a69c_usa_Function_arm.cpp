/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gSaveManager target_021a2d24
#define RestoreEditedRule target_021e0270
#define LoadSaveRecordSlot target_021ea050
#define GetItemStatus target_0202a48c
#define SetItemStatus target_0202a478
#define gSaveManagerHigh target_021cad24
#define CallSceneManagerFunc0202fee4_021e029c target_021e029c
#define LoadMicrogameArchiveEntry_021ea0c0 target_021ea0c0
#define GetLatestDate target_0202d3c4
#define CopyWorkGameRules target_021ea0a0
#define SetDailyRecordEntry target_0202a688
#define gTutorialScript target_021cc990
#define gRandom target_01ffe200
#define gSaveFlags target_021a5850
#define gSaveWriteRecord target_021cb850
#define DynamicCast target_020b6384
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define WriteCanvasToEditTarget target_021f51f4
#define LoadUpperScoreBackground target_021ea640
#define OpenScriptTextWindow target_021ebde8
#define RestoreEditedRuleAction target_021e02bc
#define CopyMicrogameObjectData target_021ff720
#define CallSceneManagerFunc02030260 target_021e0250
#define CommitSaveWithWorkerSync target_0202c25c
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define DestructImageBuffer target_01ff81fc
#define DrawScaledObjectFrame target_0202ce24
#define CopyObjectFrameTilesToCanvas target_0202cf38
#define GetLessonProgress target_0202a4b4
#define SetSceneRecordProgress target_0202a4a0
#define NextMicrogameRandomValue target_01ff8024
#define GenerateRecordPreviewAndCode target_020307fc
#define IncrementSaveCountersAndUpdate target_0202b3e8
#define SetWidgetByteA6DIfPrimary target_0202a4c8
#define SaveCreationToSlotAndWait target_0202c288
#define InitEditorDefaultState target_021ed180
#define FreeSaveDataBuffer target_0202b2c0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

#define U8(b, o) (*(u8 *)((u8 *)(b) + (o)))
#define U32(b, o) (*(u32 *)((u8 *)(b) + (o)))
#define S32(b, o) (*(s32 *)((u8 *)(b) + (o)))
#define S16(b, o) (*(s16 *)((u8 *)(b) + (o)))

extern "C" u8 target_020c0544[], target_020c27f8[], target_020c27c8[], target_020c2840[];
extern "C" u8 target_020c27b0[], target_020c27e0[], target_020c2798[], target_020c2828[];
extern "C" u8 gTutorialScript[], target_021cc99c[], target_021a4d24[], gSaveManager[];
extern "C" u8 gSaveManagerHigh[], target_020b83c8[], target_020b8398[], target_021b5df3[];
extern "C" u8 gRandom[];
extern "C" u32 gSaveFlags;
extern "C" void *gSaveWriteRecord;

extern "C" void *DynamicCast(void *, void *, void *, int);
extern "C" void ResolveScriptVariableOperandU8(void *, u8 *, void *);
extern "C" void WriteCanvasToEditTarget(void *);
extern "C" void LoadUpperScoreBackground(void *);
extern "C" void OpenScriptTextWindow(void *, int);
extern "C" void RestoreEditedRuleAction(void *, int, int, int);
extern "C" void CallSceneManagerFunc0202fee4_021e029c(void *);
extern "C" void CopyMicrogameObjectData(void *, int);
extern "C" void RestoreEditedRule(void *, int, int);
extern "C" void CallSceneManagerFunc02030260(void *);
extern "C" void LoadSaveRecordSlot(void *, int);
extern "C" void target_021ea080(void *);
extern "C" void CopyWorkGameRules(void *);
extern "C" void LoadMicrogameArchiveEntry_021ea0c0(void *, int, int);
extern "C" void target_021ea0ec(void *);
extern "C" int GetItemStatus(void *, int, int);
extern "C" void SetItemStatus(void *, int, int, int);
extern "C" void CommitSaveWithWorkerSync(void *);
extern "C" void ConstructImageBuffer(void *);
extern "C" void InitCanvasSurface(void *, int, int);
extern "C" void FillCanvas(void *, int);
extern "C" void DestructImageBuffer(void *);
extern "C" void DrawScaledObjectFrame(void *, void *, int, int, int, int, int, int, int, int);
extern "C" void CopyObjectFrameTilesToCanvas(void *, void *, int, int, int, int, int);
extern "C" int GetLatestDate(void);
extern "C" void SetDailyRecordEntry(void *, int, int, int);
extern "C" int GetLessonProgress(void *, int, int);
extern "C" void SetSceneRecordProgress(void *, int, int, int);
extern "C" int NextMicrogameRandomValue(void *);
extern "C" void GenerateRecordPreviewAndCode(u32, u32, int, int);
extern "C" void IncrementSaveCountersAndUpdate(void *);
extern "C" void SetWidgetByteA6DIfPrimary(void *, int, int, int);
extern "C" void SaveCreationToSlotAndWait(void *, int, int);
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
#define Commit(v) { U8(gSaveManagerHigh, 0xb08) = (v); if (U8(gSaveManagerHigh, 0xb08)) CommitSaveWithWorkerSync(gSaveManager); }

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
        LoadUpperScoreBackground(p);
        OpenScriptTextWindow(p, 0);
    }
    p = CAST(*(void **)(self + 8), target_020c2840);
    if (p)
        U8(p, 0x22458) = 0;

    switch (S32(gTutorialScript, 0xd0)) {
    case 4:
        p = CAST(*(void **)(self + 8), target_020c27b0);
        if (p) {
            RestoreEditedRuleAction(p, 0, 1, 2);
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
            RestoreEditedRule(p, 0, 2);
            RestoreEditedRule(p, 1, 0);
            RestoreEditedRule(p, 1, 1);
            CallSceneManagerFunc02030260(p);
            CallSceneManagerFunc0202fee4_021e029c(p);
        }
        break;
    case 11:
        p = CAST(*(void **)(self + 8), target_020c27b0);
        if (p) {
            RestoreEditedRule(p, 0, 2);
            RestoreEditedRule(p, 1, 1);
            CallSceneManagerFunc0202fee4_021e029c(p);
        }
        break;
    case 12:
        p = CAST(*(void **)(self + 8), target_020c27b0);
        if (p)
            RestoreEditedRule(p, 1, 1);
        break;
    case 15:
        p = CAST(*(void **)(self + 8), target_020c2798);
        if (p) {
            LoadSaveRecordSlot(p, 0);
            LoadSaveRecordSlot(p, 1);
            LoadSaveRecordSlot(p, 2);
            target_021ea080(p);
            CopyWorkGameRules(p);
        }
        break;
    case 16:
    case 17:
        p = CAST(*(void **)(self + 8), target_020c2798);
        if (p) {
            LoadSaveRecordSlot(p, 2);
            CopyWorkGameRules(p);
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
        base = (Save *)gSaveManager;
        if (U8(target_021a4d24, 0xa82) == 0) {
            base->f2a82 = 1;
            for (i = 0; i < 0x12; i++) {
                if (!GetItemStatus(base, 0, i))
                    SetItemStatus(base, 0, i, 3);
            }
            if (!GetItemStatus(base, 0, 0x5a))
                SetItemStatus(base, 0, 0x5a, 3);
        }
        base->f2b2c |= 0x2000;
        Commit(1)
        break;
    case 0x42:
        gSaveFlags |= 0x4000;
        Commit(1)
        break;
    case 0x43:
        if (flag == 0) {
            u8 *tbl = target_020b83c8;
            ConstructImageBuffer(buf);
            InitCanvasSurface(buf, 8, 8);
            FillCanvas(buf, 0);
            void **gp = &gSaveWriteRecord; DrawScaledObjectFrame(*gp, buf, 0, 0, 0, 0, 0, 0x40, 0x40, 1);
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
            base = (Save *)gSaveManager;
            if (U8(target_021a4d24, 0xc31) == 0)
                base->f2c31 = 1;
            if (!GetItemStatus(base, 1, 0)) {
                base->f2c31 = 5;
                SetItemStatus(base, 1, 0, 1);
                SetDailyRecordEntry(base, 1, 0, GetLatestDate());
            }
            if (!GetItemStatus(base, 2, 0)) {
                for (i = 0; i < 0x5a; i += 0x12) {
                    SetItemStatus(base, 2, i, 1);
                    SetDailyRecordEntry(base, 2, i, GetLatestDate());
                }
            }
            if (base->f2b1d == 0)
                base->f2b1d = 1;
            if (base->f2b1e == 0)
                base->f2b1e = 1;
            if (base->f2b1f == 0)
                base->f2b1f = 1;
            if (!GetLessonProgress(base, 0, 0))
                SetSceneRecordProgress(base, 0, 0, 1);
            base->f2b2c |= 0x8000;
            a = base->f6c8;
            b = U32(gSaveManagerHigh, 0xb2c);
            c = NextMicrogameRandomValue(gRandom);
            GenerateRecordPreviewAndCode(b, a, c, GetLatestDate());
            {
                s8 *src = *(s8 **)(target_020b8398 + 0x18);
                u8 *dst = target_021b5df3;
                for (i = 0; i < 4; i++)
                    *dst++ = src[i];
            }
            IncrementSaveCountersAndUpdate(gSaveManager);
            SetWidgetByteA6DIfPrimary(gSaveManager, 0, 0, 3);
            SaveCreationToSlotAndWait(gSaveManager, 0, 0);
            Commit(1)
            p = CAST(*(void **)(self + 8), target_020c2828);
            if (p)
                InitEditorDefaultState(p);
        }
        break;
    }
    FreeSaveDataBuffer(gSaveManager);
end:
    return 0;
}
