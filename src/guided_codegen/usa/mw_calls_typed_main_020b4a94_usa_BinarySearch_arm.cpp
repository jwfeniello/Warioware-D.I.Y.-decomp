/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BinarySearch main_020b4a94_usa_BinarySearch
/* NAMES END */
typedef unsigned char u8;typedef unsigned int u32;
struct Record {unsigned start,span,info;};
extern "C" Record *BinarySearch(Record *table,int count,unsigned pc){
 int low=0,high=count-1;
 while(low<=high){int mid=(low+high)>>1;Record *r=&table[mid];
 if(pc<r->start)high=mid-1;
 else if(pc>r->start+(r->span&~1u))low=mid+1;
 else return r;}return 0;
}
