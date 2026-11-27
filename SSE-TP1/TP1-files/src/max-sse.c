/**
 * Copy values from an array to another.
 */
#include <stdio.h>
#include <time.h>
#include <immintrin.h>

void max_naif(float* array0, size_t taille){
    clock_t begin = clock();
    double max = array0[0];
    size_t indice_max = 0;
    for(size_t i = 0 ; i < taille ; ++i){
        if (array0[i]>max){
            max = array0[i];
            indice_max = i;
        }
    }
    clock_t end = clock();
    unsigned long millis = (end -  begin) * 1000 / CLOCKS_PER_SEC;
    printf( "Finished in %ld ms\n", millis );
    printf("naif max : ");
    printf("%f", max);
    printf("\n");
}

void max_SSE(float* array1, size_t taille){
  printf("array1 : ");
  for(size_t i = 0 ; i < taille ; ++i){
    printf("%f ", array1[i]);
  }
  printf("\n");
}

void allocation_naif(float* array0, size_t taille){
  for(size_t i = 0; i < taille; i++){
    array0[i] = (float)i;
  }
}

void allocation_SSE(float* array0, float* array1, size_t taille){
  size_t i = 0;
  for(; i < taille-4; i+=4){
    // Load 4 values from the first array into a SSE register.
  __m128 r0 = _mm_load_ps( array0+i );
  // Store the content of the register into the second array.
  _mm_store_ps( array1+i, r0 );
  }
  for(; i<taille; i++){
    array1[i] = array0[i];
  }
}

int main(int argc, char *argv[])
{
  size_t taille = (size_t)atoi(argv[1]);
  // Static arrays are stored into the stack thus we need to add an alignment attribute to tell the compiler to correctly align both arrays.
  float* array0 = _mm_malloc(taille*sizeof(float),16);
  float* array1 = _mm_malloc(taille*sizeof(float),16);

  allocation_naif(array0, taille);
  allocation_SSE(array0, array1, taille);
  
  max_naif(array0, taille);
  //max_SSE(array1, taille);
  
  _mm_free(array0);
  _mm_free(array1);

  return 0;
}
