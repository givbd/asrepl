#include "funcs.h"


long dmap__char_index(char* string) ;
int dmap__index_exists(char* string);
int __resolve_syms(char* itemtoassm) {
  char current_string[current_string_size];char* restbuff = (char*)malloc(itemtoassm_size); char* longstr = (char*)malloc(longstr_size);char* addr;int call = 0;int strsize; int temp_i;int retv = 0;
  for (int i = 0; i< itemtoassm_size; i++) {
    if (itemtoassm[i] != '[' && itemtoassm[i]!=']' && itemtoassm[i]!='('  && itemtoassm[i]!=')'  && itemtoassm[i] != ' ' && itemtoassm[i] != '\n' && itemtoassm[i] != '\0') 
    {
    current_string[strlen(current_string)] = itemtoassm[i];
    } 
    else {
      rmrchar(current_string, ',');
      if (itemtoassm[i] == 0) {break;} 
      

      if (call) {
        strcpy(restbuff, itemtoassm+i);memset(itemtoassm+i, 0, itemtoassm_size - i);
        if (strlen(restbuff) > itemtoassm_size - i - prot_const) {retv =  -1; goto clean;}
        for (int i = 0; i < library_size; i++) {
          if (streq(EOfp_n, funcs[i].name) && funcs[i].item == EOfp_i && funcs[i].size == EOfp_s) {addr = 0;break;}
          if (streq(current_string, funcs[i].name)) {addr = funcs[i].item;strsize = strlen(funcs[i].name);break;}
        }
        if ((long)addr == 0) {
          
          retv =  -2; goto clean;
        }
        if (intel) {snprintf(longstr, longstr_size, "push rax\nmov rax, 0x%lx\ncall rax\npop rax", (long)addr);} 
        else {snprintf(longstr, longstr_size, "push %%rax\nmov $0x%lx, %%rax\ncall *%%rax\npop %%rax", (long)addr);}
        
        strcpy(itemtoassm+i-strsize - 5, longstr);
        temp_i = strlen(itemtoassm);
        strcat(itemtoassm, restbuff);call = 0;i = temp_i;
      }
      else if (streq(current_string, "call")) call = 1;
      else if (dmap__index_exists(current_string)) {
        strcpy(restbuff, itemtoassm+i); memset(itemtoassm+i, 0, itemtoassm_size-i);
        if (intel) {snprintf(longstr, longstr_size, "%p", (char*)dmap__char_index(current_string));} 
        else {snprintf(longstr,longstr_size, "%p", (char*)dmap__char_index(current_string));}
        strsize = strlen(current_string);
        strcpy(itemtoassm+i-strsize, longstr);
        temp_i = strlen(itemtoassm);
        strcat(itemtoassm,restbuff); call = 0; i= temp_i;
      }
      memset(current_string, 0, sizeof(current_string));
      } 
  }
clean:
  free((void*)restbuff);
  free((void*)longstr);
  return retv;
}
