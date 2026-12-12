/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillChordRootRhythmTrack ov018_021f9f20_usa_FillSoundRhythmNotes_v0
/* NAMES END */
typedef unsigned char u8;typedef signed char s8;struct Rhythm{u8 count,unused[2],mask;};struct Voice{u8 count;s8 note;u8 mask;};struct Kit{Voice voices[4];};

extern "C" void FillChordRootRhythmTrack(u8* s,s8* out){
    Rhythm r=(*(Rhythm**)(s+0x3568))[(s8)s[0x3519]];
    for(int i=0;i<4;i++){
        s8* row;
        int used=0;
        s8 note=(s8)s[0x351e + 7*i];
        row=out+i*8;
        if(note<4)note+=12;
        for(int j=0;j<8;j++){
            if(((r.mask>>(7-j))&1)&&used<r.count){row[j]=note;used++;}
            else row[j]=-1;
        }
    }
}
