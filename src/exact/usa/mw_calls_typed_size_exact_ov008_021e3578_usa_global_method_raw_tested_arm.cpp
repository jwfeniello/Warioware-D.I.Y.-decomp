/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadRecordSlotArchives ov008_021e3578_usa_global_method_raw
#define gSaveManager target_021a2d24
#define IsCreationFromThisSave target_0202878c
#define IsValidArchiveHeader target_0202da58
#define gBackupDevice target_0219f920
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

extern "C" s32 IsCreationFromThisSave(...);
extern "C" s32 IsValidArchiveHeader(...);

struct Global_021a2d24 {
    u8 pad[0x50];
    u32 w50;
    u16 w54;
};
extern "C" Global_021a2d24 gSaveManager;

struct Object_021a2d7a {
    void method_020956d8(s32, s32);
};
extern "C" Object_021a2d7a target_021a2d7a;
struct Object_0219f920 {
    void method_020075e0(s32);
};
extern "C" Object_0219f920 gBackupDevice;

struct Rec {
    u8 pad0[0xa5];
    u8 state;
    u8 kind;
    u8 pad1[0xda - 0xa7];
    u8 dat[0xe0 - 0xda];
    u16 h0e0;
    u8 pad2[2];
    u32 w0e4;
    u8 pad3[0xf0 - 0xe8];
    u8 obj[0xea6c - 0xf0];
    u32 x;
    u32 y;
    u32 z;
    u16 a;
    u16 b;
    u8 pad4[0x10000 - 0xea7c];
};

struct Self {
    u8 pad[0x24c8];
    Rec recs[2];
};

extern "C" void LoadRecordSlotArchives(Self *self)
{
    for (int i = 0; i < 2; i++) {
        Rec *r = &self->recs[i];
        if (IsValidArchiveHeader(r) == 0) {
            continue;
        }
        int flag = 0;
        switch (r->state) {
        case 1:
        case 2:
        case 3:
        case 4:
            flag = 1;
            break;
        case 0:
        case 5:
            if (r->kind == 8) {
                flag = 1;
                break;
            }
            if (IsCreationFromThisSave(&gSaveManager, r, 1) != 0) {
                break;
            }
            {
                u32 a = r->a;
                u32 b = r->b;
                if (b >= 0x320) {
                    b = 0x320;
                }
                if ((s32)(a + b) <= 0x320) {
                    r->a = a >> 1;
                    r->b = b >> 1;
                } else {
                    r->a = 200;
                    r->b = 200;
                }
                u32 x = r->x < 0x9e340 ? r->x : 0x9e340;
                u32 y = r->y < 0x34bc0 ? r->y : 0x34bc0;
                u32 z = r->z < 0x9e340 ? r->z : 0x9e340;
                if (x > 0x9e340) x = 0x9e340;
                if (y > 0x34bc0) y = 0x34bc0;
                if (z > 0x9e340) z = 0x9e340;
                r->x = x >> 1;
                r->y = y >> 1;
                r->z = z >> 1;
            }
            break;
        }
        if (flag) {
            r->b = 0x50;
            r->a = 0x50;
            r->x = 0xfd20;
            r->y = 0x5460;
            r->z = 0xfd20;
            r->state = 0;
        }
        r->state = 0;
        target_021a2d7a.method_020956d8((s32)r->dat, 6);
        r->h0e0 = gSaveManager.w54;
        r->w0e4 = gSaveManager.w50;
        gBackupDevice.method_020075e0((s32)r->obj);
    }
}
