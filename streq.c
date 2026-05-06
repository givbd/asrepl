#include "asrepl.h"
int streq(char* firststr, char* secstr) {
  int lenfirst = strlen(firststr);
  if (lenfirst == strlen(secstr)) {
    for (int i = 0; i < lenfirst; i++) {
      if (firststr[i] != secstr[i]) {
        return 0;
      }
    }
    return 1;


  } else {
    return 0;
  }
}
