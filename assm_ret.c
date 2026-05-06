#include "asrepl.h"
int __assm_ret(char* itemtoassm, void* execbuff, char* extrainfo) {
  int retf;
  char newitmbuff[itemtoassm_size]; 
  
  strncpy(newitmbuff, itemtoassm, itemtoassm_size);
  retf = addret(newitmbuff);
  switch (retf) {
    case -1:
    strcpy(extrainfo,"ret: not implemented yet");
    memset(execbuff, 0, assmbuff_size);
    return -11;
    break;
    case -2:
    strcpy(extrainfo,"ret: buffer is not large enough");
    memset(execbuff, 0, assmbuff_size);
    return -12;
  }

  retf = __resolve_syms(newitmbuff);
  switch(retf) {
    case -1:
    strcpy(extrainfo,"resolve_syms: buffer to large: aborting run");
    memset(execbuff, 0,assmbuff_size);
    return -21;
    break;
    case -2:
    printf("warning: symbol is not found in glibc");
    break;
 }

  retf = assemble(execbuff, newitmbuff);
  switch (retf) {
    case 0:
    break;

    case -1:
    strcpy(extrainfo,"asm: not implemented yet");
    memset(execbuff, 0, assmbuff_size);
    return -31;
    break;
    case -2:
    strcpy(extrainfo,"asm: failed to write to /tmp/");
    return -32; 
    break;
    case -3:
    strcpy(extrainfo,"asm: failed to assemble");
    return -33;
    break;
    case -4:
    strcpy(extrainfo, "asm: failed to copy section .text");
    return -34;  
    break;
    case -5:
    strcpy(extrainfo, "asm: failed to open file");
    return -35;
    break;
    case -6:
    strcpy(extrainfo, "asm: failed to open file");
    return -36; 
    break;
  }
    return 0;
}
