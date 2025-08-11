/* João Paulo Soares Lopes 2410876  33A */
#include "peqcomp.h"

int main(int argc, char *argv[]) {
  FILE *myfp;
  unsigned char codigo[190];
  funcp funcaoSBas;
  int res,res2,res3,res4;

  /* Abre o arquivo fonte */
  if ((myfp = fopen("testes/teste1.txt", "r")) == NULL) {
    perror("Falha na abertura do arquivo fonte");
    return 1;
  }
  /* compila a função SBas */
  funcaoSBas = peqcomp(myfp, codigo);
  fclose(myfp);
  /* chama a função */
  res = (*funcaoSBas)(9,3);  /* passando argumentos apropriados */
  /* Abre o arquivo fonte */
  if ((myfp = fopen("testes/teste2.txt", "r")) == NULL) {
    perror("Falha na abertura do arquivo fonte");
    return 1;
  }
 
  funcaoSBas = peqcomp(myfp, codigo);
  fclose(myfp);

  res2 = (*funcaoSBas)(3,9);
  

  if ((myfp = fopen("testes/teste3.txt", "r")) == NULL) {
    perror("Falha na abertura do arquivo fonte");
    return 1;
  }

  funcaoSBas = peqcomp(myfp, codigo);
  fclose(myfp);

  res3 = (*funcaoSBas)(9,3,1); 


  if ((myfp = fopen("testes/teste4.txt", "r")) == NULL) {
    perror("Falha na abertura do arquivo fonte");
    return 1;
  }

  funcaoSBas = peqcomp(myfp, codigo);
  fclose(myfp);

  res4 = (*funcaoSBas)(9,3);  
  
  printf("valor de retorno 1: %d \nvalor de retorno 2: %d \nvalor de retorno 3: %d \nvalor de retorno 4: %d \n",res,res2,res3,res4);

  return 0;
}