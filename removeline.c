#include "asrepl.h"
int removeline(char* item) {
  for (int i = strlen(item) - 1; i >= 0; i--) {
    if (item[i-1] != '\n') {
      item[i] = 0;
    } else {
      item[i] = 0;
      break;
    }
  }
return 0;
}

