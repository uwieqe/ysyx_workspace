#include <am.h>
#include <klib-macros.h>
#include <klib.h>
#include <stdarg.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

int printf(const char *fmt, ...) {
  char buffer[1024];
  va_list ap;
  va_start(ap, fmt);
  vsprintf(buffer, fmt, ap);
  va_end(ap);
  for (const char *p = buffer; *p; p++) {
    putch(*p);
  }
  return 0;
}

int vsprintf(char *out, const char *fmt, va_list ap) {
  char *ptr = out;

  for (size_t i = 0; fmt[i] != '\0'; i++) {
    if (fmt[i] == '%') {
      i++; // 移动到格式说明符

      // 处理宽度和精度（简化版本，只支持数字）
      int width = 0;
      int precision = -1;

      // 解析宽度
      if (fmt[i] >= '0' && fmt[i] <= '9') {
        width = 0;
        while (fmt[i] >= '0' && fmt[i] <= '9') {
          width = width * 10 + (fmt[i] - '0');
          i++;
        }
      }

      // 解析精度
      if (fmt[i] == '.') {
        i++;
        precision = 0;
        if (fmt[i] >= '0' && fmt[i] <= '9') {
          while (fmt[i] >= '0' && fmt[i] <= '9') {
            precision = precision * 10 + (fmt[i] - '0');
            i++;
          }
        }
      }

      switch (fmt[i]) {
      case 'd': {
        int val = va_arg(ap, int);
        bool negative = false;

        if (val < 0) {
          negative = true;
          val = -val;
        }

        // 转换数字为字符串（反向）
        char buffer[20];
        int idx = 0;

        // 处理0的特殊情况
        if (val == 0) {
          buffer[idx++] = '0';
        } else {
          while (val > 0) {
            buffer[idx++] = (val % 10) + '0';
            val /= 10;
          }
        }

        // 添加负号
        if (negative) {
          buffer[idx++] = '-';
        }

        // 处理宽度：右对齐
        if (width > idx) {
          for (int k = 0; k < width - idx; k++) {
            *ptr++ = ' ';
          }
        }

        // 反转并输出
        for (int k = idx - 1; k >= 0; k--) {
          *ptr++ = buffer[k];
        }
        break;
      }

      case 'u': { // 无符号整数
        unsigned int val = va_arg(ap, unsigned int);
        char buffer[20];
        int idx = 0;

        if (val == 0) {
          buffer[idx++] = '0';
        } else {
          while (val > 0) {
            buffer[idx++] = (val % 10) + '0';
            val /= 10;
          }
        }

        // 处理宽度
        if (width > idx) {
          for (int k = 0; k < width - idx; k++) {
            *ptr++ = ' ';
          }
        }

        for (int k = idx - 1; k >= 0; k--) {
          *ptr++ = buffer[k];
        }
        break;
      }

      case 'x': { // 十六进制小写
        unsigned int val = va_arg(ap, unsigned int);
        char buffer[20];
        int idx = 0;

        if (val == 0) {
          buffer[idx++] = '0';
        } else {
          while (val > 0) {
            int digit = val % 16;
            if (digit < 10) {
              buffer[idx++] = digit + '0';
            } else {
              buffer[idx++] = digit - 10 + 'a';
            }
            val /= 16;
          }
        }

        // 处理宽度
        if (width > idx) {
          for (int k = 0; k < width - idx; k++) {
            *ptr++ = ' ';
          }
        }

        for (int k = idx - 1; k >= 0; k--) {
          *ptr++ = buffer[k];
        }
        break;
      }

      case 'X': { // 十六进制大写
        unsigned int val = va_arg(ap, unsigned int);
        char buffer[20];
        int idx = 0;

        if (val == 0) {
          buffer[idx++] = '0';
        } else {
          while (val > 0) {
            int digit = val % 16;
            if (digit < 10) {
              buffer[idx++] = digit + '0';
            } else {
              buffer[idx++] = digit - 10 + 'A';
            }
            val /= 16;
          }
        }

        // 处理宽度
        if (width > idx) {
          for (int k = 0; k < width - idx; k++) {
            *ptr++ = ' ';
          }
        }

        for (int k = idx - 1; k >= 0; k--) {
          *ptr++ = buffer[k];
        }
        break;
      }

      case 'c': { // 字符
        char c = (char)va_arg(ap, int);

        // 处理宽度
        if (width > 1) {
          for (int k = 0; k < width - 1; k++) {
            *ptr++ = ' ';
          }
        }

        *ptr++ = c;
        break;
      }

      case 's': { // 字符串
        char *str = va_arg(ap, char *);
        if (str == NULL) {
          str = "(null)";
        }

        // 计算字符串长度
        int len = 0;
        while (str[len] != '\0') {
          len++;
        }

        // 如果指定了精度，限制输出长度
        if (precision >= 0 && precision < len) {
          len = precision;
        }

        // 处理宽度：右对齐
        if (width > len) {
          for (int k = 0; k < width - len; k++) {
            *ptr++ = ' ';
          }
        }

        for (int k = 0; k < len; k++) {
          *ptr++ = str[k];
        }
        break;
      }

      case 'p': { // 指针（简化版本）
        void *p = va_arg(ap, void *);
        unsigned long val = (unsigned long)p;

        *ptr++ = '0';
        *ptr++ = 'x';

        char buffer[20];
        int idx = 0;

        if (val == 0) {
          buffer[idx++] = '0';
        } else {
          while (val > 0) {
            int digit = val % 16;
            if (digit < 10) {
              buffer[idx++] = digit + '0';
            } else {
              buffer[idx++] = digit - 10 + 'a';
            }
            val /= 16;
          }
        }

        // 确保至少输出1位数字
        if (idx == 0) {
          buffer[idx++] = '0';
        }

        for (int k = idx - 1; k >= 0; k--) {
          *ptr++ = buffer[k];
        }
        break;
      }

      case '%': { // 转义百分号
        *ptr++ = '%';
        break;
      }

      default: { // 未知格式说明符，原样输出
        *ptr++ = '%';
        *ptr++ = fmt[i];
        break;
      }
      }
    } else {
      *ptr++ = fmt[i];
    }
  }

  *ptr = '\0';      // 添加字符串终止符
  return ptr - out; // 返回写入的字符数
}
int sprintf(char *out, const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  int ret = vsprintf(out, fmt, ap);
  va_end(ap);
  return ret;
}

int snprintf(char *out, size_t n, const char *fmt, ...) {
  panic("Not implemented");
}

int vsnprintf(char *out, size_t n, const char *fmt, va_list ap) {
  panic("Not implemented");
}

#endif
