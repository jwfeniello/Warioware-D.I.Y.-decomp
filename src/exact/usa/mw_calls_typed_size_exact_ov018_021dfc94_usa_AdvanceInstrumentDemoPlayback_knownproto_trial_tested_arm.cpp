/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceInstrumentDemoPlayback_021dfc94 ov018_021dfc94_usa_AdvanceInstrumentDemoPlayback_v0
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetVolume target_0208c368
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;typedef signed char s8;struct Track{u8 data[276];};struct InstrumentDemo{s8 volume,pad[3],notes[16];};struct DrumDemo{s8 volume,pad[3],notes[16][4];};extern "C"{extern InstrumentDemo target_021fbcf8[];extern DrumDemo target_021fb858[];extern u8 target_0219f010[],target_021fb128[];void NNS_SndArcPlayerStartSeqArcEx(u8*,int,int,int,int,int),NNS_SndPlayerSetVolume(u8*,int),SetEntryAnimation(u8*,int,int);}

extern "C" void AdvanceInstrumentDemoPlayback_021dfc94(u8*s,u8*clock){if(!target_0219f010[208]||*(int*)(clock+12)<0x7800||*(int*)(s+0x8278)>=16)return;*(int*)(clock+12)-=0x7800;if(s[0x8276]){int channel=*(int*)(s+0x8270);

if(channel!=4){u8*song=*(u8**)(s+0x8268);int pattern=*(int*)(s+0x826c);int inst=(song+pattern*0x114+channel)[0x111];int note=((s8*)target_021fbcf8+inst*20)[*(int*)(s+0x8278)+4];int volume=target_021fbcf8[inst].volume;if(note!=-1){NNS_SndArcPlayerStartSeqArcEx(s+0x8240+channel*8,11,-1,-1,inst/8,inst%8*25+note);NNS_SndPlayerSetVolume(s+0x8240+*(int*)(s+0x8270)*8,target_021fb128[volume]);SetEntryAnimation(s+0x458,0,1);}}
else{
//PERM_BEGIN
u8*song=*(u8**)(s+0x8268);int pattern=*(int*)(s+0x826c);int kit=((Track*)song)[pattern].data[0x115];int volume=*((s8*)target_021fb858+kit*0x44);for(int i=0;i<4;++i){int drum=((s8*)target_021fb858+kit*0x44+i)[*(int*)(s+0x8278)*4+4];if(drum!=-1){NNS_SndArcPlayerStartSeqArcEx(s+0x8260,15,-1,-1,6,kit*14+drum);NNS_SndPlayerSetVolume(s+0x8260,target_021fb128[volume]);SetEntryAnimation(s+0x3eb0,0,1);}}}
//PERM_END
++*(int*)(s+0x8278);}else *(int*)(s+0x8278)=16;}
