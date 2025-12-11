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

#include <common.h>
#include <stdio.h>

word_t expr(char *e, bool *success);

void init_monitor(int, char *[]);
void am_init_monitor();
void engine_start();
int is_exit_status_bad();

int main(int argc, char *argv[]) {
  /* Initialize the monitor. */
#ifdef CONFIG_TARGET_AM
  am_init_monitor();
#else
  init_monitor(argc, argv);
#endif

// test expr
// FILE *fp = fopen("./tools/gen-expr/input", "r");
// Assert(fp != NULL, "Cannot open expr input file");
// char *line = NULL;
// size_t cap = 0;
// size_t n = 0;
// while ((n = getline(&line, &cap, fp)) != -1)
// {
//   char *answer_str = strtok(line, " ");
//   char *expr_str = answer_str + strlen(answer_str) + 1;
//   Assert(expr_str != NULL, "expr_str is NULL");
//   Assert(answer_str != NULL, "answer_str is NULL");
//   bool success = true;
//   uint32_t result = expr(expr_str, &success);
//   Assert(success, "eval failed for expr: %s", expr_str);
//   uint32_t answer = (uint32_t)strtol(answer_str, NULL, 10);
//   Assert(result == answer, "expr wrong: %s = %u, expected %u", expr_str, result, answer);
// }
//   free(line);
//   fclose(fp);
//   printf("All expr tests passed!\n");
// end test expr

  /* Start engine. */
  engine_start();

  return is_exit_status_bad();
}
