#include "asrepl.h"



int dmcounter = 0;
testhshmap dmap[dmap_size+1];

int dmap__index_exists(char* string) {
  for (int i =0; i < dmcounter; i++) {
    if (streq(dmap[i].name, string)) {
      return 1;
    }
  }
  return 0;
}

long dmap__char_index(char* string) {
  for (int i = 0; i< dmcounter; i++) {
    if (streq(dmap[i].name, string)) {
      return (long)dmap[i].item;
    }
  }
  return -1;
}

void freedmap() {
  for (int i = 0; i< dmcounter; i++) {
    free((void*)dmap[i].item);
    free((void*)dmap[i].name);
  }

}




typedef union converttochar {
  int item;
  struct {
    char first; 
    char second; 
    char third; 
    char fourth;
  };    
} convtochar;


int createdata(char* inputbuff) {

      if (dmcounter >= dmap_size - prot_const) {
        printf ( " insufficient amount of memory left for dmap");
      }

      rmcharu(inputbuff, ' ', '"');
      rmlchar(inputbuff, 'd');
      rmlchar(inputbuff, ':');
      char *namebuff=malloc(namebuff_size);
      memset(namebuff, 0, namebuff_size);
      int murphy = 0;
      char* sizestart = NULL;
      char* sizeend = NULL;
      char sizebuff[sizebuff_size];
      memset(sizebuff, 0, sizebuff_size);
      convtochar cool;
      for (int i = 0; i< strlen(inputbuff); i++) {
          if (inputbuff[i] == '[') {
            sizestart = inputbuff+i+1;
          } else if (inputbuff[i] == ']') {if (sizestart) {sizeend = inputbuff+i; goto continueing;} else {printf("Invalid Syntax\n"); free((void*)namebuff);return -1;}}
      } 
      printf("No Size found\n");
        free((void*)namebuff);
     return -2;

      
      continueing:
      strncpy(sizebuff, sizestart, sizeend - sizestart);
      int size = atoi(sizebuff);
      if (size == 0) {
    printf("failed to alloc mem\n");
        free((void*)namebuff);
    return -3;
  }
      char* chardatabuff = (char*)malloc(size);
      if (chardatabuff == NULL) {
        printf("Failed to allocate memory\n");    
        
        return -3;
      }

      

      
      for (int i = 0; i < strlen(inputbuff); i++) {if (inputbuff[i] == '=') {murphy = i+1; break;}  }
      for (int i = 0; i<namebuff_size; i++) {if(inputbuff[i] =='[') {break;} namebuff[i] = inputbuff[i];}
      
      if (murphy == 0) {
        free((void*)chardatabuff);
        free((void*)namebuff);
    printf("there was no '=' in the input buffer\n");
        return 0;
      }
      if (inputbuff[murphy] == '"' && inputbuff[strlen(inputbuff) - 1] == '"') {
        char j;
        char jjk;
        unsigned short sj;
        for (int i = 0; i < strlen(inputbuff) - murphy; i++) {
          j = inputbuff[i+murphy + 1];
          if (jjk) {
            
            switch (j) {
          case 'n': 
            sj = '\n'; 
            break;
          case 't':
            sj = '\t';
            break;
          case 'r':
            sj = '\r';
          break;
          case 'b':
          sj = '\b';
          break;
          case 'f':
          sj = '\f'; break;
          case 'v':
          sj = '\v'; break;
          case '\\':
          sj = '\\'; break;
          case '\'':
          sj = '\''; break;
          case '"':
          sj = '"'; break;
          case 'x':
            for (char* lbozo = &j; lbozo < &j+2; lbozo++){
              if ((*lbozo < 48 || *lbozo > 57 ) && ((*lbozo < 65 || *lbozo > 70) && (*lbozo < 97 || *lbozo > 102))) {break;}
              else { if (*lbozo >=48 && *lbozo <= 57) {sj += (*lbozo - 48) * (16*(2 - (lbozo - &j +1)));} else if (*lbozo >=65 || *lbozo >=70) {sj+=(*lbozo-55) * (16*(2 - (lbozo - &j +1)));} else {sj+=(*lbozo-87) * (16*(2 - (lbozo - &j +1)));}}
            }
          /* hex */ break;
          default:
            for (char* lbozo = &j; lbozo < &j+3; lbozo++) {
              if (*lbozo < 48 || *lbozo > 55) {break;}
              else {sj+=(*lbozo-48)*(8*(3-(lbozo-&j+1)));}
            }



          /*octal*/break;

              

            } 
        if (sj > 255) {
          printf("failed to create data escape operator is not correct\n");
          return  -69;
        }
            


            chardatabuff[i-1] = sj;
           jjk = 0;
        continue;
          }
          if (j == '\\') {
            
            jjk = 1;
            continue;
          }
          if (j == '"') {
            break;
          }
          
          chardatabuff[i] = j;
        }
        dmap[dmcounter].name = namebuff;
        dmap[dmcounter].item = chardatabuff;
        dmcounter++;
        
      }
      else if (inputbuff[murphy] == '{' && inputbuff[strlen(inputbuff) - 1] == '}') {

      
      } 
      else if (inputbuff[murphy] >= 48 && inputbuff[murphy] <= 57) {
        cool.item = atoi(inputbuff+murphy);
        
        int sizeofitem;
        if (cool.fourth != 0 ) {
        sizeofitem=4;
        }
    else if (cool.third != 0) {
        sizeofitem=3;
        }
        if (cool.second != 0) {
        sizeofitem=2;
        } 
        if (cool.first != 0) {
        sizeofitem=1;
        }
        if (sizeofitem > size) {
        printf("Invalid size for number\n");
        free((void*)chardatabuff);
        free((void*)namebuff);
        return -6;
        } else {
        chardatabuff[0] = cool.first;
        chardatabuff[1] = cool.second; 
        chardatabuff[2] = cool.third; 
        chardatabuff[3] = cool.fourth;
        dmap[dmcounter].name = namebuff;
        dmap[dmcounter].item = chardatabuff;
        dmcounter++;
        }
      } 
      else {
        printf("invallid data terminating\n");
        free((void*)chardatabuff); 
        free((void*)namebuff);
    return -4;
      }
      return 0;      
}
