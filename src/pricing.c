
#include<stdio.h>
#include<stdlib.h>

#include"pricing.h"

#include"link_list.h"
#include"stdio.h"
#include"string_func.h"
#include"print.h"
void price(char s[],head* fir_head){
    int pir = find_x(s," ");
    int pr = find_first_empty(s+pir) + pir;
    s[pir-1] = s[pr] = '\0';
    //printf("%s %s\n",s,s+pir);
    head* h = find_head_with_pid(s,fir_head);
    if(h==NULL){
        fprintf(output,"ERR NO_PRODUCT\n");
        return;
    }
    h->p.price = toint(s+pir);
    fprintf(output,"OK PRICE %s %d\n",s,h->p.price);
}
void promo(char s[],head* fir_head){
    int ar = find_x(s," ");
    int nr = find_x(s+ar," ")+ar;
    int br = find_x(s+nr," ")+nr;
    int pr = find_first_empty(s+br)+br;
    s[ar-1] = s[nr-1] = s[br-1] = s[pr] = '\0';
    //printf("%s %s %s %s\n",s,s+ar,s+nr,s+br);
    head* A = find_head_with_pid(s,fir_head);
    head* B = find_head_with_pid(s+nr,fir_head);
    if(A==NULL||B==NULL){
        fprintf(output,"ERR NO_PRODUCT\n");
        return;
    }
    pro.pA = A;
    pro.pB = B;
    pro.n = toint(s+ar);
    pro.p = toint(s+br);  
    //printf("%s %d %d\n",A->p.pid,toint(s+ar),toint(s+br));
    fprintf(output,"OK PROMO\n");
}
