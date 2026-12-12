/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

extern u8 target_02255738;extern u16 target_0224ead0[],target_0224ead4[],target_0224ead2[];extern void target_0222a0a8(int,int,int,int);

void ov030_02233234_usa_dispFocus(void){u32 i=target_02255738;target_0222a0a8(i<4?2:3,target_0224ead0[i*4],target_0224ead4[i*4],target_0224ead2[i*4]);}
