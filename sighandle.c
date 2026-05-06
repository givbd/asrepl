#include "asrepl.h"


void freedmap();


void sigHandle(int sig) {
  char sigma_buff[16];
  switch(sig) {
    case 0:
      strcpy(sigma_buff ,"exit");
      break;
    case 2:
      strcpy(sigma_buff , "SIGINT");
      break;
    case 11:
      strcpy(sigma_buff, "SIGSEGV");
      break;
    default:
      snprintf(sigma_buff, 16,"SIG_UNKNOWN:%d", sig);break;
  }
  printf("\nRecieved Signal: %s\n", sigma_buff);
  munmap(assembledbuff_main, assmbuff_size);
  freedmap();
  exit(0);
}
