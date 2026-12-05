typedef unsigned char u8;typedef signed char s8;typedef int s32;struct Receiver{u8 base[56];};struct Parent{int entry;};struct Scene:Receiver,Parent{};typedef void(Scene::*Action)();typedef void(Parent::*Binding)();extern "C"{extern Binding target_020bfc00;extern Action target_0220a244[];extern u8 target_021a2b6b,*target_021a2bf8,*target_021a2c08,*target_021a2c1c,*target_021a2c20,target_021a2760[],target_021a5d24[],target_021b167e[],target_021a5e24[],target_021cad24[],target_021a2d24[];extern int target_021a2bf4,target_021a2bfc;u8*target_0200c3cc(u8*,int);int target_0202da58(u8*),target_021ed3c8(u8*,int);void target_02038514(u8*,Binding,Binding),target_020956d8(u8*,u8*,unsigned),target_02031e70(u8*,u8*,int,int),target_0202e7c0(u8*),target_02038ca0(u8*,u8*,u8*),target_020388fc(u8*,u8*,u8*,int,int,int,int,int),target_02011960(u8*,int,int),target_0200ea20(u8*,int),target_02005ba4(u8*,int),target_0200d814(u8*),target_0200aa2c(u8*,int),target_0200d3d8(u8*),target_021ed9a0(u8*),target_021f5fec(u8*),target_021f6550(u8*,int),target_021f6df4(u8*,int,int),target_021f38f0(u8*),target_021f3698(u8*),target_021f66a4(u8*,int);}

extern "C" void ov018_021ed4a0_usa_RestoreSongEditorAfterTransfer_v0(u8*s){    s32 chooseSlot;
    s32 found;
    s32 showPrompt;
    s32 slot;

    chooseSlot = 0;
    *(s8*)(s+0x1C9E4) = 0;
    showPrompt = 0;
    if (target_021a2b6b != 0) {
        if (*(s32*)(target_021cad24+0xB0C) == 0) {u8*record=target_021a5d24;
            if (target_0202da58(record) != 0) {
                target_020956d8(target_021a2bf8, (s + 0x1C9E8), 0x19E7U);
                *(s8*)(s+0x209E8) = 1;
                target_02031e70(target_021a2bf8, target_021b167e, 0, target_021a2bfc);
                target_021a2c20 = target_021a2c08;
                target_021a2c1c = target_021a2bf8;
                target_021a2b6b = 0;
                *(s32*)(s+0x1C5CC) = 0;
                showPrompt = 1;
                target_0202e7c0(record);
            } else {
                target_021a2b6b = 0;
                target_021a2c20 = target_021a2c08;
                target_021a2c1c = (u8 *) target_021a2bf8;
                *(s32*)(s+0x1C5CC) = 0;
            }
        } else if (target_0202da58(target_021a5d24) != 0) {
            *(s32*)(s+0x1C5CC) = 5;
            target_021a2c1c = target_021a5e24;
            target_021a2c20 = target_021a5d24;
            target_021a2bf4 = 0;
            chooseSlot = 1;
        } else {
            target_021a2b6b = 0;
            target_021a2c20 = target_021a2c08;
            target_021a2c1c = (u8 *) target_021a2bf8;
            *(s32*)(s+0x1C5CC) = 0;
        }
    } else {
        target_021a2c08 = 0;
        target_021a2bf8 = 0;
        if (target_021a2c1c == 0) {
            target_021a2c20 = (*(u8**)(target_021cad24+0xb2c));
            target_021a2c1c = (*(u8**)(target_021cad24+0xb2c)) + 0x100;
        }
    }
    target_021ed9a0(s);
    target_021f5fec(s);
    target_021f6550(s, target_021a2bfc);
    target_021f6df4(s, target_021a2bfc, 1);
    target_021f38f0(s);
    target_021f3698(s);
    if (chooseSlot != 0) {
        target_021f66a4(s, 5U);
        target_02038ca0(s, (s + 0x24D8), target_0200c3cc(target_021a2760, 0x16000C));
        target_0200d3d8(s + 0xCA8);
        found = 0;
        slot = 0;
        target_021a2bf4 = 0;
loop_15:
        if (slot < *(u8*)(target_021a2c1c+6)) {
            if (target_021ed3c8(target_021a2c1c, slot) != 0) {
                found = 1;
                target_021a2bf4 = slot;
            } else {
                slot += 1;
                goto loop_15;
            }
        }
        target_02011960(((target_021a2bfc * 0x170) + (s + 0xE66C)), 0, 0);
        target_021f6550(s, target_021a2bf4);
        target_021f6df4(s, target_021a2bf4, 1);
        target_0200ea20(s + 0xD174, 0);
        target_0200ea20(s + 0xD2E4, 0);
        if (found == 0) {
            target_0200ea20(s + 0xC724, 0);
            target_0200ea20(s + 0xDCF4, 0);
            target_0200ea20(s + 0x12E4C, 0);
            target_0200ea20(s + 0xDA14, 0);
            target_0200ea20(s + 0xDB84, 0);
            target_0200ea20(s + 0x12CDC, 0);
            target_02011960(((target_021a2bf4 * 0x170) + (s + 0xE66C)), 0, 0);
        }
    } else if (showPrompt != 0) {
        target_020388fc(s, (s + 0x2500), target_0200c3cc(target_021a2760, 0x160002), 0x220, 1U, 0xB, 0xC, 0x14);
        target_02038514(s,static_cast<Binding>(target_0220a244[83]),target_020bfc00);
        target_02005ba4(s+0x25a0,35);
        *(u8*)(s+0xA854) = (u8) (*(u8*)(s+0xA854) | 0x80);
        target_0200d814(s + 0xCB00);
        target_0200aa2c(s + 0xCBA4, 0x192);
    }
    *(s32*)(s+0x1C600) = *(s32*)(s+0x1C5F8);
}
