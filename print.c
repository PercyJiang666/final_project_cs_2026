
#include<stdio.h>
#include<stdlib.h>

#include"print.h"

#include"link_list.h"
#include"cart.h"
#include"product.h"
#include"string_func.h"

void print_product(product *p){
    fprintf(output,"pro:");
    fprintf(output," stock:%d price:%d pid:%s nam:%s\n",p->stock,p->price,p->pid,p->nam);
}
void print_batch(batch *b){
    //fprintf(stderr,"cost:%d quantity:%d batch_id:%d\n",b->cst,b->quan,b->bid);
    fprintf(output,"  #%d qty=%d cost=%d\n",b->bid,b->quan,b->cst);
}
void print_link_list(head* h){
    list* now = h->nxt;
    while(now!=NULL){
        print_batch(&now->b);
        now = now->nxt;
    }
}
void print_whole_list(head* fir_head){
    head* now = fir_head->nxt_h;
    while(now!=NULL){
        print_product(&now->p);
        print_link_list(now);
        now = now->nxt_h;
    }
}
void print_cart(cart* c){
    fprintf(output,"product amount:%d cid:%s\n",c->amount,c->cid);
    for(int i=0;i<c->amount;i++){
        fprintf(output,"pid:%s quan:%d\n",c->pids[i],c->quan[i]);
    }
}
void print_carts(carts* cs){
    fprintf(output,"cart amount: %d\n",10);
    for(int i=0;i<10;i++)print_cart(&cs->cs[i]);
}
void report(head* fir_head){
    fprintf(output,"REPORT\n");
    //  <pid> stock=<stock> value=<value>
    for(head *now = fir_head->nxt_h;now!=NULL;now=now->nxt_h){
        if(now->p.stock==0)continue;
        int val = get_value(now);
        fprintf(output,"  %s stock=%d value=%d\n",now->p.pid,now->p.stock,val);
    }
    fprintf(output,"REVENUE %d\n",revenue);
    fprintf(output,"COGS %d\n",cogs);
    fprintf(output,"GIFTCOST %d\n",giftcost);
    fprintf(output,"PROFIT %d\n",revenue-cogs-giftcost);
}
void query(char *s,head* fir_head){
    int pr = find_first_empty(s);
    s[pr] = '\0';
    head *h = find_head_with_pid(s,fir_head);
    if(h==NULL){
        fprintf(output,"ERR NO_PRODUCT\n");
        return ;
    } 
    fprintf(output,"QUERY %s %s ",h->p.pid,h->p.nam);
    fprintf(output,"price=");
    if(h->p.price==-1)fprintf(output,"none ");
    else fprintf(output,"%d ",h->p.price);
    fprintf(output,"stock=%d\n",h->p.stock);
    print_link_list(h);
    
}
