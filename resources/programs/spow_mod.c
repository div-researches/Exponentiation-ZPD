#include <stdio.h>
#include <stdlib.h>



unsigned pow_mod(unsigned n, unsigned k, unsigned m) {
   unsigned mult = n % m;
   unsigned prod = 1;
   
   while (k > 0) {
      if (k & 1) {
         prod = (prod * mult) % m;
      }
      mult = (mult * mult) % m; k >>= 1;
   }
   return prod;
}


unsigned etf(unsigned n) {
   unsigned result = n;
   for (unsigned i = 2; (i * i) <= n; ++i) {
      if (n % i == 0) {
         while (n % i == 0) n /= i;
         result -= result / i;
      }
   }
   if (n > 1) result -= result / n;
   return result;
}


#if 0
unsigned spow_mod(unsigned n, unsigned k, unsigned m) {
   if (m == 1) return 0u;

   unsigned res = 1;
   for (; k > 0; --k) {
      unsigned phi = etf(m);
      res = pow_mod(n, (res % phi) + phi, m);
   }
   return res;
}
#endif


unsigned spow_mod(unsigned a, unsigned b, unsigned m) {
   if (m == 1) return 0u;
   if (b == 0) return 1u;
   unsigned phi_m = etf(m);   
   unsigned exp = spow_mod(a, b - 1, phi_m);
   return pow_mod(a, exp + phi_m, m);
}



int main() {
   unsigned a, b, n;

   int scan_res;
   scan_res = scanf("%u%u%u", &a, &b, &n);

   if (scan_res != 3) {
      fprintf(stderr, "Wrong input!\n");
      abort();
   }

   printf("%u\n", spow_mod(a, b, n));

   return 0;
}
