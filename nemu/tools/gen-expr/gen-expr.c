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

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>
#include <string.h>
#include <stdint.h>

// this should be enough
static char buf[65536] = {};
static char buf_no[65536] = {};
static char code_buf[65536 + 128] = {}; // a little larger than `buf`
static char *code_format =
"#include <stdio.h>\n"
"#include <stdint.h>\n"
"int main() { "
"  uint32_t result = %s; "
"  printf(\"%%u\", result); "
"  return 0; "
"}";

static uint32_t choose(uint32_t l, uint32_t r) {
  return l + rand() % (r - l + 1);
}

void gen_num() {
  int num = choose(0, 100);
  char num_buf[16];
  sprintf(num_buf, "(uint32_t)%d", num);
  strcat(buf, num_buf);
  sprintf(num_buf, "%d", num);
  strcat(buf_no, num_buf);
}

void gen_nonezero_num() {
  int num = choose(1, 100);
  char num_buf[16];
  sprintf(num_buf, "(uint32_t)%d", num);
  strcat(buf, num_buf);
  sprintf(num_buf, "%d", num);
  strcat(buf_no, num_buf);
}

void gen_op() {
  char ops[] = "+-*";
  int op = choose(0, 2);
  int len = strlen(buf);
  buf[len] = ops[op];
  buf[len + 1] = '\0';
  len = strlen(buf_no);
  buf_no[len] = ops[op];
  buf_no[len + 1] = '\0';
}

void gen_space() {
  int len = choose(1, 2
  );
  for (int i = 0; i < len; i ++) {
    int l = strlen(buf);
    buf[l] = ' ';
    buf[l + 1] = '\0';
    l = strlen(buf_no);
    buf_no[l] = ' ';
    buf_no[l + 1] = '\0';
  }
}

void gen(char p){
  int l = strlen(buf);
  buf[l] = p;
  buf[l + 1] = '\0';
  l = strlen(buf_no);
  buf_no[l] = p;
  buf_no[l + 1] = '\0';
}

static void gen_rand_expr() {

  switch (choose(0, 3))
  {
  case 0:
    gen_space();gen_num();
    break;
  case 1:
    gen_space(); gen('('); 
    gen_space(); gen_rand_expr();
    gen_space(); gen(')'); 
    break;
  case 2:
    gen_space(); gen_rand_expr();
    if(strlen(buf_no) > 60) return;
    gen_space(); gen_op();
    gen_space(); gen_rand_expr();
    break;
  case 3:
    gen_space(); gen_rand_expr();
    if(strlen(buf_no) > 60) return;
    gen_space(); gen('/'); 
    gen_space(); gen_nonezero_num();
    if(strlen(buf_no) > 60) return; 
    gen_space(); gen_op();
    gen_space(); gen_rand_expr();
    if(strlen(buf_no) > 60) return;
  default:
    break;
  }

  
}

int main(int argc, char *argv[]) {
  int seed = time(0);
  srand(seed);
  int loop = 1;
  if (argc > 1) {
    sscanf(argv[1], "%d", &loop);
  }
  int i;
  for (i = 0; i < loop; i ++) {
    buf[0] = '\0';
    buf_no[0] = '\0'; //clear the buffer
    
    gen_rand_expr();

    sprintf(code_buf, code_format, buf);

    FILE *fp = fopen("/tmp/.code.c", "w");
    assert(fp != NULL);
    fputs(code_buf, fp);
    fclose(fp);

    int ret = system("gcc /tmp/.code.c -o /tmp/.expr");
    if (ret != 0) continue;

    fp = popen("/tmp/.expr", "r"); // pipe read
    assert(fp != NULL);

    int result;
    ret = fscanf(fp, "%d", &result);
    pclose(fp);

    printf("%u %s\n", result, buf_no);
  }
  return 0;
}
