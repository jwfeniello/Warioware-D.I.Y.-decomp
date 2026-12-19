/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define send_keepalive main_020726ec_usa_m2c_sweep_sp2p4_frame_584
#define nonport_sendto target_02050140
#define qr_add_packet_header target_020716c4
#define current_time target_02050664
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

M2C_UNK nonport_sendto();
extern s32 qr_add_packet_header();
u32 current_time();

void send_keepalive(void *arg0) {
    struct {
        u8 sp8;
        u8 pad_9[1399];
        s32 sp580;
    } frame;

    frame.sp580 = 0;
    qr_add_packet_header(&frame.sp8, 8, arg0 + 0x84);
    nonport_sendto(M2C_FIELD(arg0, s32 *, 0), &frame.sp8, frame.sp580, 0, arg0 + 0xCC, 8);
    M2C_FIELD(arg0, u32 *, 0xB0) = current_time();
}

