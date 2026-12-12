/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GenerateChordSequence_021f9a60 ov018_021f9a60_usa_GenerateChordSequence_v0
#define ChooseWeightedChord target_021faedc
/* NAMES END */
typedef unsigned char u8;struct Notes{u8 n[5];};struct Chord{u8 root,kind;Notes notes;};extern "C" void ChooseWeightedChord(Chord*,u8*,u8,u8,u8);

extern "C" void GenerateChordSequence_021f9a60(u8*s){u8 allowed=0x25,follow=0,tones=0;switch(s[0x350e]){case 0:allowed|=10;follow|=27;tones=64;break;case 1:allowed|=10;follow=27;tones=4;break;case 2:follow|=25;tones=102;break;case 3:tones=124;break;case 4:allowed|=10;tones=100;break;case 5:allowed|=10;follow|=27;tones=64;break;}
for(int i=0;i<s[0x350f];++i){Chord c;ChooseWeightedChord(&c,s,allowed,follow,tones);u8*b=s+i*7;Chord*p=(Chord*)(b+0x351c);b[0x351c]=c.root;b[0x351d]=c.kind;*(Notes*)(b+0x351e)=c.notes;u8 key=p->root;if(key&0x25){if(i>0&&(p[-1].root&0x25))allowed=10;else allowed=127;}else if(key&10){if(i>0&&(p[-1].root&10))allowed=80;else allowed=key|80;}else if(key&80){if(i>0&&(p[-1].root&80))allowed=37;else allowed=key|37;}if(!s[0x3510]){if(i==s[0x350f]-2)allowed&=125;}else if(key==64)allowed&=65;switch(s[0x350e]){case 3:allowed=3;break;case 2:if(i)allowed|=key;else allowed=key;follow=key;break;}}}
