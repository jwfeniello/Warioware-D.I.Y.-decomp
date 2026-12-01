struct State {
    unsigned char reserved[4];
    int mode;
    unsigned char padding[0x19];
    unsigned char flag;
};

extern void target_0201856c(int code);

void main_02018774_usa_state_transition(struct State *state, short enable) {
    if (enable) {
        if (state->mode != 0)
            target_0201856c(0x211);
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
            target_0201856c(0x221);
        }
    }
    state->mode = next_mode;
}
