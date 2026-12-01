struct FirstBase { char reserved[56]; };
struct Base { int state;  };
struct Owner : FirstBase, Base { int state; void method_021f9728(); void method_021f98ac(); void method_021f9920(); void method_021f9940(); void method_021f9b68(); void method_021f9b94(); void method_021f9bb0(); void method_021f9d08(); void method_021f9e94(); void method_021f9f64(); void method_021fa168(); void method_021fa248(); void method_021fa4c8(); void method_021fa660(); void method_021fa758(); void method_021fa784(); void method_021faa38(); void method_021faa70(); void method_021fab0c(); void method_021fab2c(); void method_021fac2c(); void method_021facc4(); void method_021fad54(); void method_021faf5c(); void method_021fb0a4(); void method_021fb2bc(); void method_021fb388(); void method_021fb3a4(); void method_021fb5bc(); void method_021fb5f8(); void method_021fb78c(); void method_021fb85c(); void method_021fb900(); void method_021fbb28(); void method_021fbd2c(); void method_021fbf74(); void method_021fbfcc(); void method_021fc244(); void method_021fc2a0(); void method_021fc3c4(); void method_021fc598(); void method_021fc6c0(); void method_021fc860(); void method_021fc8d8(); void method_021fc9cc(); void method_021fcb38(); void method_021fcb64(); void method_021fccec(); void method_021fcd70(); void method_021fcea0(); void method_021fd00c(); void method_021fd144(); void method_021fd1b8(); void method_021fd1d0(); void method_021fd2a0(); void method_021fd3dc(); void method_021fd4bc(); void method_021fd5e0(); void method_021fd754(); void method_021fd76c(); void method_021fd7ac(); void method_021fd9bc(); void method_021fd9d4(); void method_021fdb04(); void method_021fdc64(); void method_021fddf0(); void method_021fde00(); };
typedef void (Base::*BaseMethod)();
typedef void (Owner::*OwnerMethod)();
#pragma force_active on
static const OwnerMethod callback_0220624c = &Owner::method_021fa784;
static const OwnerMethod callback_02206254 = &Owner::method_021faa70;
static const OwnerMethod callback_02206244 = &Owner::method_021faa70;
static const OwnerMethod callback_0220658c = &Owner::method_021f9e94;
static const OwnerMethod callback_02206584 = &Owner::method_021fdb04;
static const OwnerMethod callback_0220657c = &Owner::method_021fab2c;
static const OwnerMethod callback_02206574 = &Owner::method_021fd9d4;
static const OwnerMethod callback_0220656c = &Owner::method_021fc3c4;
static const OwnerMethod callback_02206564 = &Owner::method_021faf5c;
static const OwnerMethod callback_0220655c = &Owner::method_021f9728;
static const OwnerMethod callback_02206554 = &Owner::method_021f9940;
static const OwnerMethod callback_0220654c = &Owner::method_021faa70;
static const OwnerMethod callback_02206544 = &Owner::method_021f9728;
static const OwnerMethod callback_0220653c = &Owner::method_021f9bb0;
static const OwnerMethod callback_02206534 = &Owner::method_021fc6c0;
static const OwnerMethod callback_0220652c = &Owner::method_021fb5bc;
static const OwnerMethod callback_02206524 = &Owner::method_021fb5f8;
static const OwnerMethod callback_0220651c = &Owner::method_021fb5f8;
static const OwnerMethod callback_02206514 = &Owner::method_021fdc64;
static const OwnerMethod callback_0220650c = &Owner::method_021fd5e0;
static const OwnerMethod callback_02206504 = &Owner::method_021f9b68;
static const OwnerMethod callback_022064fc = &Owner::method_021f9b94;
static const OwnerMethod callback_022064f4 = &Owner::method_021fd754;
static const OwnerMethod callback_022064ec = &Owner::method_021f9d08;
static const OwnerMethod callback_022064e4 = &Owner::method_021fcd70;
static const OwnerMethod callback_022064dc = &Owner::method_021f9b94;
static const OwnerMethod callback_022064d4 = &Owner::method_021fde00;
static const OwnerMethod callback_022064cc = &Owner::method_021fd754;
static const OwnerMethod callback_022064c4 = &Owner::method_021fa168;
static const OwnerMethod callback_022064bc = &Owner::method_021faa38;
static const OwnerMethod callback_022064b4 = &Owner::method_021fd754;
static const OwnerMethod callback_022064ac = &Owner::method_021fc244;
static const OwnerMethod callback_022064a4 = &Owner::method_021fc2a0;
static const OwnerMethod callback_0220649c = &Owner::method_021fbfcc;
static const OwnerMethod callback_02206494 = &Owner::method_021fd9bc;
static const OwnerMethod callback_0220648c = &Owner::method_021fd76c;
static const OwnerMethod callback_02206484 = &Owner::method_021fd7ac;
static const OwnerMethod callback_0220647c = &Owner::method_021fc598;
static const OwnerMethod callback_02206474 = &Owner::method_021fac2c;
static const OwnerMethod callback_0220646c = &Owner::method_021fd2a0;
static const OwnerMethod callback_02206464 = &Owner::method_021fab0c;
static const OwnerMethod callback_0220645c = &Owner::method_021fad54;
static const OwnerMethod callback_02206454 = &Owner::method_021f98ac;
static const OwnerMethod callback_0220644c = &Owner::method_021fd4bc;
static const OwnerMethod callback_02206444 = &Owner::method_021fb2bc;
static const OwnerMethod callback_0220643c = &Owner::method_021f9b68;
static const OwnerMethod callback_02206434 = &Owner::method_021fd1d0;
static const OwnerMethod callback_0220642c = &Owner::method_021fd9d4;
static const OwnerMethod callback_02206424 = &Owner::method_021fbb28;
static const OwnerMethod callback_0220641c = &Owner::method_021fddf0;
static const OwnerMethod callback_02206414 = &Owner::method_021fb900;
static const OwnerMethod callback_0220640c = &Owner::method_021fb78c;
static const OwnerMethod callback_02206404 = &Owner::method_021fb85c;
static const OwnerMethod callback_022063fc = &Owner::method_021fbb28;
static const OwnerMethod callback_022063f4 = &Owner::method_021fad54;
static const OwnerMethod callback_022063ec = &Owner::method_021fbd2c;
static const OwnerMethod callback_022063e4 = &Owner::method_021f9940;
static const OwnerMethod callback_022063dc = &Owner::method_021facc4;
static const OwnerMethod callback_022063d4 = &Owner::method_021fa4c8;
static const OwnerMethod callback_022063cc = &Owner::method_021f9920;
static const OwnerMethod callback_022063c4 = &Owner::method_021f9f64;
static const OwnerMethod callback_022063bc = &Owner::method_021fd1d0;
static const OwnerMethod callback_022063b4 = &Owner::method_021faa70;
static const OwnerMethod callback_022063ac = &Owner::method_021fd3dc;
static const OwnerMethod callback_022063a4 = &Owner::method_021fc860;
static const OwnerMethod callback_0220639c = &Owner::method_021fc8d8;
static const OwnerMethod callback_02206394 = &Owner::method_021fc9cc;
static const OwnerMethod callback_0220638c = &Owner::method_021fcb64;
static const OwnerMethod callback_02206384 = &Owner::method_021fccec;
static const OwnerMethod callback_0220637c = &Owner::method_021fd1b8;
static const OwnerMethod callback_02206374 = &Owner::method_021fddf0;
static const OwnerMethod callback_0220636c = &Owner::method_021fcea0;
static const OwnerMethod callback_02206364 = &Owner::method_021fd00c;
static const OwnerMethod callback_0220635c = &Owner::method_021fd144;
static const OwnerMethod callback_02206354 = &Owner::method_021fd1b8;
static const OwnerMethod callback_0220634c = &Owner::method_021f9728;
static const OwnerMethod callback_02206344 = &Owner::method_021fb3a4;
static const OwnerMethod callback_0220633c = &Owner::method_021fd754;
static const OwnerMethod callback_02206334 = &Owner::method_021f9940;
static const OwnerMethod callback_0220632c = &Owner::method_021fcb38;
static const OwnerMethod callback_02206324 = &Owner::method_021fcd70;
static const OwnerMethod callback_0220631c = &Owner::method_021fbf74;
static const OwnerMethod callback_02206314 = &Owner::method_021f9b68;
static const OwnerMethod callback_0220630c = &Owner::method_021f9b94;
static const OwnerMethod callback_02206304 = &Owner::method_021f9940;
static const OwnerMethod callback_022062fc = &Owner::method_021fa660;
static const OwnerMethod callback_022062f4 = &Owner::method_021fb388;
static const OwnerMethod callback_022062ec = &Owner::method_021faa70;
static const OwnerMethod callback_022062e4 = &Owner::method_021faa70;
static const OwnerMethod callback_022062dc = &Owner::method_021fa248;
static const OwnerMethod callback_022062d4 = &Owner::method_021fa758;
static const OwnerMethod callback_022062cc = &Owner::method_021fd1d0;
static const OwnerMethod callback_022062c4 = &Owner::method_021f9940;
static const OwnerMethod callback_022062bc = &Owner::method_021fde00;
static const OwnerMethod callback_022062b4 = &Owner::method_021faa70;
static const OwnerMethod callback_022062ac = &Owner::method_021f9940;
static const OwnerMethod callback_022062a4 = &Owner::method_021faa70;
static const OwnerMethod callback_0220629c = &Owner::method_021faa70;
static const OwnerMethod callback_02206294 = &Owner::method_021fd1d0;
static const OwnerMethod callback_0220628c = &Owner::method_021faa70;
static const OwnerMethod callback_02206284 = &Owner::method_021faa70;
static const OwnerMethod callback_0220627c = &Owner::method_021fb0a4;
static const OwnerMethod callback_02206274 = &Owner::method_021faa70;
static const OwnerMethod callback_0220626c = &Owner::method_021faa70;
static const OwnerMethod callback_02206264 = &Owner::method_021faa70;
static const OwnerMethod callback_0220625c = &Owner::method_021faa70;
#pragma force_active reset
struct Event_02206ac4 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[14];
    BaseMethod action_152;
    unsigned fields_160[14];
    BaseMethod action_216;
    unsigned fields_224[14];
    BaseMethod action_280;
    unsigned fields_288[14];
    BaseMethod action_344;
    unsigned fields_352[14];
    BaseMethod action_408;
    unsigned fields_416[8];
};
#pragma define_section TABLE_02206ac4 ".wwdata.02206ac4" abs32 RW
#pragma section TABLE_02206ac4 begin
extern "C" { const Event_02206ac4 target_02206ac4[] = {
    {{0x100010u, 0xa0a00b1u, 0x62u, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_022062d4), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xe40010u, 0x81800b5u, 0x70006eu, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220658c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xe40010u, 0x81800b5u, 0x68u, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220653c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xaa0010u, 0x81800b5u, 0x72u, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_022062dc), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x740010u, 0x81800b5u, 0x75u, 0x0u, 0xffffffffu, 0xbu}, static_cast<BaseMethod>(callback_022063d4), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3e0010u, 0x81800b5u, 0x78u, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_022062fc), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x740010u, 0x81800b5u, 0x6bu, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_022063c4), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_02206ac4 end
struct Event_02207144 {
    unsigned fields_0[326];
    BaseMethod action_1304;
    unsigned fields_1312[14];
    BaseMethod action_1368;
    unsigned fields_1376[14];
    BaseMethod action_1432;
    unsigned fields_1440[14];
    BaseMethod action_1496;
    unsigned fields_1504[8];
};
#pragma define_section TABLE_02207144 ".wwdata.02207144" abs32 RW
#pragma section TABLE_02207144 begin
extern "C" { const Event_02207144 target_02207144[] = {
    {{0x3a0010u, 0x26u, 0x86u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x26u, 0x87u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x26u, 0x88u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x26u, 0x89u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x26u, 0x86u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x26u, 0x87u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x26u, 0x88u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x26u, 0x89u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x79u, 0x86u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x79u, 0x87u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x79u, 0x88u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x79u, 0x89u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x79u, 0x86u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x79u, 0x87u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x79u, 0x88u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x79u, 0x89u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3f0010u, 0x26u, 0x3au, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x900010u, 0x26u, 0x3au, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3f0010u, 0x79u, 0x3au, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x900010u, 0x79u, 0x3au, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x20250026u, 0x55u, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_02206334), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x20250026u, 0x55u, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_022062c4), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x20250079u, 0x55u, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_022062ac), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x20250079u, 0x55u, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_02206554), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_02207144 end
struct Event_02206904 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[14];
    BaseMethod action_152;
    unsigned fields_160[14];
    BaseMethod action_216;
    unsigned fields_224[30];
    BaseMethod action_344;
    unsigned fields_352[14];
    BaseMethod action_408;
    unsigned fields_416[8];
};
#pragma define_section TABLE_02206904 ".wwdata.02206904" abs32 RW
#pragma section TABLE_02206904 begin
extern "C" { const Event_02206904 target_02206904[] = {
    {{0x260010u, 0x808007au, 0x40003cu, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_02206434), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x4a0010u, 0x10100072u, 0x41003du, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_022063bc), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7e0010u, 0x1818006au, 0x42003eu, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_02206294), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xc20010u, 0x20200062u, 0x43003fu, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_022062cc), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x260010u, 0x7au, 0x44u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xea0010u, 0x81200b5u, 0x0u, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220646c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x160010u, 0x81200b5u, 0x6u, 0x0u, 0xffffffffu, 0x6u}, static_cast<BaseMethod>(callback_022063ac), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_02206904 end
struct Event_02206d44 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[14];
    BaseMethod action_152;
    unsigned fields_160[14];
    BaseMethod action_216;
    unsigned fields_224[14];
    BaseMethod action_280;
    unsigned fields_288[14];
    BaseMethod action_344;
    unsigned fields_352[14];
    BaseMethod action_408;
    unsigned fields_416[14];
    BaseMethod action_472;
    unsigned fields_480[14];
    BaseMethod action_536;
    unsigned fields_544[14];
    BaseMethod action_600;
    unsigned fields_608[14];
    BaseMethod action_664;
    unsigned fields_672[14];
    BaseMethod action_728;
    unsigned fields_736[14];
    BaseMethod action_792;
    unsigned fields_800[14];
    BaseMethod action_856;
    unsigned fields_864[14];
    BaseMethod action_920;
    unsigned fields_928[8];
};
#pragma define_section TABLE_02206d44 ".wwdata.02206d44" abs32 RW
#pragma section TABLE_02206d44 begin
extern "C" { const Event_02206d44 target_02206d44[] = {
    {{0x500010u, 0x808004cu, 0x39002au, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_022062a4), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x680010u, 0x808004cu, 0x39002bu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220654c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x808004cu, 0x39002cu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_022062b4), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x980010u, 0x808004cu, 0x39002du, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_022063b4), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb00010u, 0x808004cu, 0x39002eu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_02206274), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x500010u, 0x8080064u, 0x39002fu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_022062e4), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x680010u, 0x8080064u, 0x390030u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_02206284), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x8080064u, 0x390031u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_022062ec), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x980010u, 0x8080064u, 0x390032u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220628c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb00010u, 0x8080064u, 0x390033u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220629c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x500010u, 0x808007cu, 0x390034u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_02206254), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x680010u, 0x808007cu, 0x390035u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220626c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x808007cu, 0x390036u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220625c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x980010u, 0x808007cu, 0x390037u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_02206264), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb00010u, 0x808007cu, 0x390038u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_02206244), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_02206d44 end
