#ifndef STRING_FUNC_H
#define STRING_FUNC_H  
#define MAX_STRING_SIZE 1200
int smaller(const char *l,const char *r);
void copy_a_to_b(const char *a,char *b);
int toint(const char *s);
int find_first_empty(const char *s);
int find_x(char s[],const char x[]);
int same_string(const char *s1,const char *s2);

#endif