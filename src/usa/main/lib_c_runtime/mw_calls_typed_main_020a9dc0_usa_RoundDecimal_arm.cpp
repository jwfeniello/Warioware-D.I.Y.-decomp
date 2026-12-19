/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define round_decimal main_020a9dc0_usa_RoundDecimal
/* NAMES END */
struct Decimal {signed char sign,pad;short exponent;unsigned char length;signed char text[36];};
extern "C" void round_decimal(Decimal *dec,int digits){
 if(digits<0){zero:dec->exponent=0;dec->length=1;dec->text[0]='0';return;}
 int length=dec->length;if(digits>=length)return;
 signed char *text=dec->text; signed char *p=text+digits+1;
 signed char digit=*--p-'0';int carry;
 if(digit==5){
 signed char *q=text+length;do{--q;}while(q>p && *q=='0');
 carry=(q==p)?(p[-1]&1):1;
 }else carry=digit>5;
 while(digits){
 digit=*--p-'0'+carry;carry=digit>9;
 if(carry || digit==0)--digits;else{*p=digit+'0';break;}
 }
 if(carry){++dec->exponent;dec->length=1;dec->text[0]='1';return;}
 if(!digits)goto zero;
 dec->length=digits;
}
