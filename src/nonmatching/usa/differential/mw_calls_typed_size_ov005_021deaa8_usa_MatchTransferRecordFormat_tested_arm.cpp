extern "C" unsigned target_020ab40c(const char*);

extern "C" int ov005_021deaa8_usa_MatchTransferRecordFormat(const char* text,const char* pattern){if(!text||!pattern)return 0;for(unsigned i=0;i<target_020ab40c(pattern);i++){char p=pattern[i];if(p==46)break;int ok;if(p==48){char c=text[i];ok=0;if(c>=48&&c<=57)ok=1;}else ok=text[i]==p?1:0;if(!ok)return 0;}return 1;}