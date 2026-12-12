/* Data of the object screen (GraphicsObjectMenu, include/wwdiy/graphics_editor.h).
 *
 * callback_XXXXXXXX: the object screen's callback table at 02205524, one
 * pointer to member function per 8 bytes (entry n at 02205524 + 8 * n).
 * The functions copy an entry with its this adjustment lowered by 0x70
 * (GraphicsCallback). Entries 106-111 are vtable addresses, not functions.
 *
 * The Event_ tables describe widget arrays (0x40 bytes a widget; the
 * object screen's setup 021f76dc loads them), with the press handler of a
 * widget as its BaseMethod:
 *   02205da4  menuButtons [0]-[6] (MENU_BUTTON_EXIT ... MENU_BUTTON_COPY_FROM_OBJECT)
 *   02206424  animationWidgets: [20]-[23] the animation buttons
 *   02205be4  sizePickerWidgets: [0]-[3] sizes, [5] OK, [6] back
 *   02206024  objectWidgets: the 15 object buttons of the source selector */
struct FirstBase { char reserved[56]; };
struct Base { int state;  };
struct Owner : FirstBase, Base { int state; void method_021f8a0c(); void method_021f8b90(); void method_021f8c04(); void method_021f8c24(); void method_021f8e4c(); void method_021f8e78(); void method_021f8e94(); void method_021f8fec(); void method_021f9178(); void method_021f9248(); void method_021f944c(); void method_021f952c(); void method_021f97ac(); void method_021f9944(); void method_021f9a3c(); void method_021f9a68(); void method_021f9d1c(); void method_021f9d54(); void method_021f9df0(); void method_021f9e10(); void method_021f9f10(); void method_021f9fa8(); void method_021fa038(); void method_021fa240(); void method_021fa388(); void method_021fa5a0(); void method_021fa66c(); void method_021fa688(); void method_021fa8a0(); void method_021fa8dc(); void method_021faa70(); void method_021fab40(); void method_021fabe4(); void method_021fae0c(); void method_021fb010(); void method_021fb258(); void method_021fb2b0(); void method_021fb528(); void method_021fb584(); void method_021fb6a8(); void method_021fb87c(); void method_021fb9a4(); void method_021fbb44(); void method_021fbbbc(); void method_021fbcb0(); void method_021fbe1c(); void method_021fbe48(); void method_021fbfd0(); void method_021fc054(); void method_021fc184(); void method_021fc2f0(); void method_021fc428(); void method_021fc49c(); void method_021fc4b4(); void method_021fc584(); void method_021fc6c0(); void method_021fc7a0(); void method_021fc8c4(); void method_021fca38(); void method_021fca50(); void method_021fca90(); void method_021fcca0(); void method_021fccb8(); void method_021fcde8(); void method_021fcf48(); void method_021fd0d4(); void method_021fd0e4(); };
typedef void (Base::*BaseMethod)();
typedef void (Owner::*OwnerMethod)();
#pragma force_active on
static const OwnerMethod callback_0220552c = &Owner::method_021f9a68;
static const OwnerMethod callback_02205534 = &Owner::method_021f9d54;
static const OwnerMethod callback_02205524 = &Owner::method_021f9d54;
static const OwnerMethod callback_0220586c = &Owner::method_021f9178;
static const OwnerMethod callback_02205864 = &Owner::method_021fcde8;
static const OwnerMethod callback_0220585c = &Owner::method_021f9e10;
static const OwnerMethod callback_02205854 = &Owner::method_021fccb8;
static const OwnerMethod callback_0220584c = &Owner::method_021fb6a8;
static const OwnerMethod callback_02205844 = &Owner::method_021fa240;
static const OwnerMethod callback_0220583c = &Owner::method_021f8a0c;
static const OwnerMethod callback_02205834 = &Owner::method_021f8c24;
static const OwnerMethod callback_0220582c = &Owner::method_021f9d54;
static const OwnerMethod callback_02205824 = &Owner::method_021f8a0c;
static const OwnerMethod callback_0220581c = &Owner::method_021f8e94;
static const OwnerMethod callback_02205814 = &Owner::method_021fb9a4;
static const OwnerMethod callback_0220580c = &Owner::method_021fa8a0;
static const OwnerMethod callback_02205804 = &Owner::method_021fa8dc;
static const OwnerMethod callback_022057fc = &Owner::method_021fa8dc;
static const OwnerMethod callback_022057f4 = &Owner::method_021fcf48;
static const OwnerMethod callback_022057ec = &Owner::method_021fc8c4;
static const OwnerMethod callback_022057e4 = &Owner::method_021f8e4c;
static const OwnerMethod callback_022057dc = &Owner::method_021f8e78;
static const OwnerMethod callback_022057d4 = &Owner::method_021fca38;
static const OwnerMethod callback_022057cc = &Owner::method_021f8fec;
static const OwnerMethod callback_022057c4 = &Owner::method_021fc054;
static const OwnerMethod callback_022057bc = &Owner::method_021f8e78;
static const OwnerMethod callback_022057b4 = &Owner::method_021fd0e4;
static const OwnerMethod callback_022057ac = &Owner::method_021fca38;
static const OwnerMethod callback_022057a4 = &Owner::method_021f944c;
static const OwnerMethod callback_0220579c = &Owner::method_021f9d1c;
static const OwnerMethod callback_02205794 = &Owner::method_021fca38;
static const OwnerMethod callback_0220578c = &Owner::method_021fb528;
static const OwnerMethod callback_02205784 = &Owner::method_021fb584;
static const OwnerMethod callback_0220577c = &Owner::method_021fb2b0;
static const OwnerMethod callback_02205774 = &Owner::method_021fcca0;
static const OwnerMethod callback_0220576c = &Owner::method_021fca50;
static const OwnerMethod callback_02205764 = &Owner::method_021fca90;
static const OwnerMethod callback_0220575c = &Owner::method_021fb87c;
static const OwnerMethod callback_02205754 = &Owner::method_021f9f10;
static const OwnerMethod callback_0220574c = &Owner::method_021fc584;
static const OwnerMethod callback_02205744 = &Owner::method_021f9df0;
static const OwnerMethod callback_0220573c = &Owner::method_021fa038;
static const OwnerMethod callback_02205734 = &Owner::method_021f8b90;
static const OwnerMethod callback_0220572c = &Owner::method_021fc7a0;
static const OwnerMethod callback_02205724 = &Owner::method_021fa5a0;
static const OwnerMethod callback_0220571c = &Owner::method_021f8e4c;
static const OwnerMethod callback_02205714 = &Owner::method_021fc4b4;
static const OwnerMethod callback_0220570c = &Owner::method_021fccb8;
static const OwnerMethod callback_02205704 = &Owner::method_021fae0c;
static const OwnerMethod callback_022056fc = &Owner::method_021fd0d4;
static const OwnerMethod callback_022056f4 = &Owner::method_021fabe4;
static const OwnerMethod callback_022056ec = &Owner::method_021faa70;
static const OwnerMethod callback_022056e4 = &Owner::method_021fab40;
static const OwnerMethod callback_022056dc = &Owner::method_021fae0c;
static const OwnerMethod callback_022056d4 = &Owner::method_021fa038;
static const OwnerMethod callback_022056cc = &Owner::method_021fb010;
static const OwnerMethod callback_022056c4 = &Owner::method_021f8c24;
static const OwnerMethod callback_022056bc = &Owner::method_021f9fa8;
static const OwnerMethod callback_022056b4 = &Owner::method_021f97ac;
static const OwnerMethod callback_022056ac = &Owner::method_021f8c04;
static const OwnerMethod callback_022056a4 = &Owner::method_021f9248;
static const OwnerMethod callback_0220569c = &Owner::method_021fc4b4;
static const OwnerMethod callback_02205694 = &Owner::method_021f9d54;
static const OwnerMethod callback_0220568c = &Owner::method_021fc6c0;
static const OwnerMethod callback_02205684 = &Owner::method_021fbb44;
static const OwnerMethod callback_0220567c = &Owner::method_021fbbbc;
static const OwnerMethod callback_02205674 = &Owner::method_021fbcb0;
static const OwnerMethod callback_0220566c = &Owner::method_021fbe48;
static const OwnerMethod callback_02205664 = &Owner::method_021fbfd0;
static const OwnerMethod callback_0220565c = &Owner::method_021fc49c;
static const OwnerMethod callback_02205654 = &Owner::method_021fd0d4;
static const OwnerMethod callback_0220564c = &Owner::method_021fc184;
static const OwnerMethod callback_02205644 = &Owner::method_021fc2f0;
static const OwnerMethod callback_0220563c = &Owner::method_021fc428;
static const OwnerMethod callback_02205634 = &Owner::method_021fc49c;
static const OwnerMethod callback_0220562c = &Owner::method_021f8a0c;
static const OwnerMethod callback_02205624 = &Owner::method_021fa688;
static const OwnerMethod callback_0220561c = &Owner::method_021fca38;
static const OwnerMethod callback_02205614 = &Owner::method_021f8c24;
static const OwnerMethod callback_0220560c = &Owner::method_021fbe1c;
static const OwnerMethod callback_02205604 = &Owner::method_021fc054;
static const OwnerMethod callback_022055fc = &Owner::method_021fb258;
static const OwnerMethod callback_022055f4 = &Owner::method_021f8e4c;
static const OwnerMethod callback_022055ec = &Owner::method_021f8e78;
static const OwnerMethod callback_022055e4 = &Owner::method_021f8c24;
static const OwnerMethod callback_022055dc = &Owner::method_021f9944;
static const OwnerMethod callback_022055d4 = &Owner::method_021fa66c;
static const OwnerMethod callback_022055cc = &Owner::method_021f9d54;
static const OwnerMethod callback_022055c4 = &Owner::method_021f9d54;
static const OwnerMethod callback_022055bc = &Owner::method_021f952c;
static const OwnerMethod callback_022055b4 = &Owner::method_021f9a3c;
static const OwnerMethod callback_022055ac = &Owner::method_021fc4b4;
static const OwnerMethod callback_022055a4 = &Owner::method_021f8c24;
static const OwnerMethod callback_0220559c = &Owner::method_021fd0e4;
static const OwnerMethod callback_02205594 = &Owner::method_021f9d54;
static const OwnerMethod callback_0220558c = &Owner::method_021f8c24;
static const OwnerMethod callback_02205584 = &Owner::method_021f9d54;
static const OwnerMethod callback_0220557c = &Owner::method_021f9d54;
static const OwnerMethod callback_02205574 = &Owner::method_021fc4b4;
static const OwnerMethod callback_0220556c = &Owner::method_021f9d54;
static const OwnerMethod callback_02205564 = &Owner::method_021f9d54;
static const OwnerMethod callback_0220555c = &Owner::method_021fa388;
static const OwnerMethod callback_02205554 = &Owner::method_021f9d54;
static const OwnerMethod callback_0220554c = &Owner::method_021f9d54;
static const OwnerMethod callback_02205544 = &Owner::method_021f9d54;
static const OwnerMethod callback_0220553c = &Owner::method_021f9d54;
#pragma force_active reset
struct Event_02205da4 {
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
#pragma define_section TABLE_02205da4 ".wwdata.02205da4" abs32 RW
#pragma section TABLE_02205da4 begin
extern "C" { const Event_02205da4 target_02205da4[] = {
    {{0x100010u, 0xa0a00b1u, 0x62u, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_022055b4), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xe40010u, 0x81800b5u, 0x70006eu, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220586c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xe40010u, 0x81800b5u, 0x68u, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220581c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xaa0010u, 0x81800b5u, 0x72u, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_022055bc), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x740010u, 0x81800b5u, 0x75u, 0x0u, 0xffffffffu, 0xbu}, static_cast<BaseMethod>(callback_022056b4), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3e0010u, 0x81800b5u, 0x78u, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_022055dc), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x740010u, 0x81800b5u, 0x6bu, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_022056a4), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_02205da4 end
struct Event_02206424 {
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
#pragma define_section TABLE_02206424 ".wwdata.02206424" abs32 RW
#pragma section TABLE_02206424 begin
extern "C" { const Event_02206424 target_02206424[] = {
    {{0x3a0010u, 0x26u, 0x86u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x26u, 0x87u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x26u, 0x88u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x26u, 0x89u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x26u, 0x86u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x26u, 0x87u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x26u, 0x88u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x26u, 0x89u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x79u, 0x86u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x79u, 0x87u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x79u, 0x88u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x79u, 0x89u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x79u, 0x86u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x79u, 0x87u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x79u, 0x88u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x79u, 0x89u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3f0010u, 0x26u, 0x3au, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x900010u, 0x26u, 0x3au, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3f0010u, 0x79u, 0x3au, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x900010u, 0x79u, 0x3au, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x20250026u, 0x55u, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_02205614), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x20250026u, 0x55u, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_022055a4), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3a0010u, 0x20250079u, 0x55u, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_0220558c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x8b0010u, 0x20250079u, 0x55u, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_02205834), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_02206424 end
struct Event_02205be4 {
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
#pragma define_section TABLE_02205be4 ".wwdata.02205be4" abs32 RW
#pragma section TABLE_02205be4 begin
extern "C" { const Event_02205be4 target_02205be4[] = {
    {{0x260010u, 0x808007au, 0x40003cu, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_02205714), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x4a0010u, 0x10100072u, 0x41003du, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_0220569c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7e0010u, 0x1818006au, 0x42003eu, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_02205574), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xc20010u, 0x20200062u, 0x43003fu, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_022055ac), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x260010u, 0x7au, 0x44u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xea0010u, 0x81200b5u, 0x0u, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220574c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x160010u, 0x81200b5u, 0x6u, 0x0u, 0xffffffffu, 0x6u}, static_cast<BaseMethod>(callback_0220568c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_02205be4 end
struct Event_02206024 {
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
#pragma define_section TABLE_02206024 ".wwdata.02206024" abs32 RW
#pragma section TABLE_02206024 begin
extern "C" { const Event_02206024 target_02206024[] = {
    {{0x500010u, 0x808004cu, 0x39002au, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_02205584), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x680010u, 0x808004cu, 0x39002bu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220582c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x808004cu, 0x39002cu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_02205594), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x980010u, 0x808004cu, 0x39002du, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_02205694), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb00010u, 0x808004cu, 0x39002eu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_02205554), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x500010u, 0x8080064u, 0x39002fu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_022055c4), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x680010u, 0x8080064u, 0x390030u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_02205564), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x8080064u, 0x390031u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_022055cc), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x980010u, 0x8080064u, 0x390032u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220556c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb00010u, 0x8080064u, 0x390033u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220557c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x500010u, 0x808007cu, 0x390034u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_02205534), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x680010u, 0x808007cu, 0x390035u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220554c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x808007cu, 0x390036u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220553c), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x980010u, 0x808007cu, 0x390037u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_02205544), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb00010u, 0x808007cu, 0x390038u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_02205524), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_02206024 end
