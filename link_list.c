#include<stddef.h>
#include<stdio.h>
#include<stdlib.h>

#include"link_list.h"
#include"string_func.h"
#include"product.h"
#include"stdlib.h"
#include"string_func.h"
extern promotion pro;
extern int batch_cnt;

int find_product_cnt(head* fir_head){
    int cnt = 0;
    for(head* now = fir_head->nxt_h;now!=NULL;now = now->nxt_h){
        cnt++;
    }
    return cnt;
}
void free_node(list* l){
    //fprintf(stderr,"%d is freed\n",l->b.bid);
    if(l==NULL)return;
    if(l->head->nxt==l)l->head->nxt = l->nxt;
    if(l->head->tail == l)l->head->tail = NULL;
    if(l->nxt!=NULL)l->nxt->prv = l->prv;
    if(l->prv!=NULL)l->prv->nxt = l->nxt;
    free(l);
}
void delete_list(list* l){
    if(l==NULL)return;
    delete_list(l->nxt);
    free(l);
}
void delete_whole_head(head* h){
    if(h==NULL)return;
    delete_whole_head(h->nxt_h);
    delete_list(h->nxt);
    free(h);
}
head* find_head_with_pid(char pid[],head* fir_head){
    if(fir_head->nxt_h == NULL)return NULL;
    head* now = fir_head->nxt_h;
    while(now!=NULL){
        if(same_string(now->p.pid,pid))return now;
        now = now->nxt_h;
    }
    return NULL;
}
void swap_head(head* l, head* r){
    l->prv_h->nxt_h = r;
    if(r->nxt_h!=NULL)r->nxt_h->prv_h = l;
    l->nxt_h = r->nxt_h;
    r->nxt_h = l;
    r->prv_h = l->prv_h;
    l->prv_h = r;

}
int get_head_list_length(head* fir_head){
    head* t1 = fir_head->nxt_h;
    int len = 0;
    while(t1!=NULL){
        len++;
        t1 = t1->nxt_h;
    }
    return len;
}
void sort_link_list(head* fir_head){
    if(fir_head->nxt_h == NULL)return;
    int len = get_head_list_length(fir_head);
    head* t2;
    for(int i=0;i<len;i++){
        t2 = fir_head->nxt_h;
        for(int j=0;j<len-i-1;j++){
            if(smaller(t2->nxt_h->p.pid,t2->p.pid))swap_head(t2,t2->nxt_h);
            t2 = t2->nxt_h;
        }
    }
    /*while(t1->nxt_h!=NULL){
        t2 = fir_head->nxt_h;
        while(t2->nxt_h!=NULL){
            if(smaller(t2->nxt_h->p.pid,t2->p.pid))swap_head(t2,t2->nxt_h);
            t2 = t2->nxt_h;
        }
        t1 = t1->nxt_h;
    }*/
}
head* new_head(){
    head* h = malloc(sizeof(head));
    h->nxt_h = NULL;
    h->nxt = NULL;
    h->tail = NULL;
    h->p.price = -1;
    h->prv_h = NULL;
    return h;
}
list* new_list(){
    list* l = malloc(sizeof(list));
    l->nxt = NULL;
    l->prv = NULL;
    l->head = NULL;
    return l;
}

head* add_product(product *p,head* fir_head){
    head* now = fir_head;
    while(now->nxt_h!=NULL){
        now = now->nxt_h;
        //fprintf(stderr,"hi ");
        if(same_string(now->p.pid,p->pid)){
            //fprintf(stderr,"\n");
            now->p.stock += p->stock;
            //print_product(&now->p);
            return now;
        }
        //fprintf(stderr,"hi2\n");
    }
    //fprintf(stderr,"hi3\n");
    now->nxt_h = new_head();
    now->nxt_h->prv_h = now;
    now = now->nxt_h;
    now->p = *p;
    //print_product(&now->p);
    return now;
}
list* add_batch(char *p,char *n,int q,int u,head* fir_head,int bid){
    product pro = {.price=-1};
    copy_a_to_b(p,pro.pid);
    copy_a_to_b(n,pro.nam);
    pro.stock = q;
    head* h = add_product(&pro,fir_head);
    list* now;
    batch bat;
    bat.bid = bid;
    bat.cst = u;
    bat.quan = q;
    if(h->tail == NULL){
        h->nxt = new_list();
        now = h->nxt;
        now->b = bat;
        h->tail = now;
        now->head = h;
        return now;
    }
    
    now = h->tail;
    now->nxt = new_list();
    now->nxt->prv = now;
    now = now->nxt;
    now->head = h;
    now->b =bat;
    h->tail = now;
    return new_list();
}
int get_value(head* h){
    list* now = h->nxt;
    int val = 0;
    while(now!=NULL){
        val+=now->b.cst*now->b.quan;
        now = now->nxt;
    }
    return val;
}

