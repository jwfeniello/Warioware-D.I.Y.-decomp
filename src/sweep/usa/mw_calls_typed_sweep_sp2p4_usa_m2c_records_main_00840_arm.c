/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestChannelTransitionIfIdle main_0201dba4_usa_m2c_records_sweep_sp2p4_natural
#define RequestChannelDrain main_0201dbf8_usa_m2c_records_sweep_sp2p4_natural
#define QueueChannelTransition target_0201e300
#define MemCopyWrapper target_0201856c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

struct Data_RequestChannelTransitionIfIdle_arg0 {
    u8 padding_0[9080];
    u32 field_2378;
    u8 padding_237c[67];
    u8 field_23bf;
};
struct Data_RequestChannelDrain_arg0 {
    u8 padding_0[9080];
    u32 field_2378;
    u8 padding_237c[67];
    u8 field_23bf;
    u8 field_23c0;
};
struct Data_QueueChannelTransition_arg0 {
    u8 padding_0[9164];
    u32 field_23cc;
};
s32 QueueChannelTransition(struct Data_QueueChannelTransition_arg0 *, s32);
void MemCopyWrapper(s32);

void RequestChannelTransitionIfIdle(struct Data_RequestChannelTransitionIfIdle_arg0 *arg0) {
    if ((arg0->field_23bf == 0) && (arg0->field_2378 == 0)) {

    } else {
        MemCopyWrapper(0x1556);
    }
    if ((arg0->field_23bf == 0) && (arg0->field_2378 == 0)) {
        QueueChannelTransition((struct Data_QueueChannelTransition_arg0 *) arg0, 3);
    }
}

void RequestChannelDrain(struct Data_RequestChannelDrain_arg0 *arg0) {
    if ((arg0->field_23bf == 0) && (arg0->field_2378 == 0)) {
        return;
    }
    if (arg0->field_23c0 == 0) {
        arg0->field_23c0 = 1;
    }
}

