#include "asrepl.h"
void __as_repl_putintobuff(char* itemtoassm, char* inputbuff) {
  int sizef_itoas = strlen(itemtoassm);
  int sizef_input = strlen(inputbuff);
  if ((itemtoassm_size - sizef_itoas) > sizef_input+1) {
    strcat(itemtoassm, "\n");
    strcat(itemtoassm, inputbuff);
  } else {
    printf("buffer [itemtoassm][RW] is too full: remaining space: %d, inputbuffer size: %d\n", (itemtoassm_size - sizef_itoas), sizef_input);
  }
  
}

