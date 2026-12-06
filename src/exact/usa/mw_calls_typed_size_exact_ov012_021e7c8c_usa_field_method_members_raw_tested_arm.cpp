typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

extern "C" {
s32 target_02030914(void *);
s32 target_02030964(void *, s32);
s32 target_020309f4(void *, s32);
s32 target_02030a34(void *, s32, s32);
s32 target_02030a98(void *);
s32 target_0203137c(void *);
u16 target_02031188(void *, s32);
u16 target_0203135c(void *);
u8 *target_020315e4(void *);
s32 target_021e9de8(u8 *);
s32 target_021e9e10(u8 *);
s32 target_021e9e64(u8 *, s32);
s32 target_021e9ebc(u8 *);
s32 target_021e9f10(u8 *);
s32 target_021e9f64(u8 *);
s32 target_021e9fb8(u8 *);
s32 target_021e9ffc(u8 *);
void target_0200ea20(void *, s32);
void target_02011960(void *, s32, s32);
void target_021e9768(u8 *);
extern s32 target_021a2bd4;
extern s32 target_021a2c24;
extern s32 target_021a2ca4;
extern s32 target_021a2ca8;
extern u8 target_021cad24[];
extern void *target_021cb850;
}

#define SHOW(off, v) target_0200ea20(self + (off), (v))
#define ANIM(off, v) target_02011960(self + (off), 0, (v))
#define SAVE (*(void **)(target_021cad24 + 0xb2c))

extern "C" void ov012_021e7c8c_usa_field_method_members_raw(u8 *self)
{
    s32 v;

    SHOW(0x382c, 1);
    SHOW(0x3a74, 1);
    SHOW(0x3be4, 1);
    ANIM(0x3a74, target_021a2c24 == 1 ? 2 : 0);
    ANIM(0x3e2c, target_021a2c24 == 1 ? 2 : 0);
    switch (*(s16 *)(self + 0x296a)) {
    case 0:
        if (target_021a2ca8 == 0) {
            if (target_02030914(SAVE) == 0 && target_021e9e10(self) == 0)
                v = 1;
            else
                v = 0;
            SHOW(0x35e4, v);
            SHOW(0x399c, v == 0);
            SHOW(0x3d54, 0);
            ANIM(0x36bc, 0);
            ANIM(0x382c, 0);
            if (target_021e9e10(self) != 0) {
                ANIM(0x3a74, 2);
                SHOW(0x3be4, 0);
            }
        } else {
            v = 0;
            void **sv = &target_021cb850;
            if (target_02030964(*sv, target_021a2ca8 - 1) == 0) {
                if (target_021e9e64(self, target_021a2ca8 - 1) == 0)
                    v = 1;
            }
            SHOW(0x35e4, v);
            SHOW(0x399c, 0);
            SHOW(0x3d54, v == 0);
            SHOW(0x410c, 1);
            v = target_0203137c(*sv) != 0xf;
            if (v)
                v = target_021e9de8(self) == 0 ? 1 : 0;
            SHOW(0x3f9c, v);
            SHOW(0x427c, 1);
            ANIM(0x36bc, target_0203135c(*sv) != 0 ? 0 : 2);
            ANIM(0x382c, target_0203135c(*sv) != 0 ? 0 : 2);
            ANIM(0x410c, target_02030a34(*sv, target_021a2ca8 - 1, 0) != 0 ? 2 : 0);
            {
                void *save = *sv;
                u16 need = target_02031188(save, target_021a2ca8 - 1);
                int ok = need <= target_0203135c(save);
                ANIM(0x3f9c, ok ? 0 : 2);
            }
            if (target_021e9e64(self, target_021a2ca8 - 1) != 0) {
                ANIM(0x3e2c, 2);
                SHOW(0x3f9c, 0);
                SHOW(0x410c, 0);
                SHOW(0x427c, 0);
            }
        }
        break;
    case 1:
        if (target_020309f4(SAVE, 0) == 0 && target_021e9ebc(self) == 0)
            v = 1;
        else
            v = 0;
        SHOW(0x35e4, v);
        SHOW(0x399c, v == 0);
        SHOW(0x3d54, 0);
        ANIM(0x36bc, 0);
        ANIM(0x382c, 0);
        if (target_021e9ebc(self) != 0) {
            ANIM(0x3a74, 2);
            SHOW(0x3be4, 0);
        }
        break;
    case 2:
        if (target_021a2ca4 == 0) {
            void **sv = &target_021cb850;
            v = target_02030a98(*sv) == 0;
            SHOW(0x35e4, v);
            SHOW(0x399c, v == 0);
            SHOW(0x3d54, 0);
            ANIM(0x36bc, target_021a2ca4 == 0 && target_0203137c(*sv) == 0 ? 2 : 0);
            SHOW(0x382c, 0);
            if (target_021e9f10(self) != 0) {
                ANIM(0x3a74, 2);
                SHOW(0x3be4, 0);
                SHOW(0x35e4, 0);
            }
        } else {
            if (*target_020315e4(SAVE) == 0 && target_021e9f64(self) == 0)
                v = 1;
            else
                v = 0;
            SHOW(0x35e4, v);
            SHOW(0x399c, v == 0);
            SHOW(0x3d54, 0);
            ANIM(0x36bc, 0);
            SHOW(0x382c, 0);
            if (target_021e9f64(self) != 0) {
                SHOW(0x3a74, 0);
                SHOW(0x3be4, 0);
            }
        }
        break;
    case 3:
        if (target_021a2bd4 == 0) {
            SHOW(0x35e4, 0);
            SHOW(0x399c, target_021e9fb8(self) == 0);
            SHOW(0x3d54, 0);
            SHOW(0x3be4, 0);
        } else {
            SHOW(0x35e4, 0);
            SHOW(0x399c, target_021e9ffc(self) == 0);
            SHOW(0x3d54, 0);
            SHOW(0x3be4, 0);
        }
        break;
    }
    SHOW(0x43ec, 0);
    SHOW(0x47a4, 0);
    SHOW(0x63cc, 0);
    target_021e9768(self);
}
