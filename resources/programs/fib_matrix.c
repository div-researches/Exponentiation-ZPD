#include <stdio.h>
#include <stdlib.h>



#define SQ2_MTX_SZ 4



void mult_mod_sq2_mtx(const unsigned* mtx1, const unsigned* mtx2, unsigned m, unsigned* res) {
   unsigned mtx1_c[SQ2_MTX_SZ], mtx2_c[SQ2_MTX_SZ];
   
   int i;
   for (i = 0; i < SQ2_MTX_SZ; ++i) {
      mtx1_c[i] = mtx1[i];
      mtx2_c[i] = mtx2[i];  
   }
   
   for (i = 0; i < SQ2_MTX_SZ; ++i) {
      int row = i / 2;
      int col = i % 2;

      unsigned m1 = (mtx1_c[row * 2 + 0] % m) * (mtx2_c[0 * 2 + col] % m);
      unsigned m2 = (mtx1_c[row * 2 + 1] % m) * (mtx2_c[1 * 2 + col] % m);

      m1 %= m;
      m2 %= m;

      res[i] = (m1 + m2) % m;
   }
}


void pow_mod(unsigned* mtx, unsigned k, unsigned m, unsigned* res) {
   res[0] = 1; res[1] = 0; 
   res[2] = 0; res[3] = 1;

   while (k > 0) {
      if (k & 1) {
         mult_mod_sq2_mtx(res, mtx, m, res);
      }
      mult_mod_sq2_mtx(mtx, mtx, m, mtx); 
      k >>= 1;
   }
}


void check_scan_res(int scan_res, int expec_res) {
   if (scan_res != expec_res) {
      fprintf(stderr, "Invalid input!");
      abort();
   }
}



int main() {
   unsigned mtx[SQ2_MTX_SZ] = {0u};
   unsigned result[SQ2_MTX_SZ] = {0u};
   unsigned n, m;

   int i, scan_res;
   for (i = 0; i < SQ2_MTX_SZ; ++i) {
      scan_res = scanf("%u", &mtx[i]);
      check_scan_res(scan_res, 1);      
   }
         
   scan_res = scanf("%u%u", &n, &m);
   check_scan_res(scan_res, 2);

   pow_mod(mtx, n, m, result);

   for (i = 0; i < SQ2_MTX_SZ; ++i) { printf("%u ", result[i]); }
   printf("\n");

   return 0;
}
