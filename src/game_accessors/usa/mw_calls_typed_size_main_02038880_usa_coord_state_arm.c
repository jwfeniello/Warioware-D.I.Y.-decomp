/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSelectionPromptLayout main_02038880_usa_coord_state
/* NAMES END */
struct Settings {
    unsigned char reserved[0x130];
    short field130;
    unsigned short field132;
    unsigned short field134;
    unsigned short field136;
    short field138;
    short field13a;
    unsigned short field13c;
    unsigned short field13e;
    int field140;
    int field144;
    unsigned short field148;
    unsigned char reserved14a[2];
    int field14c;
    unsigned char reserved150[64];
    int field190;
    short field194;
    short field196;
    unsigned char field198;
};

void SetSelectionPromptLayout(struct Settings *state,
    short value1, short value2, short value3, unsigned short value4, short value5, short value6, unsigned short value7, unsigned short value8, int value9, int value10, unsigned short value11, int value12, unsigned char value13, int value14, short value15, short value16) {
    state->field130 = value1;
    state->field132 = value2;
    state->field134 = value3;
    state->field136 = value4;
    state->field138 = value5;
    state->field13a = value6;
    state->field13c = value7;
    state->field13e = value8;
    state->field140 = value9;
    state->field144 = value10;
    state->field148 = value11;
    state->field14c = value12;
    state->field198 = value13;
    state->field190 = value14;
    state->field194 = value15;
    state->field196 = value16;
}
