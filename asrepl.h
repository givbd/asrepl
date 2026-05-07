#ifndef asrepl_HH
#define asrepl_HH
#include <sys/mman.h>
#include <signal.h>
#include <stdio.h>
#include <stddef.h> 
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h> 

#include "sizes_asrepl.h"
void rmcharu(char* first, char second, char third);
extern void* assembledbuff_main;
extern int intel;
void callexecheap(void* heap);
int __sh_handle(char* inputbuff, char* itemtoassm, void* execbuff, int* p_retf, char* extrainfo);
void __as_repl_putintobuff(char* itemtoassm, char* inputbuff);

int __resolve_syms(char* itemtoassm); 
char lchare(char*e, char c);
char rchare(char*e, char c);
void sigHandle(int sig);
int __assm_ret(char* itemtoassm, void* execbuff, char* extrainfo) ;
int addret(char* assembledbuff);
int assemble(void* assembledbuff, char* itemtoassemble);
int streq(char* first, char* second);

void rmlchar(char* item, char item2);
void rmrchar(char* item, char item2);
void rmchar(char* item, char item2);
int createdata(char* item);

typedef struct __hashitem {
  char*name;
  char*item;
  int size;
} funcitem;

typedef struct hashmap {
  char* name;
  char* item;
} testhshmap;

extern testhshmap dmap[dmap_size+1];
int removeline(char* item);
#define START_MESSAGE "For help: type help and return\n"
#define assemble_on 1 
#define h_help "cmds (not as): \n exit: exit out of the program\n scrpl: get rid of line\n help: reprint this\n putb: print out the current buffer\n scrap: reset the buff\n run: exec the buff\n intel: switch to intel syntax\n att: switch back to att syntax\n resolve: use the resolve syms function on the buffer, for debugging purposes\n to declare data\n  d: <varname>[<size>] = <item: string or int>\n  MAKE SURE TO INCLUDE THE SIZE IN BYTES\n  Assembly is a typeless language, the size is bytes and not anything else\n  You can call libc and libm functions, and they will be resolved\n"
#define prot_size prot_const
#define EOfp   {.name="endoffuncs", .item = 0, .size = -1}
#define EOfp_n "endoffuncs"
#define EOfp_i 0
#define EOfp_s -1
#endif

