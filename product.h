#ifndef PRODUCT_H
#define PRODUCT_H
#define MAX_NAME_SIZE 20
extern int BID;
extern int revenue;
extern int cogs;
extern int giftcost;
struct head;
typedef struct promotion{
    int n;
    int p;
    struct head* pA;
    struct head* pB;
}promotion;
typedef struct product{
    int stock;
    int price;
    char pid[MAX_NAME_SIZE];
    char nam[MAX_NAME_SIZE];
}product;
typedef struct batch{
    int cst;
    int quan;
    int bid;
}batch;
#endif