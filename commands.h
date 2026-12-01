#ifndef COMMANDS_H
#define COMMANDS_H
typedef enum {
    IMPORT,
    PRICE,
    PROMO,
    CART,
    ADD,
    CHECKOUT,
    QUERY,
    REPORT,
    SAVE,
    LOAD,
    QUIT
}Command;
extern const char *commands[11];
Command parse_command(char *s,char **rec);

extern const int com_num;

#endif