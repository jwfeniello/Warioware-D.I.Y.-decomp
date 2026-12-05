typedef unsigned char u8;typedef signed char s8;struct Rhythm{u8 count,unused[2],mask;};struct Voice{u8 count;s8 note;u8 mask;};struct Kit{Voice voices[4];};

extern "C" void ov018_021f9f20_usa_FillSoundRhythmNotes_v0(u8* s,s8* out){Rhythm r=(*(Rhythm**)(s+0x3568))[(s8)s[0x3519]];for(int i=0;i<4;i++){s8 note=(s8)s[0x351e + 7*i];if(note<4)note+=12;int used=0;s8* row=out+i*8;for(int j=0;j<8;j++){out[i*8+j]=-1;if(((r.mask>>(7-j))&1)&&used<r.count){out[i*8+j]=note;used++;}}}}
