/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSaveArchiveResource main_0202b670_usa_Function
#define ReadCardFileWithRetry target_0202b578
#define LookupSaveArchiveTable0 target_0202d188
#define LookupModeTableA target_0202d284
#define MemCopy32 target_020955c4
#define StartCardReadThread target_02006ec8
#define ReadDeviceDataWithRetry target_02006d1c
#define LoadTwoResources target_0200136c
#define LookupSaveArchiveTable1 target_0202d1dc
#define LookupSaveArchiveTable2 target_0202d230
#define LookupModeTableB target_0202d2b0
#define GetSaveBlockOffset target_020285b4
#define ValidateRecordChecksum target_0202d95c
#define IsValidArchiveHeader target_0202da58
#define UpdateTileCellData target_02028b90
#define ClearBuffer100 target_0202d760
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

#define AT(type, base, off) (*(type *)((u8 *)(base) + (off)))

extern "C" {
extern u8 target_020c0e00[];
extern u8 target_0219f920[];
void LoadTwoResources(void *a);
u32 LookupSaveArchiveTable0(u32 a, u32 b);
u32 LookupSaveArchiveTable1(u32 a, u32 b);
u32 LookupSaveArchiveTable2(u32 a, u32 b);
u32 LookupModeTableA(u32 a, u32 b);
u32 LookupModeTableB(u32 a, u32 b);
void ReadCardFileWithRetry(void *self, u8 *buf, u32 a, u32 b, u32 c, u32 d, u32 e);
void MemCopy32(void *dst, void *src, u32 size);
u32 GetSaveBlockOffset(u32 a, u32 b);
void StartCardReadThread(void *obj, u32 a, void *b, u32 c);
void ReadDeviceDataWithRetry(void *obj, u32 a, void *b, u32 c);
s32 ValidateRecordChecksum(void *buf, u32 a);
s32 IsValidArchiveHeader(void *buf);
void UpdateTileCellData(u8 *a, u32 b, u32 c, void *d);
void ClearBuffer100(void *buf);
}

#pragma always_inline on
struct State { u8 pad[0x28b0c]; u32 a, kind, b, busy; };
#define S(p) ((State *)(p))
struct Sub16 { u32 v[4]; };
struct Rec {
    u16 f00, f02;
    u32 f04;
    u8 f08[8];
    u32 f10, f14, f18;
    u8 f1c[0x19];
    u8 f35[0x13];
    u8 f48[0x13];
    u8 f5b[0x49];
    u8 fa4, fa5, fa6, fa7, fa8, fa9, faa;
    u16 fac, fae;
    u16 fb0[12];
    u16 fc8, fca, fcc;
    u8 fce;
    u8 fcf[4];
    u32 fd4;
    u16 fd8;
    u8 fda[6];
    u16 fe0;
    u32 fe4;
    u8 fe8, fe9;
    u16 fea, fec, fee;
    Sub16 ff0;
};

struct Inner { u8 pad[0x23000]; Rec recs[16]; };

static inline void SetBusy(u8 *self) { S(self)->busy = 2; }

#define LOAD_AND_CHECK()                                                                  x = GetSaveBlockOffset(a, idx & 0xff);                                                   if (direct) {                                                                             SetBusy(self);                                                           if (small) {                                                                              StartCardReadThread(target_0219f920, x, buf, size);                                   } else {                                                                                  StartCardReadThread(target_0219f920, x + 0x100, buf + 0x100, size - 0x100);           }                                                                                 } else {                                                                                  if (small) {                                                                              ReadDeviceDataWithRetry(target_0219f920, x, buf, size);                                   } else {                                                                                  ReadDeviceDataWithRetry(target_0219f920, x + 0x100, buf + 0x100, size - 0x100);           }                                                                                 }                                                                                     if (ValidateRecordChecksum(buf, 0) != 0 && IsValidArchiveHeader(buf) != 0) {                          return;                                                                           }

extern "C" void LoadSaveArchiveResource(u8 *self, u8 *buf, u32 a, u32 kind, u32 b, u16 flags,
                                           u8 small, u32 size, u8 direct, u8 *data) {
    u32 x;
    s32 idx;

    LoadTwoResources(target_020c0e00);
    S(self)->a = a;
    S(self)->kind = kind;
    S(self)->b = b;
    if (AT(s32, self, 0x28b18) != 0) {
        return;
    }
    switch (kind) {
    case 1:
        if ((data + a * 0x5f + b)[0x950] == 0) {
            return;
        }
        x = LookupSaveArchiveTable0(a, b);
        ReadCardFileWithRetry(self, buf, a, x, small, size, direct);
        return;
    case 4:
        x = LookupSaveArchiveTable1(a, b);
        ReadCardFileWithRetry(self, buf, a, x, small, size, direct);
        return;
    case 5:
        x = LookupSaveArchiveTable2(a, b);
        ReadCardFileWithRetry(self, buf, a, x, small, size, direct);
        return;
    case 7:
        x = LookupModeTableA(a, b);
        ReadCardFileWithRetry(self, buf, a, x, small, size, direct);
        return;
    case 8:
        x = LookupModeTableB(a, b);
        ReadCardFileWithRetry(self, buf, a, x, small, size, direct);
        return;
    case 0:
    case 3:
    case 10:
        idx = (flags & 0xff) - 1;
        switch (flags & 0xf000) {
        case 0xe000:
            if (small) {
                MemCopy32(self + 0x13000, buf, size);
            } else {
                MemCopy32(((u8 (*)[0x100])(self + 0x13000))[1], buf + 0x100, size - 0x100);
            }
            return;
        case 0xc000:
            if (idx == -1) {
                return;
            }
            x = LookupSaveArchiveTable0(a, idx);
            ReadCardFileWithRetry(self, buf, a, x, small, size, direct);
            return;
        case 0xb000:
            if (idx == -1) {
                return;
            }
            x = LookupModeTableA(a, idx);
            ReadCardFileWithRetry(self, buf, a, x, small, size, direct);
            return;
        }
        if (idx == -1) {
            return;
        }
        LOAD_AND_CHECK()
        switch (kind) {
        case 10:
            ((u16 *)(data + a * 4) + b)[0x36a] = 0;
            break;
        case 0: {
            u16 *slot = (u16 *)(data + a * 0xb6) + b + 0x300;
            slot[0x70] = 0;
            UpdateTileCellData(data, a, b, slot);
            break;
        }
        case 3:
            ((u16 *)(data + a * 6) + b)[0x49f] = 0;
            break;
        }
        ClearBuffer100(buf);
        return;
    case 6:
        idx = (flags & 0xff) - 1;
        if (idx == -1) {
            return;
        }
        LOAD_AND_CHECK()
        if (a != 0) {
            return;
        }
        ((u16 *)data + b)[0x481] = 0;
        return;
    case 2:
        {
            Rec *src = (Rec *)(self + 0x23004) + b;
            *(Rec *)buf = *src;
        }
        return;
    }
}
