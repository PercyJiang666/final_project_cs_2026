#include<stdio.h>
#include<stdlib.h>

#include"string_func.h"
#include"commands.h"
#include"link_list.h"
#include"dataio.h"
#include"print.h"
#include"pricing.h"
#include"cart.h"
#include"checkout.h"
#include"product.h"

int BID = 1;
int revenue = 0;
int cogs = 0;
int giftcost = 0;
int batch_cnt = 0;
FILE* output = NULL;
promotion pro = {.n=-1,.p=0,.pA=NULL,.pB=NULL};
void start_store(FILE* file){
    //fprintf(output,"start store\n");
    char buffer[MAX_STRING_SIZE];
    char *after_com = NULL;
    head* fir_head = new_head();
    carts* cs = new_carts();
    while(fgets(buffer,MAX_STRING_SIZE,file)!=NULL){
        Command com = parse_command(buffer,&after_com);
        //fprintf(stderr,"%s\n",after_com);
        switch(com){
            case IMPORT:
                import(after_com,fir_head);
                //print_whole_list(fir_head);
                break;
            case PRICE:
                price(after_com,fir_head);
                break;
            case PROMO:
                promo(after_com,fir_head);
                  break;
            case CART:
                add_cart(after_com,cs);
                break;
            case ADD:
                add(after_com,cs,fir_head);
                break;
            case CHECKOUT:
                checkout(after_com,cs,fir_head);
                break;
            case QUERY:
                query(after_com,fir_head);
                break;
            case REPORT:
                report(fir_head);
                break;
            case SAVE:
                save(after_com,fir_head);
                break;
            case LOAD:
                load(after_com,fir_head,cs);
                break;
            case QUIT:
                quit(fir_head,cs);
                return;
        }
    }
}
void tst(){
    fprintf(output,"start_tst\n");
    char path[1000];
    scanf(" %s",path);
    FILE* file= fopen(path,"r");
    start_store(file);
    fclose(file);
}
int main(){
    output = stdout;
    //tst();
    start_store(stdin);
}