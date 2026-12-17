#include "tommath_private.h"
#ifdef MP_MULMOD_C
/* LibTomMath, multiple-precision integer library -- Tom St Denis */
/* SPDX-License-Identifier: Unlicense */

/* d = a * b (mod c) */
mp_err mp_mulmod(const mp_int *a, const mp_int *b, const mp_int *c, mp_int *d)
{
   mp_err err;
   if (d == c) {
      /* the result overwrites the modulus, so work with a copy of it */
      mp_int t;
      if ((err = mp_init_copy(&t, c)) != MP_OKAY) {
         return err;
      }
      err = mp_mulmod(a, b, &t, d);
      mp_clear(&t);
      return err;
   }
   if ((err = mp_mul(a, b, d)) != MP_OKAY) {
      return err;
   }
   return mp_mod(d, c, d);
}
#endif
