/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __sinit_020b71c4 main_020b71c4_usa_InitEventCallbacks
#define gSceneSteps target_020c1478
#define gNoCallback target_020bfc00
/* NAMES END */
struct A {
    char pad[56];
};

struct Handler {
    int h;
    void f();
};

struct Derived : A, Handler {
    void m0();
    void m1();
    void m2();
    void m3();
    void m4();
    void m5();
    void m6();
    void m7();
    void m8();
    void m9();
    void m10();
    void m11();
    void m12();
    void m13();
    void m14();
    void m15();
    void m16();
    void m17();
    void m18();
    void m19();
    void m20();
    void m21();
    void m22();
    void m23();
    void m24();
    void m25();
    void m26();
    void m27();
    void m28();
    void m29();
    void m30();
    void m31();
    void m32();
    void m33();
    void m34();
    void m35();
    void m36();
    void m37();
    void m38();
    void m39();
    void m40();
    void m41();
    void m42();
    void m43();
    void m44();
    void m45();
    void m46();
    void m47();
    void m48();
    void m49();
    void m50();
    void m51();
    void m52();
};

typedef void (Derived::*DFn)();
typedef void (Handler::*HFn)();

struct Rec {
    char pad[0x18];
    DFn f3;
    DFn f4;
    DFn f5;
    DFn f6;
    HFn f7;
};

struct Pool {
    DFn m0;
    DFn m1;
    DFn m2;
    DFn m3;
    DFn m4;
    DFn m5;
    DFn m6;
    DFn m7;
    DFn m8;
    DFn m9;
    DFn m10;
    DFn m11;
    DFn m12;
    DFn m13;
    DFn m14;
    DFn m15;
    DFn m16;
    DFn m17;
    DFn m18;
    DFn m19;
    DFn m20;
    DFn m21;
    DFn m22;
    DFn m23;
    DFn m24;
    DFn m25;
    DFn m26;
    DFn m27;
    DFn m28;
    DFn m29;
    DFn m30;
    DFn m31;
    DFn m32;
    DFn m33;
    DFn m34;
    DFn m35;
    DFn m36;
    DFn m37;
    DFn m38;
    DFn m39;
    DFn m40;
    DFn m41;
    DFn m42;
    DFn m43;
    DFn m44;
    DFn m45;
    DFn m46;
    DFn m47;
    DFn m48;
    DFn m49;
    DFn m50;
    DFn m51;
    DFn m52;
};

extern "C" {
extern Pool gSceneSteps[];
extern DFn gNoCallback;
extern Rec target_020c167c[];
extern Rec target_020c16bc[];
extern Rec target_020c16fc[];
extern Rec target_020c173c[];
extern Rec target_020c177c[];
extern Rec target_020c17bc[];
extern Rec target_020c17fc[];
}

extern "C" void __sinit_020b71c4() {
    DFn nul = gNoCallback;
    target_020c173c[0].f3 = gSceneSteps[0].m16;
    target_020c173c[0].f4 = nul;
    target_020c173c[0].f5 = gSceneSteps[0].m28;
    target_020c173c[0].f6 = gSceneSteps[0].m6;
    target_020c173c[0].f7 = static_cast<HFn>(gSceneSteps[0].m33);
    target_020c177c[0].f3 = gSceneSteps[0].m30;
    target_020c177c[0].f4 = nul;
    target_020c177c[0].f5 = gSceneSteps[0].m5;
    target_020c177c[0].f6 = gSceneSteps[0].m17;
    target_020c177c[0].f7 = static_cast<HFn>(gSceneSteps[0].m15);
    target_020c17bc[0].f3 = gSceneSteps[0].m10;
    target_020c17bc[0].f4 = nul;
    target_020c17bc[0].f5 = gSceneSteps[0].m11;
    target_020c17bc[0].f6 = gSceneSteps[0].m14;
    target_020c17bc[0].f7 = static_cast<HFn>(gSceneSteps[0].m20);
    target_020c17fc[0].f3 = gSceneSteps[0].m18;
    target_020c17fc[0].f4 = nul;
    target_020c17fc[0].f5 = gSceneSteps[0].m19;
    target_020c17fc[0].f6 = gSceneSteps[0].m4;
    target_020c17fc[0].f7 = static_cast<HFn>(gSceneSteps[0].m9);
    target_020c167c[0].f3 = gSceneSteps[0].m1;
    target_020c167c[0].f4 = nul;
    target_020c167c[0].f5 = gSceneSteps[0].m8;
    target_020c167c[0].f6 = gSceneSteps[0].m27;
    target_020c167c[0].f7 = static_cast<HFn>(gSceneSteps[0].m3);
    target_020c16bc[0].f3 = gSceneSteps[0].m45;
    target_020c16bc[0].f4 = nul;
    target_020c16bc[0].f5 = gSceneSteps[0].m46;
    target_020c16bc[0].f6 = gSceneSteps[0].m0;
    target_020c16bc[0].f7 = static_cast<HFn>(gSceneSteps[0].m52);
    target_020c16fc[0].f3 = gSceneSteps[0].m50;
    target_020c16fc[0].f4 = nul;
    target_020c16fc[0].f5 = gSceneSteps[0].m49;
    target_020c16fc[0].f6 = gSceneSteps[0].m48;
    target_020c16fc[0].f7 = static_cast<HFn>(gSceneSteps[0].m47);
}
