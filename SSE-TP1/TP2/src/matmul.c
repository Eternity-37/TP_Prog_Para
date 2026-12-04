#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <immintrin.h>

#define access(dim,x,y) x*dim+y

void naive_mul(float *A, float *B, float *res, size_t dim) {
  clock_t begin = clock();
  for(size_t i = 0; i< dim;i++){
    for(size_t j = 0; j< dim; j++){
      float restemp = 0;
      for(size_t k = 0; k< dim; k++){
        restemp += A[access(dim,i,k)]*B[access(dim,k,j)];
      }
      res[access(dim,i,j)] = restemp;
    }
  }
  clock_t end = clock();
  unsigned long millis = (end -  begin) * 1000 / CLOCKS_PER_SEC;
  printf( "naive mult en %ld ms\n", millis );
  printf("\n");
}

void scal2_mul(float *A, float *B, float *res, size_t dim) {
  clock_t begin = clock();
  for(size_t i = 0; i< dim;i++){
    for(size_t k = 0; k< dim; k++){
      float a = A[access(dim,i,k)];
      for(size_t j = 0; j< dim; j++){
        res[access(dim,i,j)] += a*B[access(dim,k,j)];
      }
    }
  }
  clock_t end = clock();
  unsigned long millis = (end -  begin) * 1000 / CLOCKS_PER_SEC;
  printf( "Scalaire 2 mult en %ld ms\n", millis );
  printf("\n");
}

void vect_mul(float *A, float *B, float *res, size_t dim) {
  clock_t begin = clock();
  for(size_t i = 0; i< dim;i++){
    for(size_t k = 0; k< dim; k++){
      __m128 a = _mm_set1_ps(A[access(dim,i,k)]);
      size_t j =0;

      for(; j< dim-4; j++){
        float* C = &res[access(dim,i,j)];
        __m128 res = _mm_load_ps(C,);
        res[access(dim,i,j)] += a*B[access(dim,k,j)];
      }

      for(;j<dim; j++){

      }
    }
  }
  clock_t end = clock();
  unsigned long millis = (end -  begin) * 1000 / CLOCKS_PER_SEC;
  printf( "vect mult en %ld ms\n", millis );
  printf("\n");
}

void check(float *A, float *B, float *res, size_t dim) {
  float *exp = calloc(dim * dim,sizeof(float));

  naive_mul(A, B, exp, dim);

  for (size_t i = 0; i < dim * dim; i++) {
    if (exp[i] != res[i]) {
      printf("Value at %lu differs: %f\n", i, exp[i] - res[i]);
    }
  }
}

int main() {
  size_t dim = 1024;

  float *A = malloc(dim * dim * sizeof(float));
  float *B = malloc(dim * dim * sizeof(float));
  float *C = calloc(dim * dim, sizeof(float));

  for (size_t i = 0; i < dim * dim; i++) {
    A[i] = rand() % 5;
    B[i] = rand() % 5;
  }

  scal2_mul(A,B,C,dim);
  // your code or function here

// you can activate check by adding -DCHECK_MUL to your command line
#ifdef CHECK_MUL
  check(A, B, C,dim);
#endif

  free(A);
  free(B);
  free(C);

  return 0;
}
