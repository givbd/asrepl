#include "asrepl.h"
int addret(char* assembledbuff) {
  if ( itemtoassm_size - strlen(assembledbuff) > prot_size) {
    strcat(assembledbuff, "\nret");
  } else {
    return -2;
  }
return -(!assemble_on);
}
