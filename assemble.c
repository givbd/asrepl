#include "asrepl.h"
int assemble(void* assembledbuff, char* itemtoassemble) {
int retv;
FILE* fptr;  
char *cmdbuffer = malloc(cmdbuffer_size + 1);
int retf;
void* randomptrv = malloc(1);
long randomptr = (long)randomptrv;
snprintf(cmdbuffer, cmdbuffer_size, "/tmp/%ld.s", randomptr);
fptr = fopen(cmdbuffer, "w+");

if (fptr == NULL) {
retv = -6;
goto clean;
  }
if (!intel) { 
  snprintf(cmdbuffer, cmdbuffer_size, ".text\n%s",itemtoassemble);} else {snprintf(cmdbuffer, assmbuff_size+0xF0, ".intel_syntax noprefix\n.text\n%s", itemtoassemble);}
retf = fputs(cmdbuffer, fptr);
if (retf == EOF) {
retv = -2;
goto clean;
  }
fclose(fptr);
snprintf(cmdbuffer, cmdbuffer_size, "as -W /tmp/%ld.s -o /tmp/%ld.o ", randomptr, randomptr);
retf = system(cmdbuffer);
if (retf !=0) {retv =  -3; goto clean;}
snprintf(cmdbuffer, cmdbuffer_size, "objcopy -O binary -j .text /tmp/%ld.o /tmp/%ld.bo", randomptr, randomptr);
retf = system(cmdbuffer);
if (retf != 0) {retv = -4; goto clean;}
retf = system(cmdbuffer);
snprintf(cmdbuffer, cmdbuffer_size, "/tmp/%ld.bo", randomptr);
fptr = fopen(cmdbuffer, "r");
if (fptr == NULL) {
retv = -5;
goto clean;
  }
fread(assembledbuff, 1, assmbuff_size, fptr);
fclose(fptr);

retv = 0;
goto clean;

clean:

free(randomptrv);
snprintf(cmdbuffer, cmdbuffer_size, "rm /tmp/%ld.bo /tmp/%ld.o /tmp/%ld.s", randomptr, randomptr, randomptr);
system(cmdbuffer);
free(cmdbuffer);

return retv;

}

  

