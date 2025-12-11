/***************************************************************************************
* Copyright (c) 2014-2024 Zihao Yu, Nanjing University
*
* NEMU is licensed under Mulan PSL v2.
* You can use this software according to the terms and conditions of the Mulan PSL v2.
* You may obtain a copy of Mulan PSL v2 at:
*          http://license.coscl.org.cn/MulanPSL2
*
* THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY KIND,
* EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO NON-INFRINGEMENT,
* MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
*
* See the Mulan PSL v2 for more details.
***************************************************************************************/

#include "monitor/sdb/sdb.h"

#define NR_WP 32



static WP wp_pool[NR_WP] = {};
static WP *head = NULL, *free_ = NULL;

void init_wp_pool() {
  int i;
  for (i = 0; i < NR_WP; i ++) {
    wp_pool[i].NO = i;
    wp_pool[i].next = (i == NR_WP - 1 ? NULL : &wp_pool[i + 1]);
  }

  head = NULL;
  free_ = wp_pool;
}

/* TODO: Implement the functionality of watchpoint */
WP* new_wp(char *expr, word_t last_value) {
  if (free_ == NULL) {
    printf("No free watchpoint available!\n");
    return NULL;
  }
  WP* wp = free_;
  free_ = free_->next;
  wp->next = head;
  head = wp;
  strncpy(wp->expr, expr, sizeof(wp->expr) - 1);
  wp->expr[sizeof(wp->expr) - 1] = '\0';
  wp->last_value = last_value;
  return wp;
}

void free_wp(int NO) {
  WP* prev = NULL;
  WP* wp = head;
  while (wp != NULL) {
    if (wp->NO == NO) {
      if (prev == NULL) {
        head = wp->next;
      } else {
        prev->next = wp->next;
      }
      wp->next = free_;
      free_ = wp;
      return;
    }
    prev = wp;
    wp = wp->next;
  }
  printf("Watchpoint %d not found!\n", NO);
}

bool check_wp() {
  WP* wp = head;
  bool triggered = false;
  while (wp != NULL) {
    bool success = true;
    word_t new_value = expr(wp->expr, &success);
    printf("Evaluating watchpoint %d: %s = " FMT_WORD "\n", wp->NO, wp->expr, new_value);
    if (!success) {
      printf("Failed to evaluate expression: %s\n", wp->expr);
      wp = wp->next;
      continue;
    }
    if (new_value != wp->last_value) {
      printf("Watchpoint %d triggered: %s\n", wp->NO, wp->expr);
      printf("Old value = " FMT_WORD ", New value = " FMT_WORD "\n", wp->last_value, new_value);
      wp->last_value = new_value;
      triggered = true;
    }
    wp = wp->next;
  }
  return triggered;
}

void wp_display() {
  WP* wp = head;
  if (wp == NULL) {
    printf("No watchpoints set.\n");
    return;
  }
  printf("Num\tExpression\tLast Value\n");
  while (wp != NULL) {
    printf("%d\t%s\t" FMT_WORD "\n", wp->NO, wp->expr, wp->last_value);
    wp = wp->next;
  }
}

