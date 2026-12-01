#include<stdio.h>
#include<stdlib.h>

#include"checkout.h"
#include"string_func.h"
#include"cart.h"
#include"link_list.h"
#include"product.h"
#include"print.h"

int check_price_and_stock(cart* c,head* fir_head){
    for(int i=0;i<c->amount;i++){
        head* h = find_head_with_pid(c->pids[i],fir_head);
        if(h->p.price == -1){
            fprintf(output,"ERR NO_PRICE\n");
            return 0;
        }
        if(h->p.stock<c->quan[i]){
            fprintf(output,"ERR INSUFFICIENT %s\n",c->pids[i]);
            return 0;
        }
    }
    return 1;
}
int get_total(cart* c,head* fir_head){
        /*
        RECEIPT <cid> 
          <pid> x<qty> @<price> = <subtotal> 
        */
    int total = 0;
    for(int i=0;i<c->amount;i++){
        //fprintf(stderr,"Pid:%s AMOUNT:%d\n",c->pids[i],c->amount);
        head* h = find_head_with_pid(c->pids[i],fir_head);
        int price = h->p.price;
        int qty = c->quan[i];
        //fprintf(stderr,"price:%d,qty:%d\n",price,qty);
        int p = 100;
        //if(h->p.pro.pA == NULL)fprintf(stderr,"%s no promotion!\n",c->pids[i]);
        if(pro.n!=-1&&pro.pB->p.pid == h->p.pid&&find_quan_in_cart_with_pid(pro.pA->p.pid,c)>=pro.n)p = pro.p;
        int subtotal = (price*qty*p+50)/100;
        total += subtotal;

        fprintf(output,"  %s x%d @%d ",c->pids[i],c->quan[i],h->p.price);
        if(p!=100)fprintf(output,"*%d%% ",p);
        fprintf(output,"= %d\n",subtotal);
    } 
    return total;
}
int take_product(char* pid,int quan,head* fir_head){
    head* h = find_head_with_pid(pid,fir_head);
    h->p.stock-=quan;
    list* now = h->nxt;
    int cost = 0;
    while(now!=NULL&&quan!=0){
        if(now->b.quan<=quan){
            cost += (now->b.cst)*(now->b.quan);
            quan-=now->b.quan;
            list* tmp = now->nxt;
            batch_cnt--;
            //fprintf(stderr,"bid:%d isfreed\n",now->b.bid);
            free_node(now);
            now = tmp;
        }else {
            cost += quan*(now->b.cst);
            now->b.quan-=quan;
            quan = 0;
        }
    }
    return cost;
}
int take_stock(cart* c,head* fir_head){
    int cost = 0;
    for(int i=0;i<c->amount;i++)
        cost += take_product(c->pids[i],c->quan[i],fir_head);
    return cost;
}
int find_gift(head* fir_head){
    head* sml = NULL;
    for(head* now = fir_head->nxt_h;now!=NULL;now = now->nxt_h){
        if(now->p.price==-1)continue;
        if(now->p.stock==0)continue;
        if(sml == NULL){
            sml = now;
            continue;
        }
        int delta_now = now->p.price - now->nxt->b.cst;
        int delta_sml = sml->p.price - sml->nxt->b.cst;
        if(delta_now < delta_sml){
            sml = now;
            continue;
        }
        if(delta_now == delta_sml){
            if(smaller(now->p.pid,sml->p.pid))sml = now;
            continue;
        }
    }
    if(sml==NULL)return 0;
    sml->p.stock--;
    sml->nxt->b.quan--;
    int cst = sml->nxt->b.cst;
    fprintf(output,"GIFT %s @%d\n",sml->p.pid,sml->nxt->b.cst);
    if(sml->nxt->b.quan==0){
        free_node(sml->nxt);
        batch_cnt--;
    }
    return cst;
}
void checkout(char* s,carts* cs,head* fir_head){
    int cr = find_first_empty(s);
    s[cr] = '\0';
    cart* c = find_cart_with_cid(s,cs);
    if(c==NULL){
        fprintf(output,"ERR NO_CART\n");
        return;
    }
    sort_cart_item(c);
    if(check_price_and_stock(c,fir_head)==0){
        delete_cart(c);
        return;
    }
    /*
        RECEIPT <cid> 
        <pid> x<qty> @<price> = <subtotal> 
        TOTAL <total> 
        COST <cost> 
        <gift_lines> 
        PROFIT <profit>
        */
    fprintf(output,"RECEIPT %s\n",c->cid);
    int total = get_total(c,fir_head);
    fprintf(output,"TOTAL %d\n",total);
    revenue += total;
    int cost = 0;
    cost += take_stock(c,fir_head);
    cogs += cost;
    fprintf(output,"COST %d\n",cost);
    int gift_cnt = total/1000;
    int gift_sent = 0;
    while(gift_cnt--){
        int gif_cst = find_gift(fir_head);
        if(gif_cst==0)break;
        gift_sent++;
        cost+=gif_cst;
        giftcost+=gif_cst;
    }
    if(gift_sent==0)fprintf(output,"GIFT none\n");
    else if(gift_sent!=(total/1000))fprintf(output,"GIFT_SHORT %d\n",(total/1000-gift_sent));
    int profit = total - cost;
    fprintf(output,"PROFIT %d\n",profit);
    delete_cart(c);
}