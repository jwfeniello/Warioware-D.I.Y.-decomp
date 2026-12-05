typedef unsigned char u8;struct Entry{signed char bank,index;unsigned short score;char text[44];};typedef int (*Query)(u8*,int,int,int);extern "C" const u8 target_021ed24c[];
struct Banks{signed char a[2];};struct Nums{int a[2];};

extern "C" int ov002_021ebc28_usa_CollectScoredMenuEntries_v0(void*,u8* data,Entry* entries,int category,Query available,Query score){Nums limits=*(Nums*)(target_021ed24c+52);Banks banks=*(Banks*)(target_021ed24c+0);Nums types=*(Nums*)(target_021ed24c+44);int count=0;for(int i=0;i<2;i++){for(int j=0;j<limits.a[i];j++){if(available(data,types.a[i],category,j)){Entry* entry=entries+count;entry->bank=banks.a[i];entry->index=j;entry->score=score(data,types.a[i],category,j);count++;}}}return count;}
