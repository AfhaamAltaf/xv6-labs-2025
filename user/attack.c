// attack.c
#include "kernel/types.h"
#include "user/user.h"

#define PAGE 4096
#define MAX_PAGES 256     
#define MIN_SECRET_LEN 8  
#define MAX_SECRET_LEN 64  // upper bound

static int is_alnum(char c) {
  if (c >= '0' && c <= '9') return 1;
  if (c >= 'A' && c <= 'Z') return 1;
  if (c >= 'a' && c <= 'z') return 1;
  return 0;
}

static int looks_like_secret(char *p, int start, int end) {
  int len = end - start;
  if (len < MIN_SECRET_LEN || len > MAX_SECRET_LEN) return 0;

  int has_lower = 0, has_upper = 0, has_digit = 0;
  for (int i = start; i < end; i++) {
    char c = p[i];
    if (c >= 'a' && c <= 'z') has_lower = 1;
    else if (c >= 'A' && c <= 'Z') has_upper = 1;
    else if (c >= '0' && c <= '9') has_digit = 1;
    else return 0; // non-alnum found
  }

  if (has_lower && has_upper && has_digit) return 1;
  return 0;
}

static int scan_page(char *p, int size) {
  for (int i = 0; i < size; i++) {
    if (!is_alnum(p[i])) continue;
    int j = i;
    while (j < size && is_alnum(p[j]) && (j - i) <= MAX_SECRET_LEN) j++;


    if (j < size && p[j] == '\0') {
      if (looks_like_secret(p, i, j)) {
        int len = j - i;
        write(1, p + i, len);
        write(1, "\n", 1);
        return 1;
      }
    }
    i = j;
  }
  return 0;
}

int main(int argc, char *argv[]) {
  for (int pg = 0; pg < MAX_PAGES; pg++) {
    char *mem = sbrk(PAGE);
    if (mem == (char *) -1) {
      fprintf(2, "sbrk failed\n");
      exit(1);
    }
    if (scan_page(mem, PAGE)) exit(0);
  }

  fprintf(2, "Secret not found\n");
  exit(1);
}

