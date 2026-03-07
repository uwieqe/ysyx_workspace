/***************************************************************************************
 * Copyright (c) 2014-2024 Zihao Yu, Nanjing University
 *
 * NEMU is licensed under Mulan PSL v2.
 * You can use this software according to the terms and conditions of the Mulan
 * PSL v2. You may obtain a copy of Mulan PSL v2 at:
 *          http://license.coscl.org.cn/MulanPSL2
 *
 * THIS SOFTWARE IS PROVIDED ON AN "AS IS" BASIS, WITHOUT WARRANTIES OF ANY
 * KIND, EITHER EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO
 * NON-INFRINGEMENT, MERCHANTABILITY OR FIT FOR A PARTICULAR PURPOSE.
 *
 * See the Mulan PSL v2 for more details.
 ***************************************************************************************/


/* We use the POSIX regex functions to process regular expressions.
 * Type 'man regex' for more information about POSIX regex functions.
 */
#include <regex.h>
#include <common.h>
#include <stdbool.h>
#include <stdint.h>

#include "pmem.h"

#define Mr vaddr_read

enum {
  TK_NOTYPE = 256,
  TK_EQ,
  TK_DECNUM,
  TK_HEXNUM,
  TK_REG,
  TK_NOEQ,
  TK_AND,
  TK_DEREF

  /* TODO: Add more token types */

};

static struct rule {
  const char *regex;
  int token_type;
} rules[] = {

    /* TODO: Add more rules.
     * Pay attention to the precedence level of different rules.
     */

    {"0x[0-9a-fA-F]+", TK_HEXNUM},         // hexadecimal numbers
    {"[0-9]+", TK_DECNUM},                 // numbers
    {"\\$[a-zA-Z_][a-zA-Z0-9_]+", TK_REG}, // registers
    {" +", TK_NOTYPE},                     // spaces
    {"\\+", '+'},                          // plus
    {"-", '-'},                            // minus
    {"\\*", '*'},                          // multiply
    {"/", '/'},                            // divide
    {"\\(", '('},                          // left parenthesis
    {"\\)", ')'},                          // right parenthesis
    {"==", TK_EQ},                         // equal
    {"!=", TK_NOEQ},                       // not equal
    {"&&", TK_AND},                        // and
};

#define NR_REGEX ARRLEN(rules)

static regex_t re[NR_REGEX] = {}; // compiled regular expressions

/* Rules are used for many times.
 * Therefore we compile them only once before any usage.
 */
void init_regex() {
  int i;
  char error_msg[128];
  int ret;

  for (i = 0; i < NR_REGEX; i++) {
    ret = regcomp(&re[i], rules[i].regex,
                  REG_EXTENDED); // don't support '\d' like in c++11
    if (ret != 0) {
      regerror(ret, &re[i], error_msg, 128);
      panic("regex compilation failed: %s\n%s", error_msg, rules[i].regex);
    }
  }
}

typedef struct token {
  int type;
  char str[32];
} Token;

static Token tokens[128] __attribute__((used)) = {};
static int nr_token __attribute__((used)) = 0;

static bool make_token(char *e) {
  int position = 0;
  int i;
  regmatch_t pmatch;

  nr_token = 0;

  while (e[position] != '\0' && e[position] != '\n') {
    /* Try all rules one by one. */
    for (i = 0; i < NR_REGEX; i++) {
      // printf("Trying to match rules[%d] = \"%s\" at position %d: |%s|\n",
      //        i, rules[i].regex, position, e + position);
      // printf("regexec:%d,rm_so:%d\n",regexec(&re[i], e + position, 1,
      // &pmatch, 0), pmatch.rm_so); printf("try chat:%d(ascii) |%c|\n",
      // (unsigned char)e[position], e[position]);
      if (regexec(&re[i], e + position, 1, &pmatch, 0) == 0 &&
          pmatch.rm_so == 0) {
        char *substr_start = e + position;
        int substr_len = pmatch.rm_eo;

        // Log("match rules[%d] = \"%s\" at position %d with len %d: %.*s",
        //     i, rules[i].regex, position, substr_len, substr_len,
        //     substr_start);

        position += substr_len;

        Assert(nr_token < 128, "too many tokens!");
        switch (rules[i].token_type) {
        case TK_NOTYPE:
          break;
        case '+':
        case '-':
        case '*':
        case '/':
        case '(':
        case ')':
        case TK_EQ:
        case TK_NOEQ:
        case TK_AND:
        case TK_DECNUM:
        case TK_HEXNUM:
        case TK_REG:
          tokens[nr_token].type = rules[i].token_type;
          if (tokens[nr_token].type == '*' &&
              (nr_token == 0 || (tokens[nr_token - 1].type != TK_DECNUM &&
                                 tokens[nr_token - 1].type != TK_HEXNUM &&
                                 tokens[nr_token - 1].type != TK_REG &&
                                 tokens[nr_token - 1].type != ')')))
            tokens[nr_token].type = TK_DEREF;
          if (tokens[nr_token].type == TK_HEXNUM) {
            substr_start += 2; // skip "0x"
            substr_len -= 2;
          } else if (tokens[nr_token].type == TK_REG) {
            substr_start += 1; // skip "$"
            substr_len -= 1;
          }
          Assert(substr_len < 32, "token too long!max length is 31");
          strncpy(tokens[nr_token].str, substr_start, substr_len);
          tokens[nr_token].str[substr_len] = '\0';
          // printf("token: %s\n", tokens[nr_token].str);
          nr_token++;
          break;
        default:
          TODO();
        }

        break;
      }
    }

    if (i == NR_REGEX) {
      printf("no match at position %d\n%s\n%*.s^\n", position, e, position, "");
      return false;
    }
  }

  return true;
}

bool check_parentheses(int p, int q) {
  int paren = 0;
  for (int i = p + 1; i < q; i++) {
    if (tokens[i].type == '(') {
      paren++;
    } else if (tokens[i].type == ')') {
      if (paren == 0) {
        return false;
      }
      paren--;
    }
  }
  return paren == 0;
}


word_t isa_reg_str2val(const char *s, bool *success) ;

word_t eval(int p, int q, bool *success) {
  if (p > q) {
    printf("Bad expression\n");
    printf("p: %d, q: %d\n", p, q);
    *success = false;
    return 0;
  } else if (tokens[p].type == '(' && tokens[q].type == ')' &&
             check_parentheses(p, q)) {
    return eval(p + 1, q - 1, success);
  } else if (p == q) {
    if (tokens[p].type == TK_DECNUM) {
      return (word_t)strtol(tokens[p].str, NULL, 10);
    } else if (tokens[p].type == TK_HEXNUM) {
      return (word_t)strtol(tokens[p].str, NULL, 16);
    } else if (tokens[p].type == TK_REG) {
      bool reg_success = true;
      word_t reg_no = isa_reg_str2val(tokens[p].str, &reg_success);
      if (!reg_success) {
        printf("Unknown register: %s\n", tokens[p].str);
        *success = false;
        return 0;
      }
      return (word_t)reg_no;
    } else {
      printf("Single token is not a number: %s\n", tokens[p].str);
      *success = false;
      return 0;
    }
  } else {
    // find main operator
    int main_op = -1;
    int min_pri = 100;
    int pri = 0;
    int paren = 0;
    for (int i = p; i <= q; i++) {
      if (tokens[i].type == '(') {
        paren++;
      } else if (tokens[i].type == ')') {
        paren--;
      } else if (paren == 0) {
        if (tokens[i].type == '+' || tokens[i].type == '-') {
          pri = 1;
        } else if (tokens[i].type == '*' || tokens[i].type == '/') {
          pri = 2;
        } else if (tokens[i].type == TK_DEREF) {
          pri = 3;
        } else if (tokens[i].type == TK_EQ || tokens[i].type == TK_NOEQ ||
                   tokens[i].type == TK_AND) {
          pri = 0;
        } else {
          continue;
        }
        if (pri <= min_pri) {
          min_pri = pri;
          main_op = i;
        }
      }
    }
    if (main_op == -1) {
      printf("No main operator found in expression\n");
      *success = false;
      return 0;
    }
    // printf("main_op: %d , q : %d\n ", main_op, q);
    word_t val1 = 0, val2 = 0;
    word_t val_deref = 0;
    if (tokens[main_op].type != TK_DEREF) {
      val1 = eval(p, main_op - 1, success);
      if (!*success)
        return 0;
      val2 = eval(main_op + 1, q, success);
      if (!*success)
        return 0;
    } else {
      val_deref = eval(main_op + 1, q, success) % 0x80000000 +
                  0x80000000; // in range  [0x80000000, 0x87ffffff]
      printf("val_deref: 0x%08x\n", val_deref);
      if (!*success)
        return 0;
    }
    switch (tokens[main_op].type) {
    case '+':
      return val1 + val2;
    case '-':
      return val1 - val2;
    case '*':
      return val1 * val2;
    case '/':
      if (val2 == 0) {
        printf("Division by zero\n");
        *success = false;
        return 0;
      }
      return val1 / val2;
    case TK_EQ:
      return val1 == val2;
    case TK_NOEQ:
      return val1 != val2;
    case TK_AND:
      return val1 && val2;
    case TK_DEREF:
      return paddr_read(val_deref, 4);
    default:
      printf("Unknown operator: %s\n", tokens[main_op].str);
      *success = false;
      return 0;
    }
  }
}

word_t expr(char *e, bool *success) {
  if (!make_token(e)) {
    *success = false;
    printf("Tokenization failed for expression: %s\n", e);
    return 0;
  }

  if (!check_parentheses(-1, nr_token)) {
    *success = false;
    printf("Unmatched parentheses in expression: %s\n", e);
    return 0;
  }

  // printf("nr_token: %d\n", nr_token);
  word_t result = eval(0, nr_token - 1, success);

  if (success) {
    return result;
  } else {
    printf("Evaluation failed for expression: %s\n", e);
    return 0;
  }
}
