#ifndef PRINT_H
#define PRINT_H
#include<stdio.h>

struct product;
struct batch;
struct head;
struct cart;
struct carts;

extern FILE* output;
void print_product(struct product *p);
void print_batch(struct batch *b);
void print_link_list(struct head* h);
void print_whole_list(struct head* fir_head);
void print_cart(struct cart* c);
void print_carts(struct carts* cs);
void report(struct head* fir_head);
void query(char *s,struct head* fir_head);
#endif