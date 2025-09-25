#include "kernel/types.h"
#include "kernel/stat.h"
#include "user.h"

void
memdump(char *fmt, char *data)
{
  while (*fmt) {
    switch (*fmt) {
    case 'i': {
      int x = *(int*)data;
      printf("%d\n", x);
      data += sizeof(int);
      break;
    }
  case 'p': {
  	uint64 x = *(uint64*)data;
  printf("%lx\n", x);
  data += sizeof(uint64);
  break;
}
    case 's': {
      char *s = (char*)data;
      printf("%s\n", s);
      data += strlen(s) + 1;
      break;
    }
    case 'c': {
      char c = *data;
      printf("%c\n", c);
      data += sizeof(char);
      break;
    }
    case 'S': {
      char *s = (char*)data;
      printf("%s\n", s);
      data += strlen(s);
      break;
    }
    default:
      printf("Unknown format character: %c\n", *fmt);
    }
    fmt++;
  }
}

int
main(int argc, char *argv[])
{
  if (argc == 1) {
    printf("Example 1:\n");
    int a = 61810, b = 2025;
    memdump("ii", (char*)&a);
    memdump("i", (char*)&b);

    printf("Example 2:\n");
    memdump("s", "a string");

    printf("Example 3:\n");
    memdump("s", "another");

    printf("Example 4:\n");
    int x = 1819438967, y = 100;
    memdump("ii", (char*)&x);
    memdump("i", (char*)&y);
    memdump("s", "z");
    memdump("s", "xyzzy");

    printf("Example 5:\n");
    memdump("s", "hello");
    memdump("c", "w");
    memdump("c", "d");

  } else {
    char buf[128];
    int n = read(0, buf, sizeof(buf));
    buf[n] = '\0';
    memdump(argv[1], buf);
  }

  exit(0);
}
