#include"cart.h"
#include<stdio.h>
#include<stdlib.h>
#include"product.h"
#include"link_list.h"
#include"string_func.h"
#include"print.h"
static const float CIC = 1.5; //CART_INCREAS_CONST
void delete_all_cart(carts* cs){
    for(int i=0;i<10;i++)
        delete_cart(&cs->cs[i]);
}
void delete_cart(cart* c){
    free(c->pids);
    free(c->quan);
    c->pids = NULL;
    c->quan = NULL;
    c->size = -1;
    c->amount = 0;
    c->cid[0] = '\0';
}
carts* new_carts(){
    carts* cs = malloc(sizeof(carts));
    for(int i=0;i<10;i++){
        cs->cs[i].cid[0] = '\0';
        cs->cs[i].pids = NULL;
        cs->cs[i].quan = NULL;
        cs->cs[i].size = -1;
        cs->cs[i].amount = 0;
    }
        
    return cs;
}
void sort_cart_item(cart* c){
    for(int i=0;i<c->amount;i++){
        for(int j=0;j<c->amount-i-1;j++){
            if(smaller(c->pids[j+1],c->pids[j])){
                char* tmpc = c->pids[j];
                int tmpq = c->quan[j];
                c->pids[j] = c->pids[j+1];
                c->quan[j] = c->quan[j+1];
                c->pids[j+1] = tmpc;
                c->quan[j+1] = tmpq;
            }
        }
    }
}
void resize(cart* c,int size){
    c->pids = realloc(c->pids,sizeof(char*)*size);
    c->quan = realloc(c->quan,sizeof(int)*size);
    c->size = size;
}
void add_cart(char* s,carts* cs){
    int cr = find_first_empty(s);
    s[cr] = '\0';
    int id = 0;
    for(int i=0;i<10;i++)
        if(cs->cs[i].size==-1){
            id = i;
            break;
        }
    
    //make resize of carts
    copy_a_to_b(s,cs->cs[id].cid);
    resize(&cs->cs[id],2);
    cs->cs[id].amount = 0;
    //fprintf(stderr,"%d\n",cs->size);
    //fprintf(stderr,"%s\n",cs->cs[id].cid);
    fprintf(output,"OK CART %s\n",cs->cs[id].cid);
}
cart* find_cart_with_cid(char cid[],carts* cs){
    for(int i=0;i<10;i++)
        if(cs->cs[i].size!=-1&&same_string(cs->cs[i].cid,cid))return cs->cs+i;
    return NULL;
}
int find_quan_in_cart_with_pid(char *s,cart* c){
    for(int i=0;i<c->amount;i++){
        //fprintf(stderr,"    fqicwp:%s\n",c->pids[i]);
        if(same_string(s,c->pids[i]))return c->quan[i];
        
    }
    return 0;
}
int add_product_to_cart(cart* c,char* pid,int qty){
    for(int i=0;i<c->amount;i++){
        if(same_string(c->pids[i],pid)){
            c->quan[i]+=qty;
            return c->quan[i];
        }
    }
    
    c->amount++;
    if(c->amount>c->size)resize(c,c->size*CIC);    
    int id = c->amount-1;
    c->pids[id] = pid;
    c->quan[id] = qty;
    return qty;
}
void add(char* s,carts* cs,head* fir_head){
    int cr = find_first_empty(s);
    int pr = find_first_empty(s+cr+1)+cr+1;
    int qr = find_first_empty(s+pr+1)+pr+1;
    s[cr] = s[pr] = s[qr] = '\0';
    cart* c = find_cart_with_cid(s,cs);
    if(c==NULL){
        fprintf(output,"ERR NO_CART\n");
        return;
    }
    head* h;
    if((h = find_head_with_pid(s+cr+1,fir_head))==NULL){
        fprintf(output,"ERR NO_PRODUCT\n");
        return;
    }
    //fprintf(stderr,"cid:%s pid:%s qty:%lld\n",c->cid,s+cr+1,toint(s+pr+1));
    int qty = toint(s+pr+1);
    qty = add_product_to_cart(c,h->p.pid,qty);
    //print_carts(cs);
    fprintf(output,"OK ADD %s %s %d\n",s,s+cr+1,qty);
}
