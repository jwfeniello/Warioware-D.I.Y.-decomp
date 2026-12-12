/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BuildSoundPatternBeatMasks ov018_021f6f18_usa_BuildSoundPatternBeatMasks
#define gMusicSong target_021a2c1c
/* NAMES END */

typedef unsigned char u8;extern "C" u8 *gMusicSong;extern "C" void BuildSoundPatternBeatMasks(u8 *editor){for(int pattern=0;pattern<gMusicSong[6];++pattern){for(int beat=0;beat<8;++beat){signed char *notes=(signed char*)(gMusicSong+7+pattern*0x114)+beat*4;for(int track=0;track<4;++track){u8 mask=0;if(notes[track*32+0]!=-1)mask|=1;if(notes[track*32+1]!=-1)mask|=2;if(notes[track*32+2]!=-1)mask|=4;if(notes[track*32+3]!=-1)mask|=8;editor[0x1c620+pattern*8+beat+track*192]=mask;}u8 mask=0;for(int track=0;track<4;++track){if(notes[track*32+128]!=-1)mask|=1;if(notes[track*32+129]!=-1)mask|=2;if(notes[track*32+130]!=-1)mask|=4;if(notes[track*32+131]!=-1)mask|=8;}editor[0x1c920+pattern*8+beat]=mask;}}*(int*)(editor+0x1c9e0)=0x2f000;}
