/**
 * Copy values from an array to another.
 */
#include <stdio.h>
#include <time.h>
#include <immintrin.h>

void affichage_naif(float* array0,size_t taille){
  printf("array0 : ");
  for(size_t i = 0 ; i < taille ; ++i){
    printf("%f ", array0[i]);
  }
  printf("\n");
}

void affichage_SSE(float* array1, size_t taille){
  printf("array1 : ");
  for(size_t i = 0 ; i < taille ; ++i){
    printf("%f ", array1[i]);
  }
  printf("\n");
}

void copy_naif(float* array0, float* array1,size_t taille){
  clock_t begin = clock();
  for(size_t i = 0; i < taille; i++){
    array1[i] = array0[i];
  }
  clock_t end = clock();
  unsigned long millis = (end -  begin) * 1000 / CLOCKS_PER_SEC;
  printf( "Copy naive en %ld ms\n", millis );
}

void copy_SSE(float* array0, float* array2, size_t taille){
  clock_t begin = clock();
  size_t i = 0;
  for(; i < taille-4; i+=4){
  // Load 4 values from the first array into a SSE register.
  __m128 r0 = _mm_load_ps( array0+i );
  // Store the content of the register into the second array.
  _mm_store_ps( array2+i, r0 );
  }
  for(; i<taille; i++){
    array2[i] = array0[i];
  }
  clock_t end = clock();
  unsigned long millis = (end -  begin) * 1000 / CLOCKS_PER_SEC;
  printf( "Copy SSE en %ld ms\n", millis );
}

int main(int argc, char *argv[])
{
  if (argc<2){
    printf("Besoin de 1 argument !");
  }
  size_t taille = (size_t)atoi(argv[1]);
  // Static arrays are stored into the stack thus we need to add an alignment attribute to tell the compiler to correctly align both arrays.
  float* array0 = _mm_malloc(taille*sizeof(float),16);
  float* array1 = _mm_malloc(taille*sizeof(float),16);
  float* array2 = _mm_malloc(taille*sizeof(float),16);

  for(size_t i = 0; i < taille; i++){
    array0[i] = (float)i;
  }

  copy_naif(array0, array1, taille);
  copy_SSE(array0, array2, taille);
  
  
  //affichage_naif(array0, taille);
  //affichage_SSE(array1, taille);
  
  _mm_free(array0);
  _mm_free(array1);
  _mm_free(array2);

  return 0;
}
