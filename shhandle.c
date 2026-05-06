#include "asrepl.h"
#include "config.h"
int intel = intel_syntax_default;

int __sh_handle(char* ninputbuff, char* itemtoassm, void* execbuff, int* p_retf, char* extrainfo) {
  
  if (ninputbuff[0] == 0) {return 0;}
  char inputbuff[inputbuff_size];
  strcpy(inputbuff, ninputbuff);
  rmlchar(inputbuff, ' ');
  rmrchar(inputbuff, ' ');
  int retf = 0;
  if (streq(inputbuff, "resolve")) {
    __resolve_syms(itemtoassm);
  }
  else if (streq(inputbuff, "help")) {
    return 1;
  } else if (streq(inputbuff, "scrpl")) {
    retf = removeline(itemtoassm);
    if (retf == 0) {
      printf("removed line\n");
    } else {
      perror("failed to remove line\n");
    }
  } else if (streq(inputbuff, "putb")) {
    printf("Buffer [itemtoassm][RW]:\n%s\n\n", itemtoassm);
  } else if (streq(inputbuff, "scrap")) {
    memset(itemtoassm, 0, itemtoassm_size);
    memset(execbuff, 0, assmbuff_size);
    *p_retf = -0x8000;
  } else if (streq(inputbuff, "run")) {
      *p_retf = __assm_ret(itemtoassm, execbuff, extrainfo);
      if (*p_retf != 0)  {printf("error when assembling: %d %s errno: %d\naborting\n", *p_retf, extrainfo, errno); return 0;}
      

    callexecheap(execbuff);

  } else if (streq(inputbuff, "exit")) {
    sigHandle(0);
  } else if (streq(inputbuff, "intel")) {
    intel = 1;
  } else if (streq(inputbuff, "att")){
    intel = 0;
  }
  else {
      if (inputbuff[0] == 'd' && inputbuff[1] == ':') {
       createdata(inputbuff);
        
      
      return 0;
      }
      


      __as_repl_putintobuff(itemtoassm, inputbuff);
  }
  return 0;
}


