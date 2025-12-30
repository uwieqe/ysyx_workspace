#include <klib.h>
#include <klib-macros.h>
#include <stdint.h>

#if !defined(__ISA_NATIVE__) || defined(__NATIVE_USE_KLIB__)

size_t strlen(const char *s) {
  for(size_t i = 0;; i++) {
    if(s[i] == '\0') {
      return i;
    }
  }
}

char *strcpy(char *dst, const char *src) {
  for(size_t i = 0;; i++) {
    dst[i] = src[i];
    if(src[i] == '\0') {
      break;
    }
  }
  return dst;
}

char *strncpy(char *dst, const char *src, size_t n) {
  for(size_t i = 0; i < n; i++) {
    if(src[i] != '\0') {
      dst[i] = src[i];
    } else {
      dst[i] = '\0';
    }
  }
  return dst;
}

char *strcat(char *dst, const char *src) {
  size_t i;
  for(i = 0; dst[i] != '\0'; i++);
  for(size_t j = 0;; j++) {
    dst[i + j] = src[j];
    if(src[j] == '\0') 
      break;
  }
  return dst;
}

int strcmp(const char *s1, const char *s2) {
  for(size_t i = 0;; i++) {
    if(s1[i] != s2[i]) {
      return (unsigned char)s1[i] - (unsigned char)s2[i];
    }
    if(s1[i] == '\0') {
      return 0;
    }
  }
}

int strncmp(const char *s1, const char *s2, size_t n) {
  for(size_t i = 0; i < n; i++) {
    if(s1[i] != s2[i]) {
      return (unsigned char)s1[i] - (unsigned char)s2[i];
    }
    if(s1[i] == '\0') {
      return 0;
    }
  }
  return 0;
}

void *memset(void *s, int c, size_t n) {
  for (size_t i = 0; i < n; i++) 
    *((char *)s + i) = (unsigned char)c;
  return s;
}

void *memmove(void *dst, const void *src, size_t n) {
  unsigned char *d = (unsigned char *)dst;
  const unsigned char *s = (const unsigned char *)src;
  if (d < s) 
    for (size_t i = 0; i < n; i++) 
      d[i] = s[i];
  else 
    for (size_t i = n; i > 0; i--) 
      d[i - 1] = s[i - 1];
  return dst;
}

void *memcpy(void *out, const void *in, size_t n) {
  for(size_t i = 0; i < n; i++) 
    *((char *)out + i) = *((char *)in + i);
  return out;
}


int memcmp(const void *s1, const void *s2, size_t n) {
  for(size_t i = 0; i < n; i++) {
    if(*((unsigned char *)s1 + i) != *((unsigned char *)s2 + i)) {
      return *((unsigned char *)s1 + i) - *((unsigned char *)s2 + i);
    }
  }
  return 0;
}



#endif
