
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 target_0223fc94();
extern u16 *target_022557c0;

void ov030_0223effc_usa_m2c_sweep_sp2p4_byte(u16 *arg0) {
    target_022557c0 = arg0;
    target_0223fc94(((void *)arg0) + 0x1B160);
    M2C_FIELD(target_022557c0, s32 *, 0x1B140) = 0;
    M2C_FIELD(target_022557c0, s32 *, 0x1B144) = 0;
}

