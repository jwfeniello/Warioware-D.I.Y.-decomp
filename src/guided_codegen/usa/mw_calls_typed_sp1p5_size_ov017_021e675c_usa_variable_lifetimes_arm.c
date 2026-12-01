/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 target_01ff81c4();
 target_01ff81fc();
 target_0200138c();
 target_0200274c();
 target_02002878();
 target_02005b54();
 target_02005b70();
 target_02005ba4();
 target_02005bbc();
 target_02005be0();
 target_02008c18();
 target_02008c44();
 target_0200aa2c();
 target_0200c390();
 target_0200cd04();
 target_0200dcd0();
 target_0200ea20();
 target_0200f5a4();
 target_0200feb4();
 target_0201168c();
 target_02011758();
 target_02011960();
 target_02011bc0();
 target_02011f90();
 target_02012898();
 target_02012908();
 target_02012a18();
 target_02012a90();
 target_02012b0c();
 target_02012c1c();
 target_0201308c();
 target_0201318c();
 target_02013418();
 target_02013630();
 target_020138d0();
 target_02013a84();
 target_02013ae8();
 target_02014218();
 target_02014a08();
 target_02014d5c();
 target_0201683c();
 target_02016854();
 target_020168f8();
 target_02035084();
 target_0203553c();
 target_02037cb4();
 target_02039d3c();
 target_02045d24();
 target_02045da8();
 target_02046ad8();
 target_02046c20();
 target_020b5f70();
 target_020b6020();
 target_021e4664();
 target_021e495c();
 target_021e5de4();
 target_021e69cc();
 target_021e7b9c();
 target_021ea254();
 target_021ea334();
 target_021ea418();
 target_021ea4f8();
 target_021efc38();
 target_021f0180();
 target_021f0d50();
 target_021f1a80();
 target_021f1d0c();
 target_021f1dd4();
 target_021f3434();
 target_021f34d0();
 target_021f35e0();
 target_021f3650();
 target_021f36b8();
 target_021f4ea4();
 target_021f605c();
 target_021f61d4();
 target_021f6358();
M2C_UNK target_02011b58();
M2C_UNK target_020129c0();
extern M2C_UNK target_020c975c;
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021ff8c8;
extern M2C_UNK target_021ffa28;
extern M2C_UNK target_021ffb28;
extern M2C_UNK target_021ffc28;
extern M2C_UNK target_021ffd28;
extern M2C_UNK target_02200a7c;
extern M2C_UNK target_02200d3c;
extern M2C_UNK target_02202600;
extern M2C_UNK target_02202c28;
extern M2C_UNK target_02203358;
extern M2C_UNK target_022033b8;
extern M2C_UNK target_02203428;
extern s16 target_021a2b78;
extern s32 target_021a2bc0;
extern s32 target_021a2c84;
extern s32 target_021a2c88;
extern u32 target_021a2bb4;
extern u32 target_021a2c94;
s16 target_021e5dbc();
s32 target_01ff8a38();
s32 target_020a7c48();
s32 target_021f50a8();
s32 target_021f5c98();
s32 target_021f5cb8();
s32 target_021f5cd8();
s32 target_021f5d20();
s32 target_021f5d68();
s32 target_021f5da8();
s32 target_021f5de8();
s32 target_021f5f7c();
u16 * target_02005950();
u16 target_0200aa84();
u32 target_020b3f68();

void ov017_021e675c_usa_variable_lifetimes(void *arg0, void *arg1) {
    s16 temp_r0;
    s16 temp_r1;
    s16 temp_r4;

    s32 var_r0;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;
    s32 var_r9;
    u8 temp_r6;

    if ((target_021f5f7c() == 0) && (M2C_FIELD(arg0, u8 *, 0x1CDA0) != 0)) {
        temp_r6 = M2C_FIELD(arg1, u8 *, 0x1E);
        temp_r4 = M2C_FIELD(arg1, s16 *, 0x10);
        var_r4 = target_021f5cd8(arg0, (s16) (*target_02005950(&target_020c97d8, temp_r6 + 1) - temp_r4));
        var_r5 = target_021f5d20(arg0, target_021e5dbc(arg1, temp_r6 + 1));
        temp_r4 = M2C_FIELD(arg1, s16 *, 0x10);
        var_r6 = target_021f5cd8(arg0, (s16) (*target_02005950(&target_020c97d8, temp_r6) - temp_r4));
        var_r9 = target_021f5d20(arg0, target_021e5dbc(arg1, temp_r6));
        if (M2C_FIELD(&target_020c975c, u8 *, 0x78) != 0) {
            var_r0 = M2C_FIELD(&target_020c975c, s32 *, 0);
        } else {
            var_r0 = 0;
        }
        if (var_r0 & 0x300) {
            var_r4 = target_021f5d68(arg0, (var_r4 + 4) & ~7);
            var_r5 = target_021f5da8(arg0, (var_r5 + 4) & ~7);
            var_r6 = target_021f5d68(arg0, (var_r6 + 4) & ~7);
            var_r9 = target_021f5da8(arg0, (var_r9 + 4) & ~7);
        }
        temp_r1 = M2C_FIELD(arg0, s16 *, 0x2C62);
        switch (temp_r1) {
        default:
            break;
        case 0:
        case 1:
        case 2:
            if (M2C_FIELD(arg0, s32 *, 0x1CD94) == 1) {
                target_02005bbc(arg0 + 0x2B74, (s16) (temp_r1 + 0xB0));
                target_02013418(arg0 + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), var_r4, var_r5, var_r6, var_r9, target_021f5de8(arg0));
            }
            break;
        case 9:
            temp_r0 = M2C_FIELD(arg0, s16 *, 0x5DF6);
            if ((temp_r0 != 3) && (temp_r0 != 4)) {
                if (M2C_FIELD(arg0, s32 *, 0x1CD94) == 0x12) {
                    target_02005bbc(arg0 + 0x2B74, 0xA0);
                    target_02013418(arg0 + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7), var_r4, var_r5, var_r6, var_r9, target_021f5de8(arg0));
                }
            }
            break;
        }
        target_02039d3c(arg0);
        target_021e69cc(arg0, arg1);
    }
}
