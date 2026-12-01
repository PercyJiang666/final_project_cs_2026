#ifndef LINK_LIST_H
#define LINK_LIST_H
#include"product.h"
extern promotion pro;
extern int batch_cnt;
typedef struct list{
    struct list* nxt;
    struct list* prv;
    struct head* head;
    batch b;
}list;
typedef struct head{
    struct head* nxt_h;
    struct head* prv_h;
    list* nxt;
    list *tail;
    product p;
}head;
int find_product_cnt(head* fir_head);
void free_node(list* l);
void delete_list(list* l);
void delete_whole_head(head* h);
head* find_head_with_pid(char pid[],head* fir_head);
void swap_head(head* l, head* r);
int get_head_list_length(head* fir_head);
void sort_link_list(head* fir_head);
head* new_head();
list* new_list();
head* add_product(product *p,head* fir_head);
list* add_batch(char *p,char *n,int q,int u,head* fir_head,int bid);
int get_value(head* h);



#endif