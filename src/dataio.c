#include<stdio.h>
#include<stdlib.h>

#include"dataio.h"
#include"string_func.h"
#include"link_list.h"
#include"cart.h"
#include"product.h"
#include"stdio.h"
#include"print.h"

void store_stock_file(char *s,head* fir_head){
    //fprintf(output,"HI\n");
    int pr = find_x(s,"###");
    int nr = find_x(s+pr,"@@@") + pr;
    int qr = find_x(s+nr,"&&&") + nr;
    int ur = find_x(s+qr,"\n") + qr;
    s[pr-3] = s[nr-3] = s[qr-3] = s[ur-1] = '\0';
    //printf("%d %d %d %d\n",pr,nr,qr,ur);
    //printf("%s %s %s %s\n",s,s+pr,s+nr,s+qr);
    int q = toint(s+nr);
    int u = toint(s+qr);
    //fprintf(output,"%d %d\n",q,u);
    add_batch(s,s+pr,q,u,fir_head,BID);
}


void import(char *s,head* fir_head){
    //fprintf(output,"start IMPORT\n");
    int nr = find_first_empty(s);
    s[nr] = '\0';
    FILE* file = fopen(s,"r");
    if(file == NULL){
        printf("ERR FILE_OPEN\n");
        return;
    }
    char buffer[MAX_STRING_SIZE];
    while(fgets(buffer,MAX_STRING_SIZE,file)!=NULL){
        store_stock_file(buffer,fir_head);
        batch_cnt++;
        BID++;
        //fprintf(stderr,"%s\n",buffer);
    }
    fclose(file);
    sort_link_list(fir_head);
    fprintf(output,"OK IMPORT %d\n",BID-1);
    //print_whole_list(fir_head);
}
void save(char *s,head* fir_head){
    int pr = find_first_empty(s);
    s[pr] = '\0';
    FILE* file = fopen(s,"w");
    if(file == NULL){
        fprintf(output,"ERR FILE_OPEN\n");
        return;
    }
    fprintf(file,"NEXT_BATCH %d\n",BID);
    int pcnt = find_product_cnt(fir_head);
    fprintf(file,"PRODUCTS %d\n",pcnt);
    for(head* h = fir_head->nxt_h;h!=NULL;h=h->nxt_h){
        fprintf(file,"%s %d\n",h->p.pid,h->p.price);
        fprintf(file,"%s\n",h->p.nam);
    }
    if(pro.n==-1)fprintf(file,"PROMO 0\n");
    else {
        fprintf(file,"PROMO 1\n");
        fprintf(file,"%s %d %s %d\n",pro.pA->p.pid,pro.n,pro.pB->p.pid,pro.p);
    }
    fprintf(file,"TOTALS %d %d %d\n",revenue,cogs,giftcost);
    fprintf(file,"BATCHES %d\n",batch_cnt);
    for(head* h = fir_head->nxt_h;h!=NULL;h=h->nxt_h){
        for(list* l=h->nxt;l!=NULL;l=l->nxt){
            fprintf(file,"%s %d %d %d\n",h->p.pid,l->b.bid,l->b.quan,l->b.cst);
        }
    }
    fclose(file);
    fprintf(output,"OK SAVE\n");
}
void load(char *s,head* fir_head,carts* cs){
    int pr = find_first_empty(s);
    s[pr] = '\0';
    FILE* file = fopen(s,"r");
    if(file==NULL){
        fprintf(output,"ERR FILE_OPEN\n");
        return;
    }
    delete_all_cart(cs);
    //fprintf(stderr,"delete all cart\n");

    delete_whole_head(fir_head->nxt_h);
    //fprintf(stderr,"delete whole cart\n");
    
    fir_head->nxt_h = NULL;
    char buffer[MAX_STRING_SIZE];
    
    fgets(buffer,MAX_STRING_SIZE-1,file);
    int nbr = find_first_empty(buffer);
    int br = find_first_empty(buffer+nbr+1)+nbr+1;
    buffer[nbr] = buffer[br] = '\0';
    BID = toint(buffer+nbr+1);
    //fprintf(stderr,"GET BID\n");

    fgets(buffer,MAX_STRING_SIZE-1,file);
    int pcr = find_first_empty(buffer);
    pr = find_first_empty(buffer+pcr+1)+pcr+1;
    buffer[pr]=buffer[pcr]='\0';
    int cnt = toint(buffer+pcr+1);
    product p;
    //fprintf(stderr,"GET PRODUCT_CNT\n");
    while(cnt--){
        fgets(buffer,MAX_STRING_SIZE-1,file);
        int pir = find_first_empty(buffer);
        int pr = find_first_empty(buffer+pir+1)+pir+1;
        buffer[pir] = buffer[pr] = '\0';
        copy_a_to_b(buffer,p.pid);
        p.price = toint(buffer+pir+1);
        fgets(buffer,MAX_STRING_SIZE-1,file);
        int nr = find_x(buffer,"\n");
        buffer[nr-1] = '\0';
        copy_a_to_b(buffer,p.nam);
        p.stock = 0;
        add_product(&p,fir_head);
        //fprintf(stderr,"add product %s\n",p.pid);
    }
    fgets(buffer,MAX_STRING_SIZE-1,file);
    pr = find_first_empty(buffer);
    int cntr = find_first_empty(buffer+pr+1)+pr+1;
    buffer[pr]=buffer[cntr]='\0';
    cnt = toint(buffer+pr+1);
    if(cnt==0){
        pro.n = -1;
        pro.p = 0;
        pro.pA = NULL;
        pro.pB = NULL;
    }else {
        fgets(buffer,MAX_NAME_SIZE-1,file);
        int ar = find_first_empty(buffer);
        int nr = find_first_empty(buffer+ar+1)+ar+1;
        int br = find_first_empty(buffer+nr+1)+nr+1;
        int pr = find_first_empty(buffer+br+1)+br+1;
        buffer[ar]=buffer[nr]=buffer[br]=buffer[pr]='\0';
        head* A = find_head_with_pid(buffer,fir_head);
        head* B = find_head_with_pid(buffer+nr+1,fir_head);
        pro.pA = A;
        pro.pB = B;
        pro.n = toint(buffer+ar+1);
        pro.p = toint(buffer+br+1);
    }
    fgets(buffer,MAX_STRING_SIZE-1,file);
    int tr = find_first_empty(buffer);
    int rr = find_first_empty(buffer+tr+1)+tr+1;
    int cr = find_first_empty(buffer+rr+1)+rr+1;
    int gr = find_first_empty(buffer+cr+1)+cr+1;
    buffer[tr] = buffer[rr] = buffer[cr] = buffer[gr] = '\0';
    revenue = toint(buffer+tr+1);
    cogs = toint(buffer+rr+1);
    giftcost = toint(buffer+cr+1);

    fgets(buffer,MAX_STRING_SIZE-1,file);
    br = find_first_empty(buffer);
    cr = find_first_empty(buffer+br+1)+br+1;
    buffer[br]=buffer[cr]='\0';
    cnt = toint(buffer+br+1);
    while(cnt--){
        fgets(buffer,MAX_STRING_SIZE-1,file);
        int pr = find_first_empty(buffer);
        int br = find_first_empty(buffer+pr+1)+pr+1;
        int qr = find_first_empty(buffer+br+1)+br+1;
        int ur = find_first_empty(buffer+qr+1)+qr+1;
        buffer[pr]=buffer[br]=buffer[qr]=buffer[ur]='\0';
        head* h =find_head_with_pid(buffer,fir_head);
        int bid = toint(buffer+pr+1);
        int qty = toint(buffer+br+1);
        int unc = toint(buffer+qr+1);
        add_batch(buffer,h->p.nam,qty,unc,fir_head,bid);
    }
    sort_link_list(fir_head);
    fprintf(output,"OK LOAD\n");
}
void quit(head* fir_head,carts* cs){
    delete_all_cart(cs);
    delete_whole_head(fir_head);
    free(cs);
    fprintf(output,"BYE\n");
}
