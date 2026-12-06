typedef unsigned int u32;
typedef unsigned char u8;

struct Self {
    u8 pad_0[0x2];
    u8 f_2;
    u8 f_3;
    u32 f_4;
    u8 pad_8[0x70];
    u32 f_78;
    u8 pad_7c[0x14];
    u32 f_90;
    u8 pad_94[0xecf];
    u8 f_f63;
    u8 pad_f64[0xc];
    u32 f_f70;
    u32 f_f74;
    u8 pad_f78[0xc];
    u32 f_f84;
    u8 pad_f88[0x6];
    u8 f_f8e;
    u8 f_f8f;
    u8 pad_f90[0x31];
    u8 f_fc1;
    u8 pad_fc2[0x1];
    u8 f_fc3;
    u8 pad_fc4[0x1];
    u8 f_fc5;
    u8 f_fc6;
    u8 f_fc7;
    u8 pad_fc8[0x4];
    u32 f_fcc;
    u8 pad_fd0[0xd];
    u8 f_fdd;
    u8 pad_fde[0xc];
    u8 f_fea;
    u8 pad_feb[0x1];
    u8 f_fec;
    u8 pad_fed[0x1];
    u8 f_fee;
    u8 pad_fef[0x1];
    u32 f_ff0;
    u8 f_ff4;
    u8 pad_ff5[0x200b];
    u8 f_3000;
    u8 pad_3001[0x112];
    u8 f_3113;
    u8 f_3114;
    u8 f_3115;
    u8 f_3116;
    u8 f_3117;
    u8 f_3118;
    u8 pad_3119[0xb];
    u32 f_3124;
    u32 f_3128;
    u8 f_312c;
    u8 f_312d;
    u8 pad_312e[0x2];
    u8 f_3130;
    u8 pad_3131[0xb];
    u32 f_313c;
    u8 f_3140;
    u8 pad_3141[0x3];
    u32 f_3144;
    u8 f_3148;
    u8 f_3149;
    u8 f_314a;
    u8 f_314b;
    u8 f_314c;
    u8 f_314d;
    u8 pad_314e[0x2];
    u32 f_3150;
    u32 f_3154;
    u32 f_3158;
    u8 f_315c;
    u8 f_315d;
    u8 pad_315e[0x2];
    u32 f_3160;
    u32 f_3164;
    u32 f_3168;
    u8 f_316c;
    u8 pad_316d[0x3];
    u32 f_3170;
    u32 f_3174;
    u32 f_3178;
    u8 f_317c;
    u8 f_317d;
    u8 f_317e;
    u8 pad_317f[0x1];
    u32 f_3180;
    u32 f_3184;
    u32 f_3188;
    u32 f_318c;
    u32 f_3190;
    u32 f_3194;
    u32 f_3198;
    u32 f_319c;
    u8 pad_31a0[0x4];
    u32 f_31a4;
    u8 f_31a8;
    u8 f_31a9;
    u8 f_31aa;
    u8 f_31ab;
    u8 f_31ac;
    u8 pad_31ad[0x3];
    u32 f_31b0;
    u32 f_31b4;
    u8 f_31b8;
    u8 pad_31b9[0x3];
    u32 f_31bc;
    u32 f_31c0;
    u8 f_31c4;
    u8 pad_31c5[0x3];
    u32 f_31c8;
    u8 pad_31cc[0x10];
    u8 f_31dc;
    u8 pad_31dd[0x3];
    u32 f_31e0;
    u8 f_31e4;
    u8 f_31e5;
    u8 f_31e6;
    u8 f_31e7;
    u32 f_31e8;
    u8 f_31ec;
    u8 pad_31ed[0x3];
    u8 f_31f0;
    u8 pad_31f1[0x3];
    u8 f_31f4;
    u8 f_31f5;
    u8 f_31f6;
    u8 f_31f7;
    u8 f_31f8;
};

extern "C" {
void target_02022d3c(...);
void target_02022db8(...);
void target_02023970(...);
u32 target_02024bf8(...);
u32 target_02024db4(...);
void target_02024eac(...);
void target_02024efc(...);
void target_02025108(...);
void target_02025184(...);
void target_020251ac(...);
void target_020251f4(...);
void target_02025244(...);
void target_020252b0(...);
void target_02025838(...);
void target_02025878(...);
void target_020258d0(...);
void target_02025928(...);
void target_02025974(...);
void target_02025980(...);
void target_020259e0(...);
void target_02025a54(...);
void target_02025ac0(...);
void target_02025b18(...);
void target_02025bb8(...);
void target_02025c24(...);
void target_02025c9c(...);
u8 target_02022e04(...);
u8 target_02022f04(...);
u32 target_0202364c(...);
u32 target_02023664(...);
u32 target_02023684(...);
void target_020956d8(...);
u32 target_02024770(...);
u32 target_02245634(...);
void target_02024fd8(...);
void target_02216c7c(...);
}

extern "C" void main_020225b4_usa_Function(Self *p, u32 a1, u32 a2, u32 a3) {
    u32 r;
    if (p->f_31a9 == 0) {
        p->f_3117 = 0;
        p->f_312d = 0;
        p->f_3140 = 0;
        p->f_3148 = 0;
        p->f_3149 = 0;
        p->f_314b = 0;
        p->f_314c = 0;
        p->f_314d = 0;
        p->f_315c = 0;
        p->f_315d = 0;
        p->f_316c = 0;
        p->f_317c = 0;
        p->f_317e = 0;
        p->f_3180 = 0;
    }
    p->f_f74 = p->f_f70;
    if (p->f_3113) {
        target_02022d3c(p);
        p->f_3113 = 0;
    }
    if (p->f_3114) {
        target_02022db8(p, p->f_3115);
        p->f_3114 = 0;
    }
    if (p->f_3116) {
        target_02023970(p);
        p->f_3116 = 0;
    }
    if (p->f_3117) {
        r = target_02024bf8(p, &p->f_3118, p->f_3124, p->f_3128, p->f_312c);
        if (r != 1) {
            p->f_3117 = 0;
            p->f_31dc = 1;
            p->f_31e0 = r;
        }
    }
    if (p->f_312d) {
        r = target_02024db4(p, &p->f_3130, p->f_313c);
        if (r != 1) {
            p->f_312d = 0;
            p->f_31dc = 1;
            p->f_31e0 = r;
        }
    }
    if (p->f_3140) {
        target_02024eac(p, p->f_3144);
        p->f_3140 = 0;
        p->f_31dc = 1;
    }
    if (p->f_3148) {
        target_02024efc(p);
        p->f_3148 = 0;
        p->f_31dc = 1;
    }
    if (p->f_3149) {
        p->f_3149 = 0;
        target_02025108(p, p->f_314a);
    }
    if (p->f_314b) {
        p->f_314b = 0;
        p->f_fc7 = 0;
    }
    if (p->f_fc3) {
        if (p->f_314c) {
            p->f_314c = 0;
            target_02025184(p);
        }
        if (p->f_314d) {
            p->f_314d = 0;
            target_020251ac(p, p->f_3150, p->f_3154, p->f_3158);
        }
        if (p->f_315c) {
            p->f_315c = 0;
            target_020251f4(p);
        }
        if (p->f_315d) {
            p->f_315d = 0;
            target_02025244(p, p->f_3160, p->f_3164, p->f_3168);
        }
        if (p->f_316c) {
            p->f_316c = 0;
            target_020252b0(p, p->f_3170, p->f_3174, p->f_3178);
        }
    } else {
        p->f_314c = 0;
        p->f_314d = 0;
        p->f_315c = 0;
        p->f_315d = 0;
        p->f_316c = 0;
    }
    if (p->f_317c) {
        p->f_317c = 0;
        target_02025838(p, p->f_317d);
    }
    if (p->f_317e) {
        p->f_317e = 0;
        p->f_ff4 = 0;
    }
    if (p->f_fec) {
        switch (p->f_3180) {
        case 1:
            target_02025878(p, p->f_3184, p->f_3188, p->f_318c, p->f_3190);
            break;
        case 2:
            target_020258d0(p, p->f_3184, p->f_3188, p->f_318c, p->f_3190);
            break;
        case 3:
            target_02025928(p, p->f_3184, p->f_3188);
            break;
        case 4:
            target_02025974(p, p->f_3184, p->f_3188, p->f_318c);
            break;
        case 5:
            target_02025980(p, p->f_3184, p->f_3188, p->f_318c, p->f_3190, p->f_3194);
            break;
        case 6:
            target_020259e0(p, p->f_3184, p->f_3188, p->f_318c, p->f_3190);
            break;
        case 7:
            target_02025a54(p, p->f_3184, p->f_3188, p->f_318c, p->f_3190, p->f_3194, p->f_3198);
            break;
        case 8:
            target_02025ac0(p, p->f_3184, p->f_3188, p->f_318c, p->f_3190);
            break;
        case 9:
            target_02025b18(p, p->f_3184, p->f_3188, p->f_318c, p->f_3190, p->f_3194);
            break;
        case 10:
            target_02025bb8(p, p->f_3184, p->f_3188, p->f_318c);
            break;
        case 11:
            target_02025c24(p, p->f_3184, p->f_3188, p->f_318c, p->f_3190, p->f_3194, p->f_3198, p->f_319c);
            break;
        case 12:
            target_02025c9c(p, p->f_3184, p->f_3188, p->f_318c, p->f_3190, p->f_3194, p->f_3198);
            break;
        }
        p->f_3180 = 0;
    } else {
        p->f_3180 = 0;
    }
    p->f_31a4 = p->f_4;
    p->f_31a8 = p->f_f63;
    p->f_31a9 = target_02022e04(p);
    p->f_31aa = target_02022f04(p);
    p->f_31ab = p->f_f84 != 0;
    p->f_31ac = (p->f_f8e != 0 && p->f_f84 != 0);
    p->f_31b0 = target_0202364c(p);
    p->f_31b4 = target_02023664(p);
    p->f_31b8 = p->f_f8f;
    p->f_31bc = target_02023684(p);
    if (p->f_78 != 0 && p->f_31c0 != 0) {
        target_020956d8(p->f_78, p->f_31c0, 0x40);
    }
    p->f_31c4 = (target_02024770(p) & 4) != 0;
    p->f_31c8 = target_02245634(p->f_78, p->f_90);
    target_02024fd8(p);
    p->f_31e4 = p->f_fc3;
    p->f_31e5 = (p->f_fc5 != 0 && p->f_fc1 == 0);
    p->f_31e6 = (p->f_fdd != 0 || p->f_fc6 != 0);
    p->f_31e7 = p->f_fc7;
    p->f_31e8 = p->f_fcc;
    if (p->f_31e4) {
        target_02216c7c(&p->f_31ec, &p->f_31f0);
    }
    p->f_31f4 = p->f_fec;
    p->f_31f5 = (p->f_fee != 0 && p->f_fea == 0);
    p->f_31f6 = p->f_ff0 != 0;
    p->f_31f7 = p->f_ff4;
    if (p->f_3) {
        p->f_31f8 = p->f_2;
        p->f_3 = 0;
    } else {
        p->f_2 = p->f_31f8;
    }
}
