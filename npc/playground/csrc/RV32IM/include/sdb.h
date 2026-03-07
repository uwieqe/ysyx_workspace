#ifndef SDB_H
#define SDB_H
#include "common.h"

word_t expr(char *e, bool *success);

// watchpoint
typedef struct watchpoint {
  int NO;
  struct watchpoint *next;
  char expr[256];
  word_t last_value;

} WP;

void init_wp_pool();
WP* new_wp(char *expr, word_t last_value);
void free_wp(int NO);
bool check_wp();
void wp_display();
void reg_display();

#endif

