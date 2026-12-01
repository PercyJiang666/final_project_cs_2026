#ifndef CART_H
#define CART_H
#include"product.h"
#include"link_list.h"
typedef struct cart{
    char cid[MAX_NAME_SIZE];
    char** pids;
    int* quan;
    int size;
    int amount;
}cart;
typedef struct carts{
    cart cs[10];
}carts;
void delete_all_cart(carts* cs);
void delete_cart(cart* c);
carts* new_carts();
void sort_cart_item(cart* c);
void resize(cart* c,int size);
void add_cart(char* s,carts* cs);
cart* find_cart_with_cid(char cid[],carts* cs);
int find_quan_in_cart_with_pid(char *s,cart* c);
int add_product_to_cart(cart* c,char* pid,int qty);
void add(char* s,carts* cs,head* fir_head);


#endif