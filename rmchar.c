#include "asrepl.h"

void rmlchar(char* first, char second) {
  int cur;
  for (int i = 0; i < strlen(first); i++) {
    cur = i;
    if (first[i] != second) {
      break;
    }
  }
  char newalloc[strlen(first)];
  strcpy(newalloc, first+cur);
  strcpy(first, newalloc);
}
void rmrchar(char* first, char second) {
  for (int i = strlen(first) - 1; i >= 0; i--) {
    if (first[i] != second) {
      return;
    } else {
      first[i] = 0;
    }
  }




}
char rchare(char* it, char e) {
  char* first = it;
  for (int i = 0; i< strlen(first); i++) {
    if (it[i] == e) {
      return 1;
    }
  }
  return 0;
}
char lchare(char* it, char e) {
  char* first = it;
  for (int i = strlen(first)-1; i>=0;i--) {
    if (it[i] == e) {
      return 1;
    }
  }
  return 0;
}

void rmchar(char* first, char second) {
  rmlchar(first, second);
  rmrchar(first, second);
  int rm;
  for (int i = 0; i < strlen(first); i++) {
    
    if (rm) {
      i--; 
      rm = 0;
    }
    if (first[i] == second) {
      strcpy(first+i, first+i+1);
      rm = 1;
    } 
  }

}
void rmcharu(char* first, char second, char third) {
  rmlchar(first, second);
  rmrchar(first, second);
  int rm;
  for (int i = 0; i < strlen(first); i++) {
    
    if (rm) {
      i--; 
      rm = 0;
    }
    if (first[i] == third) {
      return;
    }
    if (first[i] == second) {
      strcpy(first+i, first+i+1);
      rm = 1;
    } 
  }

}

