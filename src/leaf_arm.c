/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

void main_02000aac_usa(void)
{
}

void main_0200147c_usa(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)arg1;
    u32 v1 = *(volatile u32 *)(arg1 + 4u);
    *(volatile u32 *)arg0 = (v0 + (v1 << 2));
}

u32 main_0200180c_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 4u);
    *(volatile u32 *)arg0 = (v0 - 4u);
    return (v0 - 4u);
}

u32 main_02001820_usa(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)arg1;
    *(volatile u32 *)arg0 = v0;
    u32 v2 = *(volatile u32 *)(arg1 + 4u);
    *(volatile u32 *)(arg0 + 4u) = v2;
    u32 v4 = *(volatile u32 *)(arg1 + 4u);
    *(volatile u32 *)(arg1 + 4u) = (v4 - 4u);
    return (v4 - 4u);
}

void main_02001c34_usa(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
    *(volatile u32 *)(arg0 + 0x10u) = 0u;
}

void main_02002288_usa(u32 arg0, u32 arg1)
{
    *(volatile u8 *)(arg0 + 0xa0u) = 1u;
    *(volatile u32 *)(arg0 + 0x70u) = arg1;
}

void main_02002298_usa(u32 arg0, u32 arg1)
{
    *(volatile u8 *)(arg0 + 0xa1u) = 1u;
    *(volatile u8 *)(arg0 + 0xa5u) = 0u;
    *(volatile u32 *)(arg0 + 0x70u) = arg1;
}

void main_020022b0_usa(u32 arg0)
{
    *(volatile u8 *)(arg0 + 0xa2u) = 1u;
}

void main_020022bc_usa(u32 arg0, u32 arg1)
{
    *(volatile u8 *)(arg0 + 0xa4u) = 1u;
    *(volatile u32 *)(arg0 + 0x78u) = arg1;
}

void main_02002890_usa(u32 arg0)
{
    *(volatile u32 *)(arg0 + 0xc00u) = 0u;
}

void main_02004f40_usa(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)(arg0 + 0x70u) = arg1;
    *(volatile u32 *)(arg0 + 0x74u) = arg2;
}

void main_02004f4c_usa(u32 arg0)
{
    *(volatile u32 *)(arg0 + 0x70u) = 0x10u;
    *(volatile u32 *)(arg0 + 0x74u) = 1u;
}

void main_02004fdc_usa(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u16 *)arg1;
    *(volatile u16 *)arg0 = v0;
    u32 v2 = *(volatile u16 *)(arg1 + 2u);
    *(volatile u16 *)(arg0 + 2u) = v2;
    u32 v4 = *(volatile u16 *)(arg1 + 4u);
    *(volatile u16 *)(arg0 + 4u) = v4;
    u32 v6 = *(volatile u16 *)(arg1 + 6u);
    *(volatile u16 *)(arg0 + 6u) = v6;
}

u32 main_020059d8_usa(u32 arg0)
{
    u32 v0 = *(volatile u8 *)(arg0 + 0x810u);
    return v0;
}

u32 main_020059e0_usa(u32 arg0)
{
    u32 v0 = *(volatile u8 *)(arg0 + 0x811u);
    return v0;
}

void main_02005b48_usa(u32 arg0)
{
    *(volatile u32 *)(arg0 + 0x814u) = 0u;
}

void main_020077e8_usa(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
    *(volatile u32 *)(arg0 + 0x10u) = 0u;
    *(volatile u32 *)(arg0 + 0x14u) = 0u;
}

void main_0200b19c_usa(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)arg1;
    *(volatile u32 *)arg0 = v0;
    u32 v2 = *(volatile u32 *)(arg1 + 4u);
    *(volatile u32 *)(arg0 + 4u) = v2;
    u32 v4 = *(volatile u32 *)(arg1 + 8u);
    *(volatile u32 *)(arg0 + 8u) = v4;
    u32 v6 = *(volatile u32 *)(arg1 + 0xcu);
    *(volatile u32 *)(arg0 + 0xcu) = v6;
}

u32 main_0200c250_usa(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)((arg0 + (arg1 << 2)) + 8u) = arg2;
    return (arg0 + (arg1 << 2));
}

void main_0200ccf0_usa(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
}

void main_0200e560_usa(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)(arg0 + 0x38u) = arg1;
    *(volatile u16 *)(arg0 + 0x3au) = arg2;
}

void main_02010c90_usa(u32 arg0, u32 arg1, u32 arg2)
{
    u32 v0 = *(volatile u32 *)arg1;
    *(volatile u32 *)arg0 = (v0 + (arg2 << 2));
}

void main_02011f78_usa(u32 arg0)
{
    *(volatile u8 *)(arg0 + 0xdbu) = 1u;
}

void main_02011f84_usa(u32 arg0)
{
    *(volatile u8 *)(arg0 + 0xdbu) = 0u;
}

void main_020184e8_usa(u32 arg0)
{
    *(volatile u32 *)(arg0 + 0x24u) = 0u;
    *(volatile u32 *)(arg0 + 0x20u) = 0u;
}

void main_02018850_usa(u32 arg0)
{
    *(volatile u32 *)(arg0 + 0x38u) = 0u;
    *(volatile u32 *)(arg0 + 0x3cu) = 0u;
    *(volatile u32 *)(arg0 + 0x40u) = 0u;
}

void main_02018b8c_usa(u32 arg0)
{
    *(volatile u32 *)(arg0 + 0x30u) = 0u;
    *(volatile u8 *)(arg0 + 0x34u) = 0u;
    *(volatile u8 *)(arg0 + 0x35u) = 0u;
}

void main_0201a85c_usa(u32 arg0)
{
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
    *(volatile u32 *)(arg0 + 0x10u) = 0u;
    *(volatile u32 *)(arg0 + 0x14u) = 0u;
}

u32 main_0201ac98_usa(u32 arg0, u32 arg1)
{
    *(volatile u8 *)arg1 = 0u;
    *(volatile u16 *)(arg1 + 2u) = 0u;
    *(volatile u8 *)(arg1 + 8u) = 0u;
    *(volatile u8 *)(arg1 + 9u) = 0u;
    return 0u;
}

u32 main_0201aed4_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)arg1 = 0u;
    *(volatile u8 *)(arg1 + 4u) = 0u;
    *(volatile u8 *)(arg1 + 5u) = 0u;
    *(volatile u8 *)(arg1 + 6u) = 0u;
    *(volatile u8 *)(arg1 + 7u) = 0u;
    *(volatile u32 *)(arg1 + 8u) = 0u;
    return 0u;
}

u32 main_0201b554_usa(u32 arg0, u32 arg1)
{
    *(volatile u8 *)arg1 = 0u;
    *(volatile u8 *)(arg1 + 0x10u) = 0u;
    *(volatile u16 *)(arg1 + 0x12u) = 0u;
    *(volatile u16 *)(arg1 + 0x14u) = 0u;
    return 0u;
}

u32 main_0201c3ac_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)arg1 = 0u;
    *(volatile u32 *)(arg1 + 4u) = 0u;
    *(volatile u32 *)(arg1 + 8u) = 0u;
    *(volatile u8 *)(arg1 + 0xcu) = 0u;
    *(volatile u8 *)(arg1 + 0xdu) = 0u;
    return 0u;
}

void main_0201d67c_usa(u32 arg0)
{
    *(volatile u32 *)(arg0 + 0x60u) = ((arg0 + 0x1fu) & ~0x1fu);
}

u32 main_0201fa6c_usa(void)
{
    return 0u;
}

void main_02020c78_usa(u32 arg0)
{
    *(volatile u8 *)arg0 = 0u;
    *(volatile u8 *)(arg0 + 1u) = 0u;
    *(volatile u8 *)(arg0 + 2u) = 0u;
    *(volatile u8 *)(arg0 + 3u) = 0u;
    *(volatile u8 *)(arg0 + 4u) = 1u;
}

void main_02025320_usa(u32 arg0)
{
    *(volatile u8 *)(arg0 + 0xfc6u) = 1u;
    *(volatile u8 *)(arg0 + 0xfc1u) = 0u;
}

u32 main_020263a8_usa(void)
{
    u32 v0 = *(volatile u32 *)0x21a2b38u;
    return v0;
}

u32 main_0202655c_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    u32 v1 = *(volatile u32 *)(v0 + 0xf9cu);
    return v1;
}

u32 main_02026568_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    u32 v1 = *(volatile u32 *)(v0 + 0xfacu);
    return v1;
}

u32 main_020265a4_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    u32 v1 = *(volatile u32 *)(v0 + 0x94u);
    return v1;
}

u32 main_020265c0_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    u32 v1 = *(volatile u32 *)(v0 + 0x9cu);
    u32 v2 = *(volatile u32 *)(v0 + 0xa0u);
    return v1;
}

void main_02026df8_usa(u32 arg0)
{
    *(volatile u8 *)arg0 = 1u;
}

void main_02026e04_usa(u32 arg0)
{
    *(volatile u8 *)arg0 = 0u;
}

void main_02027d28_usa(u32 arg0)
{
    *(volatile u8 *)(arg0 + 0x1du) = 0u;
}

u32 main_020280f4_usa(void)
{
    *(volatile u32 *)(0x21a2b5cu + 0x4cu) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x15cu) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x100u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0xa4u) = 0u;
    return 0x21a2b5cu;
}

u32 main_02028168_usa(void)
{
    *(volatile u32 *)(0x21a2b5cu + 0x154u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x158u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x14cu) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x148u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x78u) = 0u;
    *(volatile u8 *)(0x21a2b5cu + 0xau) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x140u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x13cu) = 0u;
    return 0x21a2b5cu;
}

u32 main_020281ec_usa(void)
{
    *(volatile u32 *)(0x21a2b5cu + 0x10cu) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x108u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x44u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x48u) = 0u;
    return 0x21a2b5cu;
}

u32 main_02028250_usa(void)
{
    *(volatile u32 *)(0x21a2b5cu + 0xc4u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0xc0u) = 0u;
    *(volatile u8 *)(0x21a2b5cu + 0xfu) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x98u) = 0u;
    *(volatile u8 *)(0x21a2b5cu + 0xeu) = 0u;
    *(volatile u8 *)(0x21a2b5cu + 4u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0xacu) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0x9cu) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0xa0u) = 0u;
    *(volatile u8 *)(0x21a2b5cu + 0x19u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0xb0u) = 0u;
    return 0x21a2b5cu;
}

u32 main_0202828c_usa(void)
{
    *(volatile u32 *)(0x21a2b5cu + 0xb4u) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0xbcu) = 0u;
    *(volatile u32 *)(0x21a2b5cu + 0xccu) = 0u;
    *(volatile u8 *)(0x21a2b5cu + 0x12u) = 0u;
    return 0x21a2b5cu;
}

u32 main_0202a4b4_usa(u32 arg0, u32 arg1, u32 arg2)
{
    u32 v0 = *(volatile u8 *)(((arg0 + (arg1 + (arg1 << 1))) + arg2) + 0xa8bu);
    return v0;
}

u32 main_02031490_usa(u32 arg0)
{
    return (arg0 + 0x100u);
}

u32 main_0203152c_usa(u32 arg0)
{
    return ((arg0 + 0x2a80u) + 0xc000u);
}

u32 main_020346b8_usa(u32 arg0, u32 arg1)
{
    return (arg1 << 6);
}

u32 main_02038dd0_usa(void)
{
    *(volatile u32 *)(0x20c94f4u + 0x1e8u) = (~0x1fu);
    return 0x20c94f4u;
}

void main_0203d358_usa(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)arg1;
    *(volatile u32 *)arg0 = v0;
    u32 v2 = *(volatile u32 *)(arg1 + 4u);
    *(volatile u32 *)(arg0 + 4u) = v2;
}

u32 main_02042ad0_usa(void)
{
    return 0x5400u;
}

void main_02042c20_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x2acu) = arg1;
}

u32 main_0204f800_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    return v0;
}

u32 main_02051608_usa(void)
{
    return 0x21ccbd0u;
}

u32 main_02053db0_usa(void)
{
    return 0x21ccd28u;
}

u32 main_02055200_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 4u);
    return v0;
}

u32 main_02056620_usa(u32 arg0)
{
    *(volatile u32 *)(arg0 + 8u) = (~0u);
    *(volatile u32 *)(arg0 + 0xcu) = (~0u);
    return 1u;
}

u32 main_02058da4_usa(void)
{
    return 1u;
}

void main_0205a610_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x18u) = arg1;
}

u32 main_0205a618_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x18u);
    return v0;
}

u32 main_0205e354_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg1 + 8u) = 0u;
    *(volatile u32 *)(arg1 + 0xcu) = 0u;
    *(volatile u32 *)(arg1 + 0x14u) = 0u;
    *(volatile u32 *)(arg1 + 0x18u) = 0u;
    *(volatile u32 *)(arg1 + 0x1cu) = 0u;
    return 1u;
}

u32 main_0206b91c_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 4u);
    u32 v1 = *(volatile u32 *)(arg0 + 8u);
    return (v0 - v1);
}

u32 main_0206c9ac_usa(u32 arg0)
{
    u32 v0 = *(volatile u16 *)(arg0 + 4u);
    return v0;
}

u32 main_0206c9bc_usa(u32 arg0)
{
    u32 v0 = *(volatile u16 *)(arg0 + 8u);
    return v0;
}

u32 main_0206c9c4_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x54u);
    return v0;
}

u32 main_0206c9cc_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x54u);
    u32 v1 = *(volatile u32 *)(arg0 + 0x58u);
    return (v0 - v1);
}

void main_0206c9e4_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x30u) = arg1;
}

void main_0206c9ec_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x40u) = arg1;
}

u32 main_0206c9f4_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x40u);
    return v0;
}

u32 main_0206ca30_usa(u32 arg0, u32 arg1)
{
    return ((s32)((arg0 - arg1) << 16) >> 16);
}

void main_0206eb80_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x20u) = arg1;
}

void main_02072db8_usa(u32 arg0)
{
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
}

u32 main_020738ec_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 8u);
    return v0;
}

void main_02073918_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x24u) = arg1;
}

u32 main_02073920_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x24u);
    return v0;
}

u32 main_02073f70_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x1cu);
    return v0;
}

void main_02074024_usa(u32 arg0, u32 arg1)
{
    *(volatile u8 *)(arg0 + 0x15u) = arg1;
}

void main_0207402c_usa(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)(arg0 + 8u) = arg1;
    *(volatile u16 *)(arg0 + 0xcu) = arg2;
}

void main_02074038_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x10u) = arg1;
}

void main_02074040_usa(u32 arg0, u32 arg1)
{
    *(volatile u8 *)(arg0 + 0x14u) = arg1;
}

u32 main_02074048_usa(u32 arg0)
{
    u32 v0 = *(volatile u8 *)(arg0 + 0x14u);
    return v0;
}

u32 main_02074324_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x6f0u);
    return v0;
}

void main_020748a0_usa(u32 arg0, u32 arg1, u32 arg2)
{
    u32 v0 = *(volatile u32 *)arg0;
    *(volatile u8 *)v0 = arg1;
    u32 v2 = *(volatile u32 *)arg2;
    *(volatile u32 *)arg2 = (v2 + 1u);
    u32 v4 = *(volatile u32 *)arg0;
    *(volatile u32 *)arg0 = (v4 + 1u);
}

void main_02075550_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x6b0u) = arg1;
}

u32 main_020765b8_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x48u);
    return v0;
}

u32 main_0207a4d8_usa(u32 arg0)
{
    return ((arg0 + 3u) & ~3u);
}

void main_0207a4fc_usa(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)arg0;
    *(volatile u32 *)(arg1 + 0x7cu) = v0;
    *(volatile u32 *)arg0 = arg1;
}

void main_0207ad40_usa(u32 arg0, u32 arg1)
{
    *(volatile u8 *)arg1 = (arg0 >> 24);
    *(volatile u8 *)(arg1 + 1u) = (arg0 >> 16);
    *(volatile u8 *)(arg1 + 2u) = (arg0 >> 8);
    *(volatile u8 *)(arg1 + 3u) = arg0;
}

u32 main_0208421c_usa(u32 arg0)
{
    u32 v0 = *(volatile u16 *)arg0;
    u32 v1 = *(volatile u16 *)(arg0 + -2u);
    return (v1 << 16);
}

u32 main_0208578c_usa(void)
{
    u32 v0 = *(volatile u32 *)0x21cf50cu;
    return v0;
}

void main_02087690_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u16 *)(arg0 + 8u) = 0u;
    *(volatile u16 *)(arg0 + 0xau) = arg1;
}

void main_020884f8_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x14u);
    *(volatile u32 *)(arg0 + 0x14u) = (v0 + arg0);
}

void main_02088590_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0xcu);
    *(volatile u32 *)(arg0 + 0xcu) = (v0 + arg0);
}

u32 main_02088778_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 4u);
    u32 v1 = *(volatile u32 *)v0;
    return v1;
}

void main_02088994_usa(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u16 *)(arg0 + 0xcu) = 0u;
}

u32 main_0208c130_usa(void)
{
    *(volatile u32 *)(0x21d2940u + 8u) = 0u;
    *(volatile u32 *)0x21d2940u = 0u;
    *(volatile u32 *)(0x21d2940u + 4u) = 0u;
    return 0x21d2940u;
}

void main_0208c33c_usa(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
}

u32 main_0208cd74_usa(void)
{
    *(volatile u32 *)0x21d32f4u = 0u;
    *(volatile u32 *)(0x21d32f4u + 0x48u) = 0u;
    return 0x21d32f4u;
}

u32 main_0208d774_usa(void)
{
    u32 v0 = *(volatile u32 *)0x21d38f0u;
    return v0;
}

u32 main_0208daf4_usa(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)0x21d38f0u;
    u32 v1 = *(volatile u32 *)(v0 + 0x84u);
    *(volatile u32 *)((v1 + (arg0 << 4)) + 0x14u) = arg1;
    return (v1 + (arg0 << 4));
}

u32 main_0208db10_usa(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)(arg2 + 0x8cu) = 0u;
    return 0u;
}

u32 main_0208db1c_usa(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)(arg2 + 0x84u) = 0u;
    return 0u;
}

u32 main_0208db28_usa(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)(arg2 + 0x88u) = 0u;
    return 0u;
}

void main_0208f5dc_usa(u32 arg0)
{
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
}

u32 main_02092634_usa(void)
{
    *(volatile u32 *)(0x27e0060u + 4u) = 0u;
    *(volatile u32 *)0x27e0060u = 0u;
    return 0x27e0060u;
}

u32 main_02093130_usa(void)
{
    u32 v0 = *(volatile u32 *)0x21d4668u;
    return v0;
}

u32 main_020936a8_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x70u);
    return v0;
}

void main_02093818_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0xb4u) = arg1;
}

void main_02093954_usa(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0x10u) = arg1;
    *(volatile u32 *)(arg0 + 0x14u) = arg2;
    *(volatile u32 *)(arg0 + 0x18u) = 0u;
    *(volatile u32 *)(arg0 + 0x1cu) = 0u;
}

void main_02093bcc_usa(u32 arg0)
{
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
}

u32 main_020945dc_usa(void)
{
    u32 v0 = *(volatile u16 *)0x21d49b4u;
    return v0;
}

u32 main_020947d0_usa(void)
{
    u32 v0 = *(volatile u16 *)0x21d49c4u;
    return v0;
}

void main_020947e0_usa(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
}

void main_02094edc_usa(u32 arg0)
{
    *(volatile u8 *)0x4000247u = arg0;
}

u32 main_02096fe0_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x38u);
    return v0;
}

u32 main_02097ed0_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x30u);
    *(volatile u32 *)(arg0 + 0x24u) = v0;
    u32 v2 = *(volatile u32 *)(arg0 + 0x30u);
    *(volatile u32 *)(arg0 + 0x2cu) = v2;
    u32 v4 = *(volatile u32 *)(arg0 + 0x34u);
    *(volatile u32 *)(arg0 + 0x28u) = v4;
    u32 v6 = *(volatile u32 *)(arg0 + 0x38u);
    *(volatile u32 *)(arg0 + 0x20u) = v6;
    return 0u;
}

u32 main_020990d0_usa(void)
{
    return 4u;
}

u32 main_0209b2dc_usa(void)
{
    u32 v0 = *(volatile u32 *)0x27fff90u;
    return v0;
}

u32 main_0209d3a4_usa(void)
{
    u32 v0 = *(volatile u32 *)0x21d6740u;
    return v0;
}

void main_0209d3cc_usa(u32 arg0)
{
    *(volatile u32 *)0x21d6740u = arg0;
}

u32 main_0209db84_usa(void)
{
    return 0x209d838u;
}

u32 main_0209dc94_usa(void)
{
    u32 v0 = *(volatile u32 *)0x21d7020u;
    return v0;
}

u32 main_020a2ee0_usa(void)
{
    *(volatile u8 *)(0x21d7b80u + 0x25u) = 0u;
    *(volatile u8 *)(0x21d7b80u + 0x26u) = 0u;
    *(volatile u8 *)(0x21d7b80u + 0x27u) = 0u;
    *(volatile u8 *)(0x21d7b80u + 0x28u) = 0u;
    *(volatile u8 *)(0x21d7b80u + 0x29u) = 0u;
    return 0x21d7b80u;
}

u32 main_020a5fd8_usa(void)
{
    *(volatile u32 *)(0x21dd680u + 4u) = 0u;
    return 0x21dd680u;
}

void main_020ab248_usa(u32 arg0)
{
    *(volatile u32 *)0x20c8370u = arg0;
}

u32 main_020b302c_usa(void)
{
    return (~0x80000000u);
}

u32 main_020b5e98_usa(void)
{
    return 0x20c8724u;
}

void ov000_021e0834_usa(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)(arg0 + 0x14u) = arg1;
    *(volatile u16 *)(arg0 + 0x16u) = arg2;
}

u32 ov000_021e1244_usa(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)(0x20c94f4u + 0x118u) = 2u;
    *(volatile u32 *)(0x20c94f4u + 0x11cu) = arg1;
    *(volatile u32 *)(0x20c94f4u + 0x12cu) = arg2;
    *(volatile u32 *)(0x20c94f4u + 0x240u) = 2u;
    *(volatile u32 *)(0x20c94f4u + 0x244u) = arg1;
    *(volatile u32 *)(0x20c94f4u + 0x254u) = arg2;
    return 0x20c94f4u;
}

void ov002_021e1958_usa(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)(arg0 + 0x1au) = arg1;
    *(volatile u16 *)(arg0 + 0x1cu) = arg2;
}

void ov005_021deefc_usa(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
}

void ov019_021e45fc_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x3cu) = arg1;
    *(volatile u32 *)(arg0 + 0x10u) = arg1;
}

u32 ov019_022043bc_usa(void)
{
    *(volatile u32 *)(0x20c94f4u + 0xb4u) = 0u;
    *(volatile u32 *)(0x20c94f4u + 0xb8u) = 0u;
    *(volatile u32 *)(0x20c94f4u + 0xccu) = 0u;
    *(volatile u32 *)(0x20c94f4u + 0xd0u) = 0u;
    *(volatile u32 *)(0x20c94f4u + 0x14u) = 1u;
    *(volatile u32 *)(0x20c94f4u + 0x4cu) = 1u;
    return 0x20c94f4u;
}

u32 ov019_02204418_usa(void)
{
    *(volatile u32 *)(0x20c94f4u + 0xb4u) = 0u;
    *(volatile u32 *)(0x20c94f4u + 0xb8u) = 0u;
    *(volatile u32 *)(0x20c94f4u + 0xccu) = 0u;
    *(volatile u32 *)(0x20c94f4u + 0xd0u) = 0u;
    *(volatile u32 *)(0x20c94f4u + 0x14u) = 2u;
    *(volatile u32 *)(0x20c94f4u + 0x4cu) = 2u;
    return 0x20c94f4u;
}

void ov020_021e4de0_usa(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u8 *)(arg0 + 4u) = 0u;
    *(volatile u8 *)(arg0 + 5u) = 0u;
    *(volatile u8 *)(arg0 + 6u) = 0u;
    *(volatile u32 *)(arg0 + 0x408u) = 0u;
    *(volatile u32 *)(arg0 + 0x80cu) = 0u;
    *(volatile u32 *)(arg0 + 0x810u) = 0u;
}

u32 ov030_0220d9ac_usa(void)
{
    return (~5u);
}

u32 ov030_0220fd04_usa(void)
{
    *(volatile u32 *)(0x2252738u + 8u) = 2u;
    return 0x2252738u;
}

u32 ov030_0220fd18_usa(void)
{
    *(volatile u32 *)(0x2252738u + 8u) = 4u;
    return 0x2252738u;
}

u32 ov030_0220fd2c_usa(void)
{
    *(volatile u32 *)(0x2252738u + 8u) = 7u;
    return 0x2252738u;
}

u32 ov030_0220fd40_usa(void)
{
    *(volatile u32 *)(0x2252738u + 8u) = 9u;
    return 0x2252738u;
}

u32 ov030_0220fd54_usa(void)
{
    *(volatile u32 *)(0x2252738u + 8u) = 0xbu;
    return 0x2252738u;
}

void ov030_0220fd68_usa(u32 arg0)
{
    *(volatile u32 *)0x224f258u = arg0;
}

u32 ov030_0220fd78_usa(void)
{
    u32 v0 = *(volatile u32 *)0x224f258u;
    return v0;
}

u32 ov030_02214f1c_usa(void)
{
    return 0x2252808u;
}

u32 ov030_02215b84_usa(u32 arg0)
{
    return (arg0 - 0x20u);
}

u32 ov030_02215b8c_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)arg0 = 0x4457434du;
    *(volatile u32 *)(arg0 + 4u) = arg1;
    return (arg0 + 0x20u);
}

void ov030_02215bb4_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(0x2252848u + 4u) = arg0;
    *(volatile u32 *)0x2252848u = arg1;
}

u32 ov030_02217a5c_usa(u32 arg0)
{
    return (0x225287cu + (arg0 << 2));
}

u32 ov030_02217ad4_usa(u32 arg0)
{
    return (0x22528fcu + (arg0 << 3));
}

u32 ov030_02217b2c_usa(void)
{
    u32 v0 = *(volatile u32 *)0x2252874u;
    *(volatile u8 *)(v0 + 0x2cu) = 0u;
    return v0;
}

u32 ov030_022198dc_usa(void)
{
    *(volatile u32 *)(0x2252a08u + 0xcu) = 0u;
    return 0x2252a08u;
}

u32 ov030_0221a7bc_usa(void)
{
    *(volatile u32 *)(0x2252a08u + 0x10u) = 1u;
    return 0x2252a08u;
}

u32 ov030_0221a7d0_usa(void)
{
    *(volatile u32 *)(0x2252a08u + 0x10u) = 0u;
    return 0x2252a08u;
}

u32 ov030_02221b44_usa(void)
{
    *(volatile u32 *)0x2253194u = 0u;
    *(volatile u32 *)(0x2253194u + 4u) = 0u;
    return 0x2253194u;
}

u32 ov030_02229794_usa(void)
{
    u32 v0 = *(volatile u32 *)0x2255668u;
    u32 v1 = *(volatile s8 *)(v0 + 0x16u);
    return v1;
}

void ov030_022297c8_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x2255668u;
    *(volatile u8 *)(v0 + 0x16u) = arg0;
}

u32 ov030_02229808_usa(void)
{
    u32 v0 = *(volatile u32 *)0x2255668u;
    *(volatile u8 *)(v0 + 0x18u) = 0u;
    return v0;
}

u32 ov030_02229820_usa(void)
{
    u32 v0 = *(volatile u32 *)0x2255668u;
    *(volatile u8 *)(v0 + 0x18u) = 1u;
    return v0;
}

u32 ov030_02229ce0_usa(void)
{
    *(volatile u8 *)0x225566cu = 0u;
    return 0x225566cu;
}

u32 ov030_0222a928_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22556bcu;
    u32 v1 = *(volatile u8 *)(v0 + 0x11cu);
    return v1;
}

void ov030_0222a93c_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556bcu;
    *(volatile u8 *)(v0 + 0x123u) = arg0;
}

void ov030_0222a950_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556bcu;
    *(volatile u8 *)(v0 + 0x124u) = arg0;
}

u32 ov030_0222c5ac_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22556c0u;
    u32 v1 = *(volatile u8 *)(v0 + 0x60u);
    return v1;
}

void ov030_0222c5c0_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556c0u;
    *(volatile u8 *)(v0 + 0x66u) = arg0;
}

void ov030_0222c5d4_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556c0u;
    *(volatile u8 *)(v0 + 0x67u) = arg0;
}

void ov030_0222c5e8_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22556c0u;
    *(volatile u8 *)(v0 + 0x68u) = arg0;
}

u32 ov030_0222deb0_usa(void)
{
    u32 v0 = *(volatile u8 *)0x22556ccu;
    return v0;
}

u32 ov030_0222def4_usa(void)
{
    *(volatile u8 *)(0x22556ccu + 1u) = 1u;
    return 0x22556ccu;
}

u32 ov030_0222e1e8_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22556f0u;
    return ((v0 + 0x2280u) + 0x1c000u);
}

u32 ov030_022313f0_usa(void)
{
    *(volatile u8 *)0x2255724u = 1u;
    return 0x2255724u;
}

void ov030_0223537c_usa(u32 arg0)
{
    *(volatile u32 *)0x2255748u = arg0;
}

u32 ov030_0223b89c_usa(void)
{
    u32 v0 = *(volatile u32 *)0x2255794u;
    *(volatile u8 *)(v0 + 0x604u) = 1u;
    return v0;
}

u32 ov030_0223bb38_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22557a0u;
    u32 v1 = *(volatile u8 *)(v0 + 0x1au);
    return v1;
}

u32 ov030_0223bb4c_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22557a0u;
    u32 v1 = *(volatile u8 *)(v0 + 0x1du);
    return v1;
}

u32 ov030_0223bb6c_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22557a0u;
    *(volatile u8 *)(v0 + 0x1eu) = 0u;
    return v0;
}

u32 ov030_0223bb84_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22557a0u;
    *(volatile u8 *)(v0 + 0x1eu) = 1u;
    return v0;
}

u32 ov030_0223c5d8_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22557a8u;
    return (v0 + 0x400u);
}

void ov030_0223c5ec_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22557a8u;
    *(volatile u8 *)(v0 + 0x4f5u) = arg0;
}

void ov030_0223c600_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22557a8u;
    *(volatile u8 *)(v0 + 0x4f6u) = arg0;
}

u32 ov030_0223c9e4_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22557a8u;
    u32 v1 = *(volatile u8 *)((v0 + (arg0 << 8)) + 0xe7u);
    return v1;
}

u32 ov030_0223cddc_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22557a8u;
    return v0;
}

u32 ov030_0223e804_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22557bcu;
    u32 v1 = *(volatile s8 *)(v0 + 0x1bu);
    return v1;
}

void ov030_0223fa70_usa(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22557c0u;
    *(volatile u16 *)v0 = arg0;
}

u32 ov030_0223fa84_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22557c0u;
    u32 v1 = *(volatile u16 *)v0;
    return v1;
}

u32 ov030_02241960_usa(void)
{
    u32 v0 = *(volatile u32 *)0x22557ccu;
    *(volatile u8 *)(v0 + 0xa90u) = 0xcu;
    return v0;
}

u32 ov030_02242408_usa(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)(arg0 + 8u);
    return (v0 + (arg1 << 3));
}

u32 ov030_02242414_usa(u32 arg0)
{
    u32 v0 = *(volatile u8 *)(arg0 + 0xcu);
    return v0;
}

void ov030_02243478_usa(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)arg2 = arg0;
    *(volatile u16 *)(arg2 + 2u) = arg1;
}

void ov030_02244c20_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 8u) = arg1;
}

u32 ov030_02244c98_usa(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)0x2255848u;
    *(volatile u8 *)((v0 + (arg0 << 6)) + 0x38u) = arg1;
    return (v0 + (arg0 << 6));
}

void ov030_02244de4_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 4u) = arg1;
}

u32 ov030_02248fa4_usa(u32 arg0)
{
    return (((s32)arg0 >> 2) + (((s32)arg0 >> 2) << 1));
}

u32 main_02026474_eur(void)
{
    u32 v0 = *(volatile u32 *)0x21a3838u;
    return v0;
}

u32 main_02028b68_eur(void)
{
    *(volatile u32 *)(0x21a385cu + 0x4cu) = 0u;
    *(volatile u32 *)(0x21a385cu + 0x15cu) = 0u;
    *(volatile u32 *)(0x21a385cu + 0x100u) = 0u;
    *(volatile u32 *)(0x21a385cu + 0xa4u) = 0u;
    return 0x21a385cu;
}

u32 main_02028bdc_eur(void)
{
    *(volatile u32 *)(0x21a385cu + 0x154u) = 0u;
    *(volatile u32 *)(0x21a385cu + 0x158u) = 0u;
    *(volatile u32 *)(0x21a385cu + 0x14cu) = 0u;
    *(volatile u32 *)(0x21a385cu + 0x148u) = 0u;
    *(volatile u32 *)(0x21a385cu + 0x78u) = 0u;
    *(volatile u8 *)(0x21a385cu + 0xau) = 0u;
    *(volatile u32 *)(0x21a385cu + 0x140u) = 0u;
    *(volatile u32 *)(0x21a385cu + 0x13cu) = 0u;
    return 0x21a385cu;
}

u32 main_02028c60_eur(void)
{
    *(volatile u32 *)(0x21a385cu + 0x10cu) = 0u;
    *(volatile u32 *)(0x21a385cu + 0x108u) = 0u;
    *(volatile u32 *)(0x21a385cu + 0x44u) = 0u;
    *(volatile u32 *)(0x21a385cu + 0x48u) = 0u;
    return 0x21a385cu;
}

u32 main_02028cc4_eur(void)
{
    *(volatile u32 *)(0x21a385cu + 0xc4u) = 0u;
    *(volatile u32 *)(0x21a385cu + 0xc0u) = 0u;
    *(volatile u8 *)(0x21a385cu + 0xfu) = 0u;
    *(volatile u32 *)(0x21a385cu + 0x98u) = 0u;
    *(volatile u8 *)(0x21a385cu + 0xeu) = 0u;
    *(volatile u8 *)(0x21a385cu + 4u) = 0u;
    *(volatile u32 *)(0x21a385cu + 0xacu) = 0u;
    *(volatile u32 *)(0x21a385cu + 0x9cu) = 0u;
    *(volatile u32 *)(0x21a385cu + 0xa0u) = 0u;
    *(volatile u8 *)(0x21a385cu + 0x19u) = 0u;
    *(volatile u32 *)(0x21a385cu + 0xb0u) = 0u;
    return 0x21a385cu;
}

u32 main_02028d00_eur(void)
{
    *(volatile u32 *)(0x21a385cu + 0xb4u) = 0u;
    *(volatile u32 *)(0x21a385cu + 0xbcu) = 0u;
    *(volatile u32 *)(0x21a385cu + 0xccu) = 0u;
    *(volatile u8 *)(0x21a385cu + 0x12u) = 0u;
    return 0x21a385cu;
}

u32 main_020398fc_eur(void)
{
    *(volatile u32 *)(0x20ca1f4u + 0x1e8u) = (~0x1fu);
    return 0x20ca1f4u;
}

u32 main_0205222c_eur(void)
{
    return 0x21cd8d0u;
}

u32 main_020549d4_eur(void)
{
    return 0x21cda28u;
}

u32 main_020863b0_eur(void)
{
    u32 v0 = *(volatile u32 *)0x21d020cu;
    return v0;
}

u32 main_0208cd54_eur(void)
{
    *(volatile u32 *)(0x21d3640u + 8u) = 0u;
    *(volatile u32 *)0x21d3640u = 0u;
    *(volatile u32 *)(0x21d3640u + 4u) = 0u;
    return 0x21d3640u;
}

u32 main_0208d998_eur(void)
{
    *(volatile u32 *)0x21d3ff4u = 0u;
    *(volatile u32 *)(0x21d3ff4u + 0x48u) = 0u;
    return 0x21d3ff4u;
}

u32 main_0208e398_eur(void)
{
    u32 v0 = *(volatile u32 *)0x21d45f0u;
    return v0;
}

u32 main_0208e718_eur(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)0x21d45f0u;
    u32 v1 = *(volatile u32 *)(v0 + 0x84u);
    *(volatile u32 *)((v1 + (arg0 << 4)) + 0x14u) = arg1;
    return (v1 + (arg0 << 4));
}

u32 main_02093d54_eur(void)
{
    u32 v0 = *(volatile u32 *)0x21d5368u;
    return v0;
}

u32 main_02095200_eur(void)
{
    u32 v0 = *(volatile u16 *)0x21d56b4u;
    return v0;
}

u32 main_020953f4_eur(void)
{
    u32 v0 = *(volatile u16 *)0x21d56c4u;
    return v0;
}

u32 main_0209dfc8_eur(void)
{
    u32 v0 = *(volatile u32 *)0x21d7440u;
    return v0;
}

void main_0209dff0_eur(u32 arg0)
{
    *(volatile u32 *)0x21d7440u = arg0;
}

u32 main_0209e7a8_eur(void)
{
    return 0x209e45cu;
}

u32 main_0209e8b8_eur(void)
{
    u32 v0 = *(volatile u32 *)0x21d7d20u;
    return v0;
}

u32 main_020a3b04_eur(void)
{
    *(volatile u8 *)(0x21d8880u + 0x25u) = 0u;
    *(volatile u8 *)(0x21d8880u + 0x26u) = 0u;
    *(volatile u8 *)(0x21d8880u + 0x27u) = 0u;
    *(volatile u8 *)(0x21d8880u + 0x28u) = 0u;
    *(volatile u8 *)(0x21d8880u + 0x29u) = 0u;
    return 0x21d8880u;
}

u32 main_020a6bfc_eur(void)
{
    *(volatile u32 *)(0x21de380u + 4u) = 0u;
    return 0x21de380u;
}

void main_020abe6c_eur(u32 arg0)
{
    *(volatile u32 *)0x20c9080u = arg0;
}

u32 main_020b6abc_eur(void)
{
    return 0x20c9434u;
}

u32 ov000_021e1f44_eur(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)(0x20ca1f4u + 0x118u) = 2u;
    *(volatile u32 *)(0x20ca1f4u + 0x11cu) = arg1;
    *(volatile u32 *)(0x20ca1f4u + 0x12cu) = arg2;
    *(volatile u32 *)(0x20ca1f4u + 0x240u) = 2u;
    *(volatile u32 *)(0x20ca1f4u + 0x244u) = arg1;
    *(volatile u32 *)(0x20ca1f4u + 0x254u) = arg2;
    return 0x20ca1f4u;
}

u32 ov019_022055a4_eur(void)
{
    *(volatile u32 *)(0x20ca1f4u + 0xb4u) = 0u;
    *(volatile u32 *)(0x20ca1f4u + 0xb8u) = 0u;
    *(volatile u32 *)(0x20ca1f4u + 0xccu) = 0u;
    *(volatile u32 *)(0x20ca1f4u + 0xd0u) = 0u;
    *(volatile u32 *)(0x20ca1f4u + 0x14u) = 1u;
    *(volatile u32 *)(0x20ca1f4u + 0x4cu) = 1u;
    return 0x20ca1f4u;
}

u32 ov019_02205600_eur(void)
{
    *(volatile u32 *)(0x20ca1f4u + 0xb4u) = 0u;
    *(volatile u32 *)(0x20ca1f4u + 0xb8u) = 0u;
    *(volatile u32 *)(0x20ca1f4u + 0xccu) = 0u;
    *(volatile u32 *)(0x20ca1f4u + 0xd0u) = 0u;
    *(volatile u32 *)(0x20ca1f4u + 0x14u) = 2u;
    *(volatile u32 *)(0x20ca1f4u + 0x4cu) = 2u;
    return 0x20ca1f4u;
}

u32 ov054_02210a04_eur(void)
{
    *(volatile u32 *)(0x2253438u + 8u) = 2u;
    return 0x2253438u;
}

u32 ov054_02210a18_eur(void)
{
    *(volatile u32 *)(0x2253438u + 8u) = 4u;
    return 0x2253438u;
}

u32 ov054_02210a2c_eur(void)
{
    *(volatile u32 *)(0x2253438u + 8u) = 7u;
    return 0x2253438u;
}

u32 ov054_02210a40_eur(void)
{
    *(volatile u32 *)(0x2253438u + 8u) = 9u;
    return 0x2253438u;
}

u32 ov054_02210a54_eur(void)
{
    *(volatile u32 *)(0x2253438u + 8u) = 0xbu;
    return 0x2253438u;
}

void ov054_02210a68_eur(u32 arg0)
{
    *(volatile u32 *)0x224ff58u = arg0;
}

u32 ov054_02210a78_eur(void)
{
    u32 v0 = *(volatile u32 *)0x224ff58u;
    return v0;
}

u32 ov054_02215c1c_eur(void)
{
    return 0x2253508u;
}

void ov054_022168b4_eur(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(0x2253548u + 4u) = arg0;
    *(volatile u32 *)0x2253548u = arg1;
}

u32 ov054_0221875c_eur(u32 arg0)
{
    return (0x225357cu + (arg0 << 2));
}

u32 ov054_022187d4_eur(u32 arg0)
{
    return (0x22535fcu + (arg0 << 3));
}

u32 ov054_0221882c_eur(void)
{
    u32 v0 = *(volatile u32 *)0x2253574u;
    *(volatile u8 *)(v0 + 0x2cu) = 0u;
    return v0;
}

u32 ov054_0221a5dc_eur(void)
{
    *(volatile u32 *)(0x2253708u + 0xcu) = 0u;
    return 0x2253708u;
}

u32 ov054_0221b4bc_eur(void)
{
    *(volatile u32 *)(0x2253708u + 0x10u) = 1u;
    return 0x2253708u;
}

u32 ov054_0221b4d0_eur(void)
{
    *(volatile u32 *)(0x2253708u + 0x10u) = 0u;
    return 0x2253708u;
}

u32 ov054_02222844_eur(void)
{
    *(volatile u32 *)0x2253e94u = 0u;
    *(volatile u32 *)(0x2253e94u + 4u) = 0u;
    return 0x2253e94u;
}

u32 ov054_0222a494_eur(void)
{
    u32 v0 = *(volatile u32 *)0x2256368u;
    u32 v1 = *(volatile s8 *)(v0 + 0x16u);
    return v1;
}

void ov054_0222a4c8_eur(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x2256368u;
    *(volatile u8 *)(v0 + 0x16u) = arg0;
}

u32 ov054_0222a508_eur(void)
{
    u32 v0 = *(volatile u32 *)0x2256368u;
    *(volatile u8 *)(v0 + 0x18u) = 0u;
    return v0;
}

u32 ov054_0222a520_eur(void)
{
    u32 v0 = *(volatile u32 *)0x2256368u;
    *(volatile u8 *)(v0 + 0x18u) = 1u;
    return v0;
}

u32 ov054_0222a9e0_eur(void)
{
    *(volatile u8 *)0x225636cu = 0u;
    return 0x225636cu;
}

u32 ov054_0222b628_eur(void)
{
    u32 v0 = *(volatile u32 *)0x22563bcu;
    u32 v1 = *(volatile u8 *)(v0 + 0x11cu);
    return v1;
}

void ov054_0222b63c_eur(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22563bcu;
    *(volatile u8 *)(v0 + 0x123u) = arg0;
}

void ov054_0222b650_eur(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22563bcu;
    *(volatile u8 *)(v0 + 0x124u) = arg0;
}

u32 ov054_0222d2ac_eur(void)
{
    u32 v0 = *(volatile u32 *)0x22563c0u;
    u32 v1 = *(volatile u8 *)(v0 + 0x60u);
    return v1;
}

void ov054_0222d2c0_eur(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22563c0u;
    *(volatile u8 *)(v0 + 0x66u) = arg0;
}

void ov054_0222d2d4_eur(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22563c0u;
    *(volatile u8 *)(v0 + 0x67u) = arg0;
}

void ov054_0222d2e8_eur(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22563c0u;
    *(volatile u8 *)(v0 + 0x68u) = arg0;
}

u32 ov054_0222ebb0_eur(void)
{
    u32 v0 = *(volatile u8 *)0x22563ccu;
    return v0;
}

u32 ov054_0222ebf4_eur(void)
{
    *(volatile u8 *)(0x22563ccu + 1u) = 1u;
    return 0x22563ccu;
}

u32 ov054_0222eee8_eur(void)
{
    u32 v0 = *(volatile u32 *)0x22563f0u;
    return ((v0 + 0x2280u) + 0x1c000u);
}

u32 ov054_022320f0_eur(void)
{
    *(volatile u8 *)0x2256424u = 1u;
    return 0x2256424u;
}

void ov054_0223607c_eur(u32 arg0)
{
    *(volatile u32 *)0x2256448u = arg0;
}

u32 ov054_0223c59c_eur(void)
{
    u32 v0 = *(volatile u32 *)0x2256494u;
    *(volatile u8 *)(v0 + 0x604u) = 1u;
    return v0;
}

u32 ov054_0223c838_eur(void)
{
    u32 v0 = *(volatile u32 *)0x22564a0u;
    u32 v1 = *(volatile u8 *)(v0 + 0x1au);
    return v1;
}

u32 ov054_0223c84c_eur(void)
{
    u32 v0 = *(volatile u32 *)0x22564a0u;
    u32 v1 = *(volatile u8 *)(v0 + 0x1du);
    return v1;
}

u32 ov054_0223c86c_eur(void)
{
    u32 v0 = *(volatile u32 *)0x22564a0u;
    *(volatile u8 *)(v0 + 0x1eu) = 0u;
    return v0;
}

u32 ov054_0223c884_eur(void)
{
    u32 v0 = *(volatile u32 *)0x22564a0u;
    *(volatile u8 *)(v0 + 0x1eu) = 1u;
    return v0;
}

u32 ov054_0223d2d8_eur(void)
{
    u32 v0 = *(volatile u32 *)0x22564a8u;
    return (v0 + 0x400u);
}

void ov054_0223d2ec_eur(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22564a8u;
    *(volatile u8 *)(v0 + 0x4f5u) = arg0;
}

void ov054_0223d300_eur(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22564a8u;
    *(volatile u8 *)(v0 + 0x4f6u) = arg0;
}

u32 ov054_0223d6e4_eur(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22564a8u;
    u32 v1 = *(volatile u8 *)((v0 + (arg0 << 8)) + 0xe7u);
    return v1;
}

u32 ov054_0223dadc_eur(void)
{
    u32 v0 = *(volatile u32 *)0x22564a8u;
    return v0;
}

u32 ov054_0223f504_eur(void)
{
    u32 v0 = *(volatile u32 *)0x22564bcu;
    u32 v1 = *(volatile s8 *)(v0 + 0x1bu);
    return v1;
}

void ov054_02240770_eur(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x22564c0u;
    *(volatile u16 *)v0 = arg0;
}

u32 ov054_02240784_eur(void)
{
    u32 v0 = *(volatile u32 *)0x22564c0u;
    u32 v1 = *(volatile u16 *)v0;
    return v1;
}

u32 ov054_02242660_eur(void)
{
    u32 v0 = *(volatile u32 *)0x22564ccu;
    *(volatile u8 *)(v0 + 0xa90u) = 0xcu;
    return v0;
}

u32 ov054_02245998_eur(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)0x2256548u;
    *(volatile u8 *)((v0 + (arg0 << 6)) + 0x38u) = arg1;
    return (v0 + (arg0 << 6));
}
