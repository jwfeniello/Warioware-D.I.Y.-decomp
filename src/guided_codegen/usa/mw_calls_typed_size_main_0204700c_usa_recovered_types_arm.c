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
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK target_0200dc94();
M2C_UNK target_0200ea20();
M2C_UNK target_0203502c();
M2C_UNK target_02044cb0();
M2C_UNK target_020499a0();
M2C_UNK target_020499f8();
M2C_UNK target_0204c52c();
M2C_UNK target_0204c6d4();
extern M2C_UNK target_020c2244;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021cc990;
extern M2C_UNK target_021cc998;
s32 target_02034e88();
u8 target_020474e0();
u8 target_020475ac();
u8 target_020476d8();
u8 target_02047860();
u8 target_0204796c();
u8 target_02047a08();
u8 target_02047bac();
u8 target_02047db4();
u8 target_02047e20();
u8 target_020480cc();
u8 target_02048130();
u8 target_02048200();
u8 target_02048254();
u8 target_02048528();
u8 target_02048680();
u8 target_020486d4();
u8 target_02048c1c();
u8 target_02048c54();
u8 target_02048cbc();
u8 target_02048dcc();
u8 target_02048e68();
u8 target_02049064();
u8 target_02049104();
u8 target_02049148();
u8 target_020492b8();
u8 target_020495b0();
u8 target_020496b4();
u8 target_02049868();
u8 target_020498c0();
u8 target_02049904();
u8 target_0204995c();
u8 target_02049a80();
u8 target_02049b74();
u8 target_02049d00();
u8 target_02049e64();
u8 target_02049f64();
u8 target_0204a028();
u8 target_0204a148();
u8 target_0204a1ec();
u8 target_0204a290();
u8 target_0204a338();
u8 target_0204a410();
u8 target_0204a4b8();
u8 target_0204a560();
u8 target_0204a61c();
u8 target_0204a65c();
u8 target_0204a69c();
u8 target_0204aebc();
u8 target_0204b3d4();
u8 target_0204b594();
u8 target_0204b69c();
u8 target_0204b790();
u8 target_0204b83c();
u8 target_0204b8f8();
u8 target_0204bb98();
u8 target_0204bbd4();
u8 target_0204bc70();
u8 target_0204bce4();
u8 target_0204bd54();
u8 target_0204bdcc();
u8 target_0204be90();
u8 target_0204bf48();
u8 target_0204bff0();
u8 target_0204c4ec();
u8 target_0204c908();
u8 target_0204cac4();
void target_0204645c();
void target_02046dc0();

u8 main_0204700c_usa_recovered_types(void *arg0, u32 arg1) {
    void *menu_state = &target_021cc990;
    u8 var_r4;

    var_r4 = 0;
    switch (arg1) {
    case 0x1:
        var_r4 = target_020474e0();
        break;
    case 0x2:
        var_r4 = target_020475ac();
        break;
    case 0x3:
        var_r4 = target_020476d8();
        break;
    case 0x4:
        var_r4 = target_02047860();
        break;
    case 0x5:
        var_r4 = target_0204796c();
        break;
    case 0x6:
        var_r4 = target_02047a08();
        break;
    case 0x7:
        var_r4 = target_02047bac();
        break;
    case 0x8:
        var_r4 = target_02047db4();
        break;
    case 0x9:
        var_r4 = target_02047e20();
        break;
    case 0xA:
        var_r4 = target_0204c4ec(arg0, M2C_FIELD(arg0, s32 *, 0x124));
        break;
    case 0xB:
        var_r4 = target_020480cc();
        break;
    case 0xC:
        var_r4 = target_02048130();
        break;
    case 0xD:
        var_r4 = target_02048200();
        break;
    case 0xE:
        var_r4 = target_02048254();
        break;
    case 0xF:
        var_r4 = target_02048528();
        break;
    case 0x10:
        var_r4 = target_02048680();
        break;
    case 0x11:
        var_r4 = target_020486d4();
        break;
    case 0x12:
        var_r4 = target_02048c1c();
        break;
    case 0x13:
        var_r4 = target_02048c54();
        break;
    case 0x14:
        var_r4 = target_02048cbc();
        break;
    case 0x15:
        var_r4 = target_02048dcc();
        break;
    case 0x16:
        var_r4 = target_02048e68();
        break;
    case 0x17:
        var_r4 = target_0204cac4();
        break;
    case 0x18:
        var_r4 = target_0204cac4();
        break;
    case 0x19:
        var_r4 = target_02049064();
        break;
    case 0x1A:
        var_r4 = target_02049104();
        break;
    case 0x1B:
        var_r4 = target_02049148();
        break;
    case 0x1C:
        var_r4 = target_020492b8();
        break;
    case 0x1D:
        var_r4 = target_020495b0();
        break;
    case 0x1E:
        var_r4 = target_020496b4();
        break;
    case 0x1F:
        var_r4 = target_02049868();
        break;
    case 0x20:
        var_r4 = target_020498c0();
        break;
    case 0x22:
        var_r4 = target_0204c908();
        break;
    case 0x21:
        var_r4 = target_02049904();
        break;
    case 0x23:
        var_r4 = target_0204c908();
        break;
    case 0x24:
        var_r4 = 1;
        break;
    case 0x25:
        var_r4 = target_0204995c();
        break;
    case 0x27:
        target_020499a0();
        break;
    case 0x26:
        target_0203502c(menu_state);
        break;
    case 0x28:
        target_020499f8();
        break;
    case 0x29:
        var_r4 = target_02049a80();
        break;
    case 0x2A:
        var_r4 = target_02049b74();
        break;
    case 0x2B:
        var_r4 = target_02049d00();
        break;
    case 0x2C:
        var_r4 = target_02049e64();
        break;
    case 0x2D:
        var_r4 = target_02049f64();
        break;
    case 0x2E:
        var_r4 = target_0204a028();
        break;
    case 0x2F:
        var_r4 = target_0204a148();
        break;
    case 0x30:
        var_r4 = target_0204a1ec();
        break;
    case 0x31:
        var_r4 = target_0204a290();
        break;
    case 0x32:
        var_r4 = target_0204a338();
        break;
    case 0x33:
        var_r4 = target_0204a410();
        break;
    case 0x34:
        var_r4 = target_0204a4b8();
        break;
    case 0x35:
        var_r4 = target_0204a560();
        break;
    case 0x36:
        M2C_FIELD(arg0, s8 *, 0xD5) = 1;
        break;
    case 0x37:
        var_r4 = target_0204a61c();
        break;
    case 0x38:
        var_r4 = target_0204a65c();
        break;
    case 0x39:
        var_r4 = target_0204a69c();
        break;
    case 0x3A:
        var_r4 = target_0204aebc();
        break;
    case 0x3B:
        var_r4 = target_0204b3d4();
        break;
    case 0x3C:
        var_r4 = target_0204b594();
        break;
    case 0x3D:
        var_r4 = target_0204b69c();
        break;
    case 0x3E:
        var_r4 = target_0204b790();
        break;
    case 0x3F:
        var_r4 = target_0204b83c();
        break;
    case 0x40:
        var_r4 = target_0204b8f8();
        break;
    case 0x41:
        var_r4 = target_0204bb98();
        break;
    case 0x42:
        var_r4 = target_0204bbd4();
        break;
    case 0x43:
        var_r4 = target_0204bc70();
        break;
    case 0x44:
        var_r4 = target_0204bce4();
        break;
    case 0x45:
        var_r4 = target_0204bd54();
        break;
    case 0x46:
        var_r4 = target_0204bdcc();
        break;
    case 0x47:
        var_r4 = target_0204be90();
        break;
    case 0x48:
        var_r4 = target_0204bf48();
        break;
    case 0x49:
        var_r4 = target_0204bff0();
        break;
    case 0x4B: break;
    default:
    case 0x0:
    case 0x4A:
        if (target_02034e88(menu_state) != 0) {
            target_02046dc0(arg0);
        }
        break;
    }
    return var_r4;
}
