
#include"commands.h"
#include"string_func.h"
const char *commands[11]={
    "IMPORT",
    "PRICE",
    "PROMO",
    "CART",
    "ADD",
    "CHECKOUT",
    "QUERY",
    "REPORT",
    "SAVE",
    "LOAD",
    "QUIT"
};
const int com_num = 11;
Command parse_command(char *s,char **rec){
    int x = find_first_empty(s);
    if(s[x]==' ')*rec = s + x + 1; 
    s[x] = '\0';
    for(int i=0;i<com_num;i++)
        if(same_string(s,commands[i]))return (Command)i;
    return QUIT;
}
