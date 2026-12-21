struct FirstBase { char reserved[56]; };
struct Base { int state;  };
struct Owner : FirstBase, Base { int state; void method_021e400c(); void method_021e401c(); void method_021e40f8(); void method_021e4278(); void method_021e4428(); void method_021e45b0(); void method_021e4768(); void method_021e4dac(); void method_021e4f2c(); void method_021e4fc0(); void method_021e5308(); void method_021e5414(); void method_021e58e0(); void method_021e5f50(); void method_021e653c(); void method_021e6670(); void method_021e6c58(); void method_021e6d8c(); void method_021e6fac(); void method_021e700c(); void method_021e81ec(); void method_021e8a88(); void method_021e8aa8(); void method_021e8c18(); void method_021e8d24(); void method_021e8d9c(); void method_021e8dc0(); void method_021e8e88(); void method_021e8f50(); void method_021e8f74(); void method_021e9038(); void method_021e9104(); void method_021e915c(); void method_021e925c(); void method_021e93a4(); void method_021e942c(); void method_021e95ec(); void method_021e97f0(); void method_021e98b4(); void method_021e9984(); void method_021e9a08(); void method_021e9a80(); void method_021e9be0(); void method_021e9d40(); void method_021e9df0(); void method_021e9f0c(); void method_021e9f1c(); void method_021e9f2c(); void method_021ea0d4(); void method_021ea13c(); void method_021ea1c8(); void method_021ea53c(); void method_021ea5ac(); void method_021ea5e0(); void method_021ea62c(); void method_021ea648(); void method_021eaa0c(); void method_021eaa6c(); void method_021eac38(); void method_021eac94(); void method_021ead30(); void method_021eada4(); void method_021eaf04(); void method_021eb230(); void method_021eb37c(); void method_021eb4a4(); void method_021eb55c(); void method_021eb670(); void method_021eb6f0(); void method_021eb78c(); void method_021eb924(); void method_021eb9f4(); void method_021eba0c(); void method_021ebb04(); void method_021ebbd4(); void method_021ebe74(); void method_021ebf20(); void method_021ec00c(); void method_021ec348(); void method_021ec574(); void method_021ecb20(); void method_021ecd5c(); void method_021ed910(); void method_021eec18(); void method_021f0528(); void method_021f064c(); void method_021f0804(); void method_021f0848(); void method_021f0928(); void method_021f09d8(); void method_021f0b10(); void method_021f0bc4(); void method_021f0c6c(); void method_021f0cb0(); void method_021f0ce8(); void method_021f0d08(); void method_021f0d64(); void method_021f0dd0(); void method_021f0e9c(); void method_021f0f0c(); void method_021f1008(); void method_021f10ec(); void method_021f1154(); void method_021f1194(); void method_021f1250(); void method_021f1274(); void method_021f1470(); void method_021f1558(); void method_021f1878(); void method_021f18e0(); void method_021f195c(); void method_021f19e0(); void method_021f1a80(); void method_021f1e08(); void method_021f1f5c(); void method_022047c4(); void method_022048d8(); void method_02204c08(); void method_022051ac(); void method_02205be8(); void method_02205ed0(); void method_022061fc(); void method_022063c0(); };
typedef void (Base::*BaseMethod)();
typedef void (Owner::*OwnerMethod)();
#pragma force_active on
static const OwnerMethod callback_0220c850 = &Owner::method_021f1008;
static const OwnerMethod callback_0220c820 = &Owner::method_02205ed0;
static const OwnerMethod callback_0220c828 = &Owner::method_021e81ec;
static const OwnerMethod callback_0220c858 = &Owner::method_021e8f50;
static const OwnerMethod callback_0220c7f8 = &Owner::method_021e925c;
static const OwnerMethod callback_0220c848 = &Owner::method_021e81ec;
static const OwnerMethod callback_0220c830 = &Owner::method_021e9f1c;
static const OwnerMethod callback_0220c838 = &Owner::method_021e81ec;
static const OwnerMethod callback_0220c818 = &Owner::method_021e8e88;
static const OwnerMethod callback_0220c800 = &Owner::method_021e9038;
static const OwnerMethod callback_0220c810 = &Owner::method_021e925c;
static const OwnerMethod callback_0220c840 = &Owner::method_021e58e0;
static const OwnerMethod callback_0220c7f0 = &Owner::method_021e925c;
static const OwnerMethod callback_0220c808 = &Owner::method_021e925c;
static const OwnerMethod callback_0220c7e0 = &Owner::method_021e9104;
static const OwnerMethod callback_0220c7e8 = &Owner::method_021e925c;
static const OwnerMethod callback_0220d048 = &Owner::method_021e925c;
static const OwnerMethod callback_0220d040 = &Owner::method_021e925c;
static const OwnerMethod callback_0220d038 = &Owner::method_021e925c;
static const OwnerMethod callback_0220d030 = &Owner::method_021e400c;
static const OwnerMethod callback_0220d028 = &Owner::method_021ea1c8;
static const OwnerMethod callback_0220d020 = &Owner::method_021e925c;
static const OwnerMethod callback_0220d018 = &Owner::method_021ebf20;
static const OwnerMethod callback_0220d010 = &Owner::method_021e400c;
static const OwnerMethod callback_0220d008 = &Owner::method_021ea1c8;
static const OwnerMethod callback_0220d000 = &Owner::method_021e925c;
static const OwnerMethod callback_0220cff8 = &Owner::method_021ed910;
static const OwnerMethod callback_0220cff0 = &Owner::method_021e400c;
static const OwnerMethod callback_0220cfe8 = &Owner::method_021e4428;
static const OwnerMethod callback_0220cfe0 = &Owner::method_021e925c;
static const OwnerMethod callback_0220cfd8 = &Owner::method_021e925c;
static const OwnerMethod callback_0220cfd0 = &Owner::method_021e93a4;
static const OwnerMethod callback_0220cfc8 = &Owner::method_021e95ec;
static const OwnerMethod callback_0220cfc0 = &Owner::method_021e95ec;
static const OwnerMethod callback_0220cfb8 = &Owner::method_021e95ec;
static const OwnerMethod callback_0220cfb0 = &Owner::method_021e95ec;
static const OwnerMethod callback_0220cfa8 = &Owner::method_021e95ec;
static const OwnerMethod callback_0220cfa0 = &Owner::method_022051ac;
static const OwnerMethod callback_0220cf98 = &Owner::method_021e97f0;
static const OwnerMethod callback_0220cf90 = &Owner::method_021e97f0;
static const OwnerMethod callback_0220cf88 = &Owner::method_021e97f0;
static const OwnerMethod callback_0220cf80 = &Owner::method_021e97f0;
static const OwnerMethod callback_0220cf78 = &Owner::method_021e97f0;
static const OwnerMethod callback_0220cf70 = &Owner::method_021e97f0;
static const OwnerMethod callback_0220cf68 = &Owner::method_021ebf20;
static const OwnerMethod callback_0220cf60 = &Owner::method_02204c08;
static const OwnerMethod callback_0220cf58 = &Owner::method_021e97f0;
static const OwnerMethod callback_0220cf50 = &Owner::method_021e97f0;
static const OwnerMethod callback_0220cf48 = &Owner::method_021e97f0;
static const OwnerMethod callback_0220cf40 = &Owner::method_021e97f0;
static const OwnerMethod callback_0220cf38 = &Owner::method_021e8a88;
static const OwnerMethod callback_0220cf30 = &Owner::method_021e6fac;
static const OwnerMethod callback_0220cf28 = &Owner::method_021e9a80;
static const OwnerMethod callback_0220cf20 = &Owner::method_021e9a80;
static const OwnerMethod callback_0220cf18 = &Owner::method_021e9a80;
static const OwnerMethod callback_0220cf10 = &Owner::method_021e9a80;
static const OwnerMethod callback_0220cf08 = &Owner::method_021e9a80;
static const OwnerMethod callback_0220cf00 = &Owner::method_021e9a80;
static const OwnerMethod callback_0220cef8 = &Owner::method_021e9a80;
static const OwnerMethod callback_0220cef0 = &Owner::method_021e9a80;
static const OwnerMethod callback_0220cee8 = &Owner::method_021e9a80;
static const OwnerMethod callback_0220cee0 = &Owner::method_021e400c;
static const OwnerMethod callback_0220ced8 = &Owner::method_021e97f0;
static const OwnerMethod callback_0220ced0 = &Owner::method_021e97f0;
static const OwnerMethod callback_0220cec8 = &Owner::method_021e9be0;
static const OwnerMethod callback_0220cec0 = &Owner::method_021e9be0;
static const OwnerMethod callback_0220ceb8 = &Owner::method_022048d8;
static const OwnerMethod callback_0220ceb0 = &Owner::method_021e98b4;
static const OwnerMethod callback_0220cea8 = &Owner::method_021e98b4;
static const OwnerMethod callback_0220cea0 = &Owner::method_021e98b4;
static const OwnerMethod callback_0220ce98 = &Owner::method_021e98b4;
static const OwnerMethod callback_0220ce90 = &Owner::method_021eec18;
static const OwnerMethod callback_0220ce88 = &Owner::method_021e9984;
static const OwnerMethod callback_0220ce80 = &Owner::method_021e9984;
static const OwnerMethod callback_0220ce78 = &Owner::method_021e9984;
static const OwnerMethod callback_0220ce70 = &Owner::method_021e9a08;
static const OwnerMethod callback_0220ce68 = &Owner::method_021e9a08;
static const OwnerMethod callback_0220ce60 = &Owner::method_021e9a08;
static const OwnerMethod callback_0220ce58 = &Owner::method_021e9a08;
static const OwnerMethod callback_0220ce50 = &Owner::method_021e9a08;
static const OwnerMethod callback_0220ce48 = &Owner::method_021ea0d4;
static const OwnerMethod callback_0220ce40 = &Owner::method_021f0d08;
static const OwnerMethod callback_0220ce38 = &Owner::method_021f0d64;
static const OwnerMethod callback_0220ce30 = &Owner::method_021f064c;
static const OwnerMethod callback_0220ce28 = &Owner::method_021eada4;
static const OwnerMethod callback_0220ce20 = &Owner::method_021f0e9c;
static const OwnerMethod callback_0220ce18 = &Owner::method_021f0d64;
static const OwnerMethod callback_0220ce10 = &Owner::method_022051ac;
static const OwnerMethod callback_0220ce08 = &Owner::method_021f0d64;
static const OwnerMethod callback_0220ce00 = &Owner::method_021eada4;
static const OwnerMethod callback_0220cdf8 = &Owner::method_021f0f0c;
static const OwnerMethod callback_0220cdf0 = &Owner::method_021eada4;
static const OwnerMethod callback_0220cde8 = &Owner::method_021f1250;
static const OwnerMethod callback_0220cde0 = &Owner::method_021eb670;
static const OwnerMethod callback_0220cdd8 = &Owner::method_021f1274;
static const OwnerMethod callback_0220cdd0 = &Owner::method_021f1470;
static const OwnerMethod callback_0220cdc8 = &Owner::method_021eb6f0;
static const OwnerMethod callback_0220cdc0 = &Owner::method_021e9df0;
static const OwnerMethod callback_0220cdb8 = &Owner::method_021e9df0;
static const OwnerMethod callback_0220cdb0 = &Owner::method_02204c08;
static const OwnerMethod callback_0220cda8 = &Owner::method_021e9df0;
static const OwnerMethod callback_0220cda0 = &Owner::method_021e9df0;
static const OwnerMethod callback_0220cd98 = &Owner::method_021eb9f4;
static const OwnerMethod callback_0220cd90 = &Owner::method_021e9d40;
static const OwnerMethod callback_0220cd88 = &Owner::method_021e9d40;
static const OwnerMethod callback_0220cd80 = &Owner::method_021e9d40;
static const OwnerMethod callback_0220cd78 = &Owner::method_021e9d40;
static const OwnerMethod callback_0220cd70 = &Owner::method_021e9d40;
static const OwnerMethod callback_0220cd68 = &Owner::method_021e9d40;
static const OwnerMethod callback_0220cd60 = &Owner::method_021e9d40;
static const OwnerMethod callback_0220cd58 = &Owner::method_021e9d40;
static const OwnerMethod callback_0220cd50 = &Owner::method_021e4dac;
static const OwnerMethod callback_0220cd48 = &Owner::method_022048d8;
static const OwnerMethod callback_0220cd40 = &Owner::method_021e915c;
static const OwnerMethod callback_0220cd38 = &Owner::method_021eac38;
static const OwnerMethod callback_0220cd30 = &Owner::method_021e9f2c;
static const OwnerMethod callback_0220cd28 = &Owner::method_021e9f2c;
static const OwnerMethod callback_0220cd20 = &Owner::method_021e9104;
static const OwnerMethod callback_0220cd18 = &Owner::method_021ebbd4;
static const OwnerMethod callback_0220cd10 = &Owner::method_021f0c6c;
static const OwnerMethod callback_0220cd08 = &Owner::method_021f0c6c;
static const OwnerMethod callback_0220cd00 = &Owner::method_021f0cb0;
static const OwnerMethod callback_0220ccf8 = &Owner::method_021f0cb0;
static const OwnerMethod callback_0220ccf0 = &Owner::method_021f0ce8;
static const OwnerMethod callback_0220cce8 = &Owner::method_021f0ce8;
static const OwnerMethod callback_0220cce0 = &Owner::method_021eb924;
static const OwnerMethod callback_0220ccd8 = &Owner::method_021e9038;
static const OwnerMethod callback_0220ccd0 = &Owner::method_021e5f50;
static const OwnerMethod callback_0220ccc8 = &Owner::method_021eac38;
static const OwnerMethod callback_0220ccc0 = &Owner::method_021ea13c;
static const OwnerMethod callback_0220ccb8 = &Owner::method_021f1008;
static const OwnerMethod callback_0220ccb0 = &Owner::method_021f18e0;
static const OwnerMethod callback_0220cca8 = &Owner::method_021f10ec;
static const OwnerMethod callback_0220cca0 = &Owner::method_021f1194;
static const OwnerMethod callback_0220cc98 = &Owner::method_021e5414;
static const OwnerMethod callback_0220cc90 = &Owner::method_021ec348;
static const OwnerMethod callback_0220cc88 = &Owner::method_021f1558;
static const OwnerMethod callback_0220cc80 = &Owner::method_021ec574;
static const OwnerMethod callback_0220cc78 = &Owner::method_021ecb20;
static const OwnerMethod callback_0220cc70 = &Owner::method_021f1a80;
static const OwnerMethod callback_0220cc68 = &Owner::method_021f1e08;
static const OwnerMethod callback_0220cc60 = &Owner::method_021f1f5c;
static const OwnerMethod callback_0220cc58 = &Owner::method_021f1f5c;
static const OwnerMethod callback_0220cc50 = &Owner::method_021ea13c;
static const OwnerMethod callback_0220cc48 = &Owner::method_021ea13c;
static const OwnerMethod callback_0220cc40 = &Owner::method_021e400c;
static const OwnerMethod callback_0220cc38 = &Owner::method_021ea5e0;
static const OwnerMethod callback_0220cc30 = &Owner::method_021e400c;
static const OwnerMethod callback_0220cc28 = &Owner::method_021ea13c;
static const OwnerMethod callback_0220cc20 = &Owner::method_021ebe74;
static const OwnerMethod callback_0220cc18 = &Owner::method_021eb37c;
static const OwnerMethod callback_0220cc10 = &Owner::method_021f0928;
static const OwnerMethod callback_0220cc08 = &Owner::method_021ecd5c;
static const OwnerMethod callback_0220cc00 = &Owner::method_022048d8;
static const OwnerMethod callback_0220cbf8 = &Owner::method_021e4f2c;
static const OwnerMethod callback_0220cbf0 = &Owner::method_021ecd5c;
static const OwnerMethod callback_0220cbe8 = &Owner::method_021e400c;
static const OwnerMethod callback_0220cbe0 = &Owner::method_021ea1c8;
static const OwnerMethod callback_0220cbd8 = &Owner::method_021e400c;
static const OwnerMethod callback_0220cbd0 = &Owner::method_021ea1c8;
static const OwnerMethod callback_0220cbc8 = &Owner::method_021ed910;
static const OwnerMethod callback_0220cbc0 = &Owner::method_021e4278;
static const OwnerMethod callback_0220cbb8 = &Owner::method_021f0dd0;
static const OwnerMethod callback_0220cbb0 = &Owner::method_021e81ec;
static const OwnerMethod callback_0220cba8 = &Owner::method_021f0f0c;
static const OwnerMethod callback_0220cba0 = &Owner::method_021ea1c8;
static const OwnerMethod callback_0220cb98 = &Owner::method_021e400c;
static const OwnerMethod callback_0220cb90 = &Owner::method_021e6c58;
static const OwnerMethod callback_0220cb88 = &Owner::method_021ebf20;
static const OwnerMethod callback_0220cb80 = &Owner::method_021eec18;
static const OwnerMethod callback_0220cb78 = &Owner::method_02204c08;
static const OwnerMethod callback_0220cb70 = &Owner::method_021e653c;
static const OwnerMethod callback_0220cb68 = &Owner::method_021e8c18;
static const OwnerMethod callback_0220cb60 = &Owner::method_021ebe74;
static const OwnerMethod callback_0220cb58 = &Owner::method_021e95ec;
static const OwnerMethod callback_0220cb50 = &Owner::method_022051ac;
static const OwnerMethod callback_0220cb48 = &Owner::method_021e9a80;
static const OwnerMethod callback_0220cb40 = &Owner::method_021ea648;
static const OwnerMethod callback_0220cb38 = &Owner::method_021e400c;
static const OwnerMethod callback_0220cb30 = &Owner::method_021e8d9c;
static const OwnerMethod callback_0220cb28 = &Owner::method_021e400c;
static const OwnerMethod callback_0220cb20 = &Owner::method_021ebf20;
static const OwnerMethod callback_0220cb18 = &Owner::method_021e9be0;
static const OwnerMethod callback_0220cb10 = &Owner::method_022048d8;
static const OwnerMethod callback_0220cb08 = &Owner::method_021f0804;
static const OwnerMethod callback_0220cb00 = &Owner::method_021f0b10;
static const OwnerMethod callback_0220caf8 = &Owner::method_02204c08;
static const OwnerMethod callback_0220caf0 = &Owner::method_022051ac;
static const OwnerMethod callback_0220cae8 = &Owner::method_021eb55c;
static const OwnerMethod callback_0220cae0 = &Owner::method_021eb230;
static const OwnerMethod callback_0220cad8 = &Owner::method_021eb230;
static const OwnerMethod callback_0220cad0 = &Owner::method_021eac38;
static const OwnerMethod callback_0220cac8 = &Owner::method_021e5414;
static const OwnerMethod callback_0220cac0 = &Owner::method_021eac38;
static const OwnerMethod callback_0220cab8 = &Owner::method_021f0d08;
static const OwnerMethod callback_0220cab0 = &Owner::method_021eaa6c;
static const OwnerMethod callback_0220caa8 = &Owner::method_021e40f8;
static const OwnerMethod callback_0220caa0 = &Owner::method_021eaa0c;
static const OwnerMethod callback_0220ca98 = &Owner::method_021eb670;
static const OwnerMethod callback_0220ca90 = &Owner::method_021eaa0c;
static const OwnerMethod callback_0220ca88 = &Owner::method_021e9df0;
static const OwnerMethod callback_0220ca80 = &Owner::method_021eb670;
static const OwnerMethod callback_0220ca78 = &Owner::method_021eaa0c;
static const OwnerMethod callback_0220ca70 = &Owner::method_021ea53c;
static const OwnerMethod callback_0220ca68 = &Owner::method_021ea5ac;
static const OwnerMethod callback_0220ca60 = &Owner::method_022047c4;
static const OwnerMethod callback_0220ca58 = &Owner::method_021f1154;
static const OwnerMethod callback_0220ca50 = &Owner::method_021e8d24;
static const OwnerMethod callback_0220ca48 = &Owner::method_021f195c;
static const OwnerMethod callback_0220ca40 = &Owner::method_021ead30;
static const OwnerMethod callback_0220ca38 = &Owner::method_021eb4a4;
static const OwnerMethod callback_0220ca30 = &Owner::method_021eba0c;
static const OwnerMethod callback_0220ca28 = &Owner::method_021f1878;
static const OwnerMethod callback_0220ca20 = &Owner::method_021f18e0;
static const OwnerMethod callback_0220ca18 = &Owner::method_021f0dd0;
static const OwnerMethod callback_0220ca10 = &Owner::method_021e8f74;
static const OwnerMethod callback_0220ca08 = &Owner::method_021e5308;
static const OwnerMethod callback_0220ca00 = &Owner::method_021eac94;
static const OwnerMethod callback_0220c9f8 = &Owner::method_021f1194;
static const OwnerMethod callback_0220c9f0 = &Owner::method_021f19e0;
static const OwnerMethod callback_0220c9e8 = &Owner::method_021ec00c;
static const OwnerMethod callback_0220c9e0 = &Owner::method_022048d8;
static const OwnerMethod callback_0220c9d8 = &Owner::method_021ed910;
static const OwnerMethod callback_0220c9d0 = &Owner::method_021eec18;
static const OwnerMethod callback_0220c9c8 = &Owner::method_022061fc;
static const OwnerMethod callback_0220c9c0 = &Owner::method_021ea62c;
static const OwnerMethod callback_0220c9b8 = &Owner::method_021ebb04;
static const OwnerMethod callback_0220c9b0 = &Owner::method_021e45b0;
static const OwnerMethod callback_0220c9a8 = &Owner::method_021ebf20;
static const OwnerMethod callback_0220c9a0 = &Owner::method_021ecd5c;
static const OwnerMethod callback_0220c998 = &Owner::method_021ebe74;
static const OwnerMethod callback_0220c990 = &Owner::method_021e8aa8;
static const OwnerMethod callback_0220c988 = &Owner::method_021e8f74;
static const OwnerMethod callback_0220c980 = &Owner::method_021e6d8c;
static const OwnerMethod callback_0220c978 = &Owner::method_021e4768;
static const OwnerMethod callback_0220c970 = &Owner::method_021e400c;
static const OwnerMethod callback_0220c968 = &Owner::method_021e6670;
static const OwnerMethod callback_0220c960 = &Owner::method_021e700c;
static const OwnerMethod callback_0220c958 = &Owner::method_021e700c;
static const OwnerMethod callback_0220c950 = &Owner::method_021f0528;
static const OwnerMethod callback_0220c948 = &Owner::method_021ebe74;
static const OwnerMethod callback_0220c940 = &Owner::method_021f0804;
static const OwnerMethod callback_0220c938 = &Owner::method_021e9be0;
static const OwnerMethod callback_0220c930 = &Owner::method_021ebe74;
static const OwnerMethod callback_0220c928 = &Owner::method_021f0848;
static const OwnerMethod callback_0220c920 = &Owner::method_021f0bc4;
static const OwnerMethod callback_0220c918 = &Owner::method_021e700c;
static const OwnerMethod callback_0220c910 = &Owner::method_021eaf04;
static const OwnerMethod callback_0220c908 = &Owner::method_021e81ec;
static const OwnerMethod callback_0220c900 = &Owner::method_021e5414;
static const OwnerMethod callback_0220c8f8 = &Owner::method_021eb78c;
static const OwnerMethod callback_0220c8f0 = &Owner::method_021e401c;
static const OwnerMethod callback_0220c8e8 = &Owner::method_021eaa0c;
static const OwnerMethod callback_0220c8e0 = &Owner::method_021eac38;
static const OwnerMethod callback_0220c8d8 = &Owner::method_021e8dc0;
static const OwnerMethod callback_0220c8d0 = &Owner::method_02205ed0;
static const OwnerMethod callback_0220c8c8 = &Owner::method_02205be8;
static const OwnerMethod callback_0220c8c0 = &Owner::method_021f195c;
static const OwnerMethod callback_0220c8b8 = &Owner::method_021f09d8;
static const OwnerMethod callback_0220c8b0 = &Owner::method_021f19e0;
static const OwnerMethod callback_0220c8a8 = &Owner::method_021ec00c;
static const OwnerMethod callback_0220c8a0 = &Owner::method_022063c0;
static const OwnerMethod callback_0220c898 = &Owner::method_021e4428;
static const OwnerMethod callback_0220c890 = &Owner::method_021f1878;
static const OwnerMethod callback_0220c888 = &Owner::method_021e925c;
static const OwnerMethod callback_0220c880 = &Owner::method_021e925c;
static const OwnerMethod callback_0220c878 = &Owner::method_021e9f0c;
static const OwnerMethod callback_0220c870 = &Owner::method_021e925c;
static const OwnerMethod callback_0220c868 = &Owner::method_021e942c;
static const OwnerMethod callback_0220c860 = &Owner::method_021e4fc0;
#pragma force_active reset
extern "C" BaseMethod target_020c08ec;
struct Event_0220ebb0 {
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
    unsigned fields_928[14];
    BaseMethod action_984;
    unsigned fields_992[14];
    BaseMethod action_1048;
    unsigned fields_1056[14];
    BaseMethod action_1112;
    unsigned fields_1120[14];
    BaseMethod action_1176;
    unsigned fields_1184[14];
    BaseMethod action_1240;
    unsigned fields_1248[14];
    BaseMethod action_1304;
    unsigned fields_1312[14];
    BaseMethod action_1368;
    unsigned fields_1376[14];
    BaseMethod action_1432;
    unsigned fields_1440[14];
    BaseMethod action_1496;
    unsigned fields_1504[14];
    BaseMethod action_1560;
    unsigned fields_1568[14];
    BaseMethod action_1624;
    unsigned fields_1632[14];
    BaseMethod action_1688;
    unsigned fields_1696[14];
    BaseMethod action_1752;
    unsigned fields_1760[14];
    BaseMethod action_1816;
    unsigned fields_1824[14];
    BaseMethod action_1880;
    unsigned fields_1888[8];
};
#pragma define_section TABLE_0220ebb0 ".wwdata.0220ebb0" abs32 RW
#pragma section TABLE_0220ebb0 begin
extern "C" { const Event_0220ebb0 target_0220ebb0[] = {
    {{0x100010u, 0xa0a00b1u, 0x7fu, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_0220c8f0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x100010u, 0xa0a00b1u, 0x7b007fu, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_0220caa8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x100010u, 0xa0a00b1u, 0x7du, 0x0u, 0xffffffffu, 0xaeu}, static_cast<BaseMethod>(callback_0220cbc0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xf40010u, 0xa0a000au, 0x59u, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_0220c898), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xbb0010u, 0xc28000eu, 0xceu, 0x0u, 0x15001eu, 0x5u}, static_cast<BaseMethod>(callback_0220c9b0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xf10010u, 0xa0a0098u, 0xcbu, 0x0u, 0x150018u, 0x5u}, static_cast<BaseMethod>(callback_0220c978), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xe40010u, 0x81800b5u, 0x81u, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220cc98), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xe40010u, 0x81800b5u, 0x83u, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220c900), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xe40010u, 0x81800b5u, 0x8au, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220cac8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xea0010u, 0x81200b5u, 0x0u, 0x0u, 0xffffffffu, 0x28u}, static_cast<BaseMethod>(callback_0220c958), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xea0010u, 0x812000au, 0x0u, 0x0u, 0xffffffffu, 0x28u}, static_cast<BaseMethod>(callback_0220c918), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x160010u, 0x81200b5u, 0x6u, 0x0u, 0xffffffffu, 0x29u}, static_cast<BaseMethod>(callback_0220c908), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x160010u, 0x812000au, 0x6u, 0x0u, 0xffffffffu, 0x29u}, static_cast<BaseMethod>(callback_0220c838), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x160010u, 0x81200b5u, 0x3u, 0x0u, 0xffffffffu, 0x6u}, static_cast<BaseMethod>(callback_0220c848), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x160010u, 0x812000au, 0x3u, 0x0u, 0xffffffffu, 0x6u}, static_cast<BaseMethod>(callback_0220c828), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x9c0010u, 0x81200b5u, 0xcu, 0x0u, 0xffffffffu, 0xau}, static_cast<BaseMethod>(callback_0220c960), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x640010u, 0x81200b5u, 0xeu, 0x0u, 0xffffffffu, 0x6u}, static_cast<BaseMethod>(callback_0220cbb0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x84000cau, 0x8eu, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_0220c990), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x100010u, 0x80c00b5u, 0x97u, 0x0u, 0xffffffffu, 0x5u}, static_cast<BaseMethod>(callback_0220cb68), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa00010u, 0x81800b5u, 0x85u, 0x0u, 0xffffffffu, 0xbu}, static_cast<BaseMethod>(callback_0220c840), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x3b0010u, 0xa0a00b5u, 0xf5u, 0x0u, 0xffffffffu, 0xe1u}, static_cast<BaseMethod>(callback_0220ccd0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x500010u, 0xa0a00b5u, 0xf7u, 0x0u, 0xffffffffu, 0xe2u}, static_cast<BaseMethod>(callback_0220c968), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x6c0010u, 0xa0a00b5u, 0xf9u, 0x0u, 0xffffffffu, 0xe3u}, static_cast<BaseMethod>(callback_0220c980), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x100010u, 0xe0e000eu, 0xedu, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220ca50), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x100010u, 0x90d0045u, 0xefu, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220c8d8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x100010u, 0x90d0060u, 0xf1u, 0x0u, 0xffffffffu, 0x7u}, static_cast<BaseMethod>(callback_0220c818), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x480010u, 0x918000eu, 0xc7u, 0x0u, 0x150012u, 0xdu}, static_cast<BaseMethod>(callback_0220c988), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x780010u, 0x918000eu, 0xc9u, 0x0u, 0x150011u, 0xdu}, static_cast<BaseMethod>(callback_0220ccd8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xea0010u, 0x81200b5u, 0x0u, 0x0u, 0xffffffffu, 0x8u}, static_cast<BaseMethod>(callback_0220cfd0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x160010u, 0x81200b5u, 0x3u, 0x0u, 0xffffffffu, 0x6u}, static_cast<BaseMethod>(callback_0220c868), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220ebb0 end
struct Event_0220de30 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[14];
    BaseMethod action_152;
    unsigned fields_160[78];
    BaseMethod action_472;
    BaseMethod action_480;
    unsigned fields_488[6];
};
#pragma define_section TABLE_0220de30 ".wwdata.0220de30" abs32 RW
#pragma section TABLE_0220de30 begin
extern "C" { const Event_0220de30 target_0220de30[] = {
    {{0x300010u, 0xa0a00b1u, 0x9bu, 0x0u, 0x15001du, 0x5u}, static_cast<BaseMethod>(callback_0220cd50), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x420010u, 0xa0a00b1u, 0x9d0099u, 0x0u, 0x150014u, 0x5u}, static_cast<BaseMethod>(callback_0220c860), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x590010u, 0xa0a00b1u, 0xd200d0u, 0x0u, 0x150030u, 0x5u}, static_cast<BaseMethod>(callback_0220ca08), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa00010u, 0xb8u, 0xd6u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x860010u, 0xa9u, 0x68u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa00010u, 0xa9u, 0x6au, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xba0010u, 0xa9u, 0x6cu, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa00010u, 0xa0a00b6u, 0xd7u, 0x0u, 0x150019u, 0x5u}, static_cast<BaseMethod>(callback_0220c878), static_cast<BaseMethod>(callback_0220c830), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220de30 end
struct Event_0220d0b0 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[8];
};
#pragma define_section TABLE_0220d0b0 ".wwdata.0220d0b0" abs32 RW
#pragma section TABLE_0220d0b0 begin
extern "C" { const Event_0220d0b0 target_0220d0b0[] = {
    {{0x400010u, 0x910000eu, 0xc7u, 0x0u, 0xffffffffu, 0xdu}, static_cast<BaseMethod>(callback_0220ca10), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x600010u, 0x910000eu, 0xc9u, 0x0u, 0xffffffffu, 0xdu}, static_cast<BaseMethod>(callback_0220c800), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220d0b0 end
struct Event_0220f330 {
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
    unsigned fields_928[14];
    BaseMethod action_984;
    unsigned fields_992[30];
    BaseMethod action_1112;
    unsigned fields_1120[14];
    BaseMethod action_1176;
    unsigned fields_1184[14];
    BaseMethod action_1240;
    unsigned fields_1248[14];
    BaseMethod action_1304;
    unsigned fields_1312[14];
    BaseMethod action_1368;
    unsigned fields_1376[14];
    BaseMethod action_1432;
    unsigned fields_1440[14];
    BaseMethod action_1496;
    unsigned fields_1504[14];
    BaseMethod action_1560;
    unsigned fields_1568[14];
    BaseMethod action_1624;
    unsigned fields_1632[14];
    BaseMethod action_1688;
    unsigned fields_1696[14];
    BaseMethod action_1752;
    unsigned fields_1760[14];
    BaseMethod action_1816;
    unsigned fields_1824[14];
    BaseMethod action_1880;
    unsigned fields_1888[14];
    BaseMethod action_1944;
    unsigned fields_1952[14];
    BaseMethod action_2008;
    unsigned fields_2016[8];
};
#pragma define_section TABLE_0220f330 ".wwdata.0220f330" abs32 RW
#pragma section TABLE_0220f330 begin
extern "C" { const Event_0220f330 target_0220f330[] = {
    {{0x800010u, 0x40600060u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220c7e0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x500010u, 0x909004cu, 0x480038u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cfd8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x690010u, 0x909004cu, 0x480039u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cfe0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x820010u, 0x909004cu, 0x48003au, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220c870), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x9b0010u, 0x909004cu, 0x48003bu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220d000), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb40010u, 0x909004cu, 0x48003cu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220c7f8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x500010u, 0x9090065u, 0x48003du, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220c880), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x690010u, 0x9090065u, 0x48003eu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220c888), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x820010u, 0x9090065u, 0x48003fu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220d020), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x9b0010u, 0x9090065u, 0x480040u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220c808), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb40010u, 0x9090065u, 0x480041u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220c7e8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x500010u, 0x909007eu, 0x480042u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220c7f0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x690010u, 0x909007eu, 0x480043u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220c810), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x820010u, 0x909007eu, 0x480044u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220d048), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x9b0010u, 0x909007eu, 0x480045u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220d040), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb40010u, 0x909007eu, 0x480046u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220d038), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x500010u, 0x4cu, 0x4du, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x560010u, 0x52u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020c08ec, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x6f0010u, 0x52u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020c08ec, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x880010u, 0x52u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020c08ec, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa10010u, 0x52u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020c08ec, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xba0010u, 0x52u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020c08ec, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x560010u, 0x6bu, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020c08ec, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x6f0010u, 0x6bu, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020c08ec, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x880010u, 0x6bu, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020c08ec, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa10010u, 0x6bu, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020c08ec, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xba0010u, 0x6bu, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020c08ec, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x560010u, 0x84u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020c08ec, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x6f0010u, 0x84u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020c08ec, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x880010u, 0x84u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020c08ec, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa10010u, 0x84u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020c08ec, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xba0010u, 0x84u, 0xe4u, 0x0u, 0xffffffffu, 0xffffu}, target_020c08ec, {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220f330 end
struct Event_0220da70 {
    unsigned fields_0[102];
    BaseMethod action_408;
    unsigned fields_416[8];
};
#pragma define_section TABLE_0220da70 ".wwdata.0220da70" abs32 RW
#pragma section TABLE_0220da70 begin
extern "C" { const Event_0220da70 target_0220da70[] = {
    {{0x1000010u, 0x3eu, 0x5bu, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x1000010u, 0x20u, 0x55u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x1000010u, 0x40u, 0x55u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x1000010u, 0x60u, 0x55u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x1000010u, 0x80u, 0x55u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x1000010u, 0xa0u, 0x55u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x1000010u, 0x80c000fu, 0x5du, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cfe8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220da70 end
struct Event_0220dc30 {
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
    unsigned fields_352[8];
};
#pragma define_section TABLE_0220dc30 ".wwdata.0220dc30" abs32 RW
#pragma section TABLE_0220dc30 begin
extern "C" { const Event_0220dc30 target_0220dc30[] = {
    {{0x800010u, 0x86c0028u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cb58), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x86c003cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cfc8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x86c0050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cfc0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x86c0064u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cfb8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x86c0078u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cfb0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x86c008cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cfa8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220dc30 end
struct Event_0220e870 {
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
    unsigned fields_736[8];
};
#pragma define_section TABLE_0220e870 ".wwdata.0220e870" abs32 RW
#pragma section TABLE_0220e870 begin
extern "C" { const Event_0220e870 target_0220e870[] = {
    {{0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cf98), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cf90), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cf88), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cf80), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cf78), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cf70), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220ced0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220ced8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cf50), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cf58), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cf48), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x7a0010u, 0x8620050u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cf40), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220e870 end
struct Event_0220e2f0 {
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
    unsigned fields_608[8];
};
#pragma define_section TABLE_0220e2f0 ".wwdata.0220e2f0" abs32 RW
#pragma section TABLE_0220e2f0 begin
extern "C" { const Event_0220e2f0 target_0220e2f0[] = {
    {{0x4c0010u, 0x830002cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cb48), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb40010u, 0x830002cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cf28), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x4c0010u, 0x8300044u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cf20), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb40010u, 0x8300044u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cf18), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x4c0010u, 0x830005cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cf10), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb40010u, 0x830005cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cf08), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x4c0010u, 0x8300074u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cf00), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb40010u, 0x8300074u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cef8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x4c0010u, 0x830008cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cef0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb40010u, 0x830008cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cee8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220e2f0 end
struct Event_0220d4f0 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[14];
    BaseMethod action_88;
    unsigned fields_96[14];
    BaseMethod action_152;
    unsigned fields_160[14];
    BaseMethod action_216;
    unsigned fields_224[8];
};
#pragma define_section TABLE_0220d4f0 ".wwdata.0220d4f0" abs32 RW
#pragma section TABLE_0220d4f0 begin
extern "C" { const Event_0220d4f0 target_0220d4f0[] = {
    {{0x800010u, 0x864002cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cb18), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x8640044u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220c938), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x864005cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cec8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x8640074u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cec0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220d4f0 end
struct Event_0220fb30 {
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
#pragma define_section TABLE_0220fb30 ".wwdata.0220fb30" abs32 RW
#pragma section TABLE_0220fb30 begin
extern "C" { const Event_0220fb30 target_0220fb30[] = {
    {{0x580010u, 0x3du, 0xe5u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x3du, 0xe6u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x3du, 0xe7u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x3du, 0xe8u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x3du, 0xe5u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x3du, 0xe6u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x3du, 0xe7u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x3du, 0xe8u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x8du, 0xe5u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x8du, 0xe6u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x8du, 0xe7u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x8du, 0xe8u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x8du, 0xe5u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x8du, 0xe6u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x8du, 0xe7u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x8du, 0xe8u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x5d0010u, 0x3du, 0x73u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xae0010u, 0x3du, 0x73u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x5d0010u, 0x8du, 0x73u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xae0010u, 0x8du, 0x73u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x2025003du, 0x75u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220ceb0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x2025003du, 0x75u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cea8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x2025008du, 0x75u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cea0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa90010u, 0x2025008du, 0x75u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220ce98), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220fb30 end
struct Event_0220e070 {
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
    unsigned fields_480[8];
};
#pragma define_section TABLE_0220e070 ".wwdata.0220e070" abs32 RW
#pragma section TABLE_0220e070 begin
extern "C" { const Event_0220e070 target_0220e070[] = {
    {{0x3c0010u, 0x8200048u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220ce88), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x8200048u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220ce80), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xc40010u, 0x8200048u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220ce78), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x300010u, 0x8130090u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220ce70), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x580010u, 0x8130090u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220ce68), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x8130090u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220ce60), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xa80010u, 0x8130090u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220ce58), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xd00010u, 0x8130090u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220ce50), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220e070 end
struct Event_0220d630 {
    unsigned fields_0[70];
    BaseMethod action_280;
    BaseMethod action_288;
    unsigned fields_296[6];
};
#pragma define_section TABLE_0220d630 ".wwdata.0220d630" abs32 RW
#pragma section TABLE_0220d630 begin
extern "C" { const Event_0220d630 target_0220d630[] = {
    {{0x800010u, 0x60u, 0x36u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x2a0010u, 0x82u, 0xb2u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xd00010u, 0x82u, 0xb3u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xd60010u, 0x3eu, 0xb5u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x230010u, 0xa080072u, 0xa1u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220ce40), static_cast<BaseMethod>(callback_0220ce38), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220d630 end
struct Event_0220d770 {
    unsigned fields_0[70];
    BaseMethod action_280;
    BaseMethod action_288;
    unsigned fields_296[12];
    BaseMethod action_344;
    BaseMethod action_352;
    unsigned fields_360[6];
};
#pragma define_section TABLE_0220d770 ".wwdata.0220d770" abs32 RW
#pragma section TABLE_0220d770 begin
extern "C" { const Event_0220d770 target_0220d770[] = {
    {{0x800010u, 0x60u, 0x36u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x2a0010u, 0x82u, 0xb2u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xd00010u, 0x82u, 0xb3u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xd60010u, 0x3eu, 0xb5u, 0x0u, 0xffffffffu, 0xffffu, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x1e0010u, 0xa080072u, 0x9fu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220ce20), static_cast<BaseMethod>(callback_0220ce18), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x230010u, 0xa080072u, 0xa1u, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cab8), static_cast<BaseMethod>(callback_0220ce08), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220d770 end
struct Event_0220d238 {
    unsigned fields_0[6];
    BaseMethod action_24;
    unsigned fields_32[8];
};
#pragma define_section TABLE_0220d238 ".wwdata.0220d238" abs32 RW
#pragma section TABLE_0220d238 begin
extern "C" { const Event_0220d238 target_0220d238[] = {
    {{0x800010u, 0x60800060u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cde8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220d238 end
struct Event_0220d070 {
    unsigned fields_0[6];
    BaseMethod action_24;
    BaseMethod action_32;
    unsigned fields_40[6];
};
#pragma define_section TABLE_0220d070 ".wwdata.0220d070" abs32 RW
#pragma section TABLE_0220d070 begin
extern "C" { const Event_0220d070 target_0220d070[] = {
    {{0x800010u, 0x80800060u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cdd8), static_cast<BaseMethod>(callback_0220cdd0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220d070 end
struct Event_0220d8f0 {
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
    unsigned fields_288[8];
};
#pragma define_section TABLE_0220d8f0 ".wwdata.0220d8f0" abs32 RW
#pragma section TABLE_0220d8f0 begin
extern "C" { const Event_0220d8f0 target_0220d8f0[] = {
    {{0x280010u, 0x8160068u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cdc0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x540010u, 0x8160068u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cdb8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x8160068u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220ca88), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xac0010u, 0x8160068u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cda8), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xd80010u, 0x8160068u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cda0), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220d8f0 end
struct Event_0220e5b0 {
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
    unsigned fields_480[8];
};
#pragma define_section TABLE_0220e5b0 ".wwdata.0220e5b0" abs32 RW
#pragma section TABLE_0220e5b0 begin
extern "C" { const Event_0220e5b0 target_0220e5b0[] = {
    {{0x800010u, 0x8080038u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cd90), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xac0010u, 0x808003cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cd88), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xb00010u, 0x8080068u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cd80), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xac0010u, 0x8080094u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cd78), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x800010u, 0x8080098u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cd70), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x540010u, 0x8080094u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cd68), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x500010u, 0x8080068u, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cd60), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x540010u, 0x808003cu, 0xffffu, 0x0u, 0xffffffffu, 0xffffu}, static_cast<BaseMethod>(callback_0220cd58), {0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u}},
}; }
#pragma section TABLE_0220e5b0 end
