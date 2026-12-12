/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetChannelSlotMode main_02018774_usa_state_transition
#define MemCopyWrapper target_0201856c
/* NAMES END */
struct State {
    unsigned char reserved[4];
    int mode;
    unsigned char padding[0x19];
    unsigned char flag;
};

extern void MemCopyWrapper(int code);

void SetChannelSlotMode(struct State *state, short enable) {
    if (enable) {
        if (state->mode != 0)
            MemCopyWrapper(0x211);
        state->mode = 1;
        return;
    }

    int next_mode = 0;
    if (state->mode != 1) {
        if (state->mode == 2) {
            if (state->flag)
                next_mode = 3;
            else
                next_mode = 4;
        } else {
            MemCopyWrapper(0x221);
        }
    }
    state->mode = next_mode;
}
