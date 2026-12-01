#ifndef DATAIO_H
#define DATAIO_H
struct head;
struct cart;
struct carts;
void store_stock_file(char *s,struct head* fir_head);
void import(char *s,struct head* fir_head);
void save(char *s,struct head* fir_head);
void load(char *s,struct head* fir_head,struct carts* cs);
void quit(struct head* fir_head,struct carts* cs);



#endif
