#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

//#include <time.h>
//#include "lista.h"
//#include "tabelahash.h"

char * tratarString(char[]);

int main(int argc, char *argv[]) {
     
   char frase[] = "O rato. é Muito / leg.al";
   char * fraseNova = tratarString(frase);

   printf("%s", fraseNova);

   return 0; 
} 

char * tratarString(char original[]) {
   char * tratada = malloc(sizeof(char) * (strlen(original) + 1));
   int contTratada = 0;
   for (int i = 0; i < strlen(original); i++) {
      original[i]  = tolower(original[i]);
      if (original[i] == ' ' || (original[i] >= 'a' && original[i] <= 'z')) {
         tratada[contTratada] = original[i];
         contTratada++;
      }
   }

   tratada[contTratada] = '\0';
   return tratada;
   
}