#include "asrepl.h"

void* assembledbuff_main;void callexecheap(void* heap) {void (*heap_f)(void) = heap;heap_f();return;}void geterror_asrepl(void) {printf("changing the signal may lead to memory leaks: avoiding\n");return;}static void getin(char* inputbuff) {fgets(inputbuff, inputbuff_size, stdin); if (inputbuff[strlen(inputbuff) - 1] == '\n') {inputbuff[strlen(inputbuff) - 1] = 0;}}
int main() {
  printf(START_MESSAGE); 
  
  int retf = -0x8000;
  char extrainfo[100] = "buffer has not have return added nor has been assembled into"; 
  char* help = h_help;  char itemtoassembl_main[itemtoassm_size];
  char inputbuff[inputbuff_size];
  int instructoringer;
  if (assembledbuff_main == (int*)-1) {printf("error when creating the executable buffer\n");return -2;} 
  if (signal(SIGINT, sigHandle) == SIG_ERR) {printf("Error: Problem while setting up signal Handler\n");perror("This could lead to memory leaks in the heap\n");return -1;}
  if (signal(SIGSEGV, sigHandle) == SIG_ERR) {printf("Error: Problem while setting up signal Handler\n");perror("This could lead to memory leaks in the heap\n");return -1;}
  if (signal(SIGTERM, sigHandle) == SIG_ERR) {printf("Error: Problem while setting up signal Handler\n");perror("This could lead to memory leaks in the heap\n");return -1;}
  assembledbuff_main = mmap(NULL, (size_t)assmbuff_size, PROT_EXEC | PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0);
  memset(itemtoassembl_main, 0, itemtoassm_size);memset(assembledbuff_main, 0, assmbuff_size);
  while (1) { printf("as-repl > ");getin(inputbuff); instructoringer = __sh_handle(inputbuff, itemtoassembl_main, assembledbuff_main,  &retf, extrainfo);switch (instructoringer) {case 1:printf("%s", help);break;}}
  return 0;
}











