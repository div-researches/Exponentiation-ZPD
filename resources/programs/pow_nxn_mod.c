#include <stdio.h>
#include <string.h>
#include <stdlib.h>



/* TESTING */
#if 0

#define N 10
#define MOD 22u
#define POW 360885u

#define R10(a,b,c,d,e,f,g,h,i,j) {a,b,c,d,e,f,g,h,i,j}

static const unsigned DATASET[10][10] = {
      R10(4,3,9,8,2,6,7,6,7,3),
      R10(9,7,3,2,2,2,4,6,1,3),
      R10(10,3,4,2,7,6,1,1,9,3),
      R10(7,10,9,7,5,4,9,9,2,9),
      R10(10,10,2,9,8,2,8,4,8,0),
      R10(4,1,4,6,0,1,1,8,3,2),
      R10(10,6,1,10,9,3,7,8,9,4),
      R10(5,0,8,4,10,5,9,3,7,3),
      R10(0,4,1,6,7,10,10,10,6,1),
      R10(10,4,7,10,4,4,5,5,7,4)
};


void print_mat(const unsigned (*M)[N]) {
   for (size_t r = 0; r < N; ++r) {
      for (size_t c = 0; c < N; ++c)
         printf("%u ", M[r][c]);
      putchar('\n');
   }
}

#endif



void mat_mul_mod(const unsigned (*A)[N], const unsigned (*B)[N], unsigned m, unsigned out[][N]) {
   for (size_t r = 0; r < N; ++r) {
      for (size_t c = 0; c < N; ++c) {
	 unsigned sum = 0u;

         for (size_t k = 0; k < N; ++k)
            sum = (sum + (A[r][k] * B[k][c]) % m) % m;

	 out[r][c] = sum;
      }
   }
}


void powNxN(unsigned (*A)[N], unsigned k, unsigned m) {
   const size_t bytes = (size_t)N * N * sizeof(unsigned);

   unsigned (*buf1)[N] = (unsigned (*)[N])malloc(bytes);
   unsigned (*buf2)[N] = (unsigned (*)[N])malloc(bytes);
  
   unsigned (*res_mat)[N] = buf1;
   unsigned (*temp_mat)[N] = buf2;
   
   unsigned (*pow_mat)[N] = A;
   unsigned (*swap_mat)[N];
   
   if (!buf1 || !buf2) { 
      fprintf(stderr, "Memory allocation failure!\n"); 
      free(buf1); free(buf2); 
      abort(); 
   }

   memset(res_mat, 0u, bytes);
   for (size_t i = 0; i < N; ++i)
      res_mat[i][i] = 1u % m;


   for (; k; k >>= 1u) {
      if (k & 1u) {
         mat_mul_mod(res_mat, pow_mat, m, temp_mat);
         swap_mat = res_mat; res_mat = temp_mat; temp_mat = swap_mat;
      }

      mat_mul_mod(pow_mat, pow_mat, m, temp_mat);
      swap_mat = pow_mat; pow_mat = temp_mat; temp_mat = swap_mat;
   }

   memmove(A, res_mat, bytes);

   free(buf1);
   free(buf2);
}



#if 0
int main() {
   unsigned M[N][N];
   memcpy(M, DATASET, sizeof M);
   powNxN(M, POW, MOD);
   print_mat(M);
   return 0;
}
#endif
