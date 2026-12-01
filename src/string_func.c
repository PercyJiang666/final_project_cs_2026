#include"string_func.h"

int smaller(const char *l,const char *r){
    int i=0;
    while(l[i]!='\0'&&r[i]!='\0'){
        if(l[i]<r[i])return 1;
        if(l[i]>r[i])return 0;
        i++;
    }
    if(l[i]=='\0')return 1;
    return 0;
}
void copy_a_to_b(const char *a,char *b){
    int i=0;
    while(a[i]!='\0'){
        b[i] = a[i];
        i++;
    }
    b[i] = '\0';
}
int toint(const char *s){
    int x = 0;
    int i=0;
    int ne = 1;
    if(s[0]=='-'){
        ne = -1;
        i++;
    }
    while(s[i]!='\0'){
        x*=10;
        x += s[i]-'0';
        i++;
    }
    return x*ne;
}
int find_first_empty(const char *s){
    int i=0;
    while(1){
        if(s[i]==' '||s[i]=='\0'||s[i]=='\n')return i;
        i++;
    }
}
int find_x(char s[],const char x[]){
    int i=0;
    while(s[i]!='\0'){
        int j=0;
        int same = 1;
        while(x[j]!='\0'){
            if(s[i+j]!=x[j]){
                same = 0;
                break;
            }
            j++;
        }
        if(same == 1)return i+j;
        i++;
    }
    return -1;
}
int same_string(const char *s1,const char *s2){
    int i=0;
    while(s1[i]!='\0'&&s2[i]!='\0'){
        if(s1[i]!=s2[i])return 0;
        i++;
    }
    if(s1[i]!=s2[i])return 0;
    return 1;
}
