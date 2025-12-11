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

#include <isa.h>
#include <cpu/cpu.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <memory/vaddr.h>
#include "monitor/sdb/sdb.h"

#define Mr vaddr_read
#define Mw vaddr_write

static int is_batch_mode = false;

void init_regex();
void init_wp_pool();

/* We use the `readline' library to provide more flexibility to read from stdin. */
static char* rl_gets() {
  static char *line_read = NULL;

  if (line_read) {
    free(line_read);
    line_read = NULL;
  }

  line_read = readline("(nemu) ");

  if (line_read && *line_read) {
    add_history(line_read);
  }

  return line_read;
}

static int cmd_c(char *args) {
  cpu_exec(-1);
  return 0;
}

static int cmd_si(char *args) {
  int n = 1;
  if(args != NULL){
    n = atoi(args);
  }
  cpu_exec(n);
  return 0;
}

static int cmd_info(char *args){
  if(args == NULL){
    printf("Please provide info command argument r or w\n");
    return 0;
  }
  else if(args[0] == 'r'){
    isa_reg_display();
  }
  else if(args[0] == 'w'){
    wp_display();
  }
  else{
    printf("Unknown info command '%s'\n", args);
  }
  return 0;
}

static int cmd_x(char *args){
  if(args == NULL){
    printf("Please provide x command arguments N EXPR\n");
    return 0;
  }
  char *arg1 = strtok(args, " ");
  char *arg2 = arg1 + strlen(arg1) + 1;
  if(arg1 == NULL || arg2 == NULL){
    printf("Please provide x command arguments N EXPR\n");
    return 0;
  }
  int N = atoi(arg1);
  bool success = true;
  vaddr_t addr = expr(arg2, &success);
  if(!success){
    printf("Invalid expression: %s\n", arg2);
    return 0;
  }
  for(int i = 0; i < N; i++){
    uint32_t data = Mr(addr + i * 4, 4);
    printf("0x%08x: 0x%08x\n", addr + i *4, data);
  }
  return 0;
}

static int cmd_p(char *args){
  if(args == NULL){
    printf("Please provide p command argument EXPR\n");
    return 0;
  }
  bool success = true;
  word_t result = expr(args, &success);
  if(!success){
    printf("Invalid expression: %s\n", args);
    return 0;
  }
  printf("%u\n", result);
  return 0;
}

static int cmd_w(char *args){
  if(args == NULL){
    printf("Please provide w command argument EXPR\n");
    return 0;
  }
  bool success = true;
  word_t last_value = expr(args, &success);
  if(!success){
    printf("Invalid expression: %s\n", args);
    return 0;
  }
  WP* wp = new_wp(args, last_value);
  if(wp != NULL){
    printf("Set watchpoint %d for expression: %s\n", wp->NO, wp->expr);
  }
  return 0;
}

static int cmd_d(char *args){
  if(args == NULL){
    printf("Please provide d command argument N\n");
    return 0;
  }
  int N = atoi(args);
  free_wp(N);
  return 0;
}


static int cmd_q(char *args) {
  nemu_state.state = NEMU_QUIT;
  return -1;
}

static int cmd_help(char *args);

static struct {
  const char *name;
  const char *description;
  int (*handler) (char *);
} cmd_table [] = {
  { "help", "Display information about all supported commands", cmd_help },
  { "c", "Continue the execution of the program", cmd_c },
  { "q", "Exit NEMU", cmd_q },
  { "si", "Execute N instructions step by step, default is 1", cmd_si},
  { "info", "Display information about registers(r) or watchpoints(w)", cmd_info},
  { "x", "Scan memory: x N EXPR, evaluate EXPR to an address, and display N 4-byte in hexadecimal format", cmd_x},
  { "p", "Evaluate the expression EXPR and print the result", cmd_p},
  { "w", "Set a watchpoint for the expression EXPR", cmd_w},
  { "d", "Delete a watchpoint by its number: d N", cmd_d},
  /* TODO: Add more commands */

};

#define NR_CMD ARRLEN(cmd_table)

static int cmd_help(char *args) {
  /* extract the first argument */
  char *arg = strtok(NULL, " ");
  int i;

  if (arg == NULL) {
    /* no argument given */
    for (i = 0; i < NR_CMD; i ++) {
      printf("%s - %s\n", cmd_table[i].name, cmd_table[i].description);
    }
  }
  else {
    for (i = 0; i < NR_CMD; i ++) {
      if (strcmp(arg, cmd_table[i].name) == 0) {
        printf("%s - %s\n", cmd_table[i].name, cmd_table[i].description);
        return 0;
      }
    }
    printf("Unknown command '%s'\n", arg);
  }
  return 0;
}

void sdb_set_batch_mode() {
  is_batch_mode = true;
}

void sdb_mainloop() {
  if (is_batch_mode) {
    cmd_c(NULL);
    return;
  }

  for (char *str; (str = rl_gets()) != NULL; ) {
    char *str_end = str + strlen(str);

    /* extract the first token as the command */
    char *cmd = strtok(str, " ");
    if (cmd == NULL) { continue; }

    /* treat the remaining string as the arguments,
     * which may need further parsing
     */
    char *args = cmd + strlen(cmd) + 1;
    if (args >= str_end) {
      args = NULL;
    }

#ifdef CONFIG_DEVICE
    extern void sdl_clear_event_queue();
    sdl_clear_event_queue();
#endif

    int i;
    for (i = 0; i < NR_CMD; i ++) {
      if (strcmp(cmd, cmd_table[i].name) == 0) {
        if (cmd_table[i].handler(args) < 0) { return; }
        break;
      }
    }

    if (i == NR_CMD) { printf("Unknown command '%s'\n", cmd); }
  }
}

void init_sdb() {
  /* Compile the regular expressions. */
  init_regex();

  /* Initialize the watchpoint pool. */
  init_wp_pool();
}
