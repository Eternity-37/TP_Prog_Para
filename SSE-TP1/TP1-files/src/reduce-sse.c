/**
 * Copy values from an array to another.
 */
#include <stdio.h>
#include <time.h>
#include <immintrin.h>

void reduce_naif(float* array, size_t taille){
    clock_t begin = clock();
    float somme = 0;
    for(size_t i = 0 ; i < taille ; ++i){
        somme += array[i];
    }
    clock_t end = clock();
    unsigned long millis = (end -  begin) * 1000 / CLOCKS_PER_SEC;
    printf( "Reduce naif en %ld ms\n", millis );
    printf("naif reduce : ");
    printf("%f", somme);
    printf("\n");
}

void reduce_SSE(float* array, size_t taille){
  clock_t begin = clock();
  size_t i = 0;
  float sommetotale = 0;
  for(; i < taille-4; i+=4){
    // Load 4 values from the first array into a SSE register.
    __m128 arraysomme = _mm_load_ps(array);
    for(i =4; i+4<taille; i+=4){
      sommetotale += arraysomme[0] + arraysomme[1] + arraysomme[2] + arraysomme[3];
      arraysomme = _mm_load_ps(array+i);
    }
    // Store the content of the register into the second array.
    float array_temp[ 4 ] __attribute__((aligned(16)));
    _mm_store_ps( array_temp, arraysomme );
    for(int j=0;j<4;j++){
        sommetotale += array_temp[j];
    }
  }
  for(; i<taille; i++){
    sommetotale += array[i];
  }
  clock_t end = clock();
  unsigned long millis = (end -  begin) * 1000 / CLOCKS_PER_SEC;
  printf( "Reduce SSE en %ld ms\n", millis );
  printf("SSE reduce : ");
  printf("%f", sommetotale);
  printf("\n");
}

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

int main(int argc, char *argv[])
{
  if (argc<2){
    printf("Besoin de 1 argument !");
  }
  size_t taille = (size_t)atoi(argv[1]);
  float* array0 = _mm_malloc(taille*sizeof(float),16);
  //float* array1 = _mm_malloc(taille*sizeof(float),16);
  //float* array2 = _mm_malloc(taille*sizeof(float),16);

  for(size_t i = 0; i < taille; i++){
    array0[i] = (float)i;
  }

  reduce_naif(array0, taille);
  reduce_SSE(array0, taille);
  
  //affichage_naif(array0, taille);
  //affichage_SSE(array1, taille);
  
  _mm_free(array0);
  //_mm_free(array1);
  //_mm_free(array2);

  return 0;
}
