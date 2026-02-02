#include <am.h>
#include <klib.h>
#include <klib-macros.h>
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
  for(size_t i = 0 ,j = 0 ;; i++, j++) {
    if(fmt[j] == '%') {
      j++;
      switch (fmt[j])
      {
      case 'd': {
        int val = va_arg(ap, int);
        bool negative = false;
        if (val < 0) {
          negative = true;
          val = -val;
        }
        char buffer[20];
        size_t idx = 0;
        do {
          buffer[idx++] = (val % 10) + '0';
          val /= 10;
        } while (val > 0);
        if (negative) {
          buffer[idx++] = '-';
        }
        for (size_t k = 0; k < idx; k++) {
          out[i + k] = buffer[idx - 1 - k];
        }
        i += idx - 1;
        break;
      } case 's': {
        char *str = va_arg(ap, char *);
        size_t k = 0;
        while (str[k] != '\0') {
          out[i + k] = str[k];
          k++;
        }
        i += k - 1;
        break;
      }
      default:
        break;
      }
    }else {
      out[i] = fmt[j];
    }
    if(fmt[j] == '\0') {
      break;
    }
  }
  return 0;
}

int sprintf(char *out, const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  vsprintf(out, fmt, ap);
  return 0;
}

int snprintf(char *out, size_t n, const char *fmt, ...) {
  panic("Not implemented");
}

int vsnprintf(char *out, size_t n, const char *fmt, va_list ap) {
  panic("Not implemented");
}

#endif
