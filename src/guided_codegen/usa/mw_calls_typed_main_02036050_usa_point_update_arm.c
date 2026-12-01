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
 target_01ff81fc();
 target_01ff8364();
 target_02002090();
 target_0200274c();
 target_02002878();
 target_02005b70();
 target_02008c44();
 target_02008dec();
 target_0200cd04();
 target_02011b80();
 target_02012898();
 target_02012908();
 target_02034a4c();
 target_02034ca8();
 target_0203502c();
 target_02035ad4();
 target_0204364c();
 target_02043798();
 target_02043f0c();
 target_02044530();
extern M2C_UNK target_020c1478;
extern M2C_UNK target_020c1628;
extern M2C_UNK target_020c1998;
extern M2C_UNK target_020c19f8;
extern M2C_UNK target_020c1a68;

void main_02036050_usa_point_update(void *arg0) {
    s32 sp4;
    s32 sp0;
    s32 temp_r1;

    VOL_FIELD(arg0, u8 *, 0x574) = (u8) (VOL_FIELD(arg0, u8 *, 0x574) | 0x80);
    VOL_FIELD(arg0, u8 *, 0x6E4) = (u8) (VOL_FIELD(arg0, u8 *, 0x6E4) | 0x80);
    VOL_FIELD(arg0, u8 *, 0x854) = (u8) (VOL_FIELD(arg0, u8 *, 0x854) | 0x80);
    VOL_FIELD(arg0, s32 *, 0x1A8) = 0;
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_020c1478, s32 *, 0x150);
        point.y = VOL_FIELD(&target_020c1478, s32 *, 0x154) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x1F8)) = point;
    }
}
