#ifndef CHECKOUT_H
#define CHECKOUT_H
struct head;
struct cart;
struct carts;
int check_price_and_stock(struct cart* c,struct head* fir_head);
int get_total(struct cart* c,struct head* fir_head);
int take_product(char* pid,int quan,struct head* fir_head);
int take_stock(struct cart* c,struct head* fir_head);
int find_gift(struct head* fir_head);
void checkout(char* s,struct carts* cs,struct head* fir_head);


#endif