/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CollectScoredMenuEntries ov002_021ebc28_usa_CollectScoredMenuEntries_v0
/* NAMES END */
typedef unsigned char u8;struct Entry{signed char bank,index;unsigned short score;char text[44];};typedef int (*Query)(u8*,int,int,int);

/* The unused arrays only reproduce constant data CodeWarrior emitted around
   this function's tables in the file's .rodata; their copies are optimised away. */
extern "C" int CollectScoredMenuEntries(void*,u8* data,Entry* entries,int category,Query available,Query score){int limits[2]={90,90};int types[2]={0,1};signed char banks[2]={0,1};int k0[2]={4653111,87};int k1[2]={546,530};int k2[2]={2,9999};int k3[2]={10,2};int k4[2]={0,1};int k5[2]={3866672,6094930};int count=0;for(int i=0;i<2;i++){for(int j=0;j<limits[i];j++){if(available(data,types[i],category,j)){Entry* entry=entries+count;entry->bank=banks[i];entry->index=j;entry->score=score(data,types[i],category,j);count++;}}}return count;}
