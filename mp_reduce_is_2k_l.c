#include "tommath_private.h"
#ifdef MP_REDUCE_IS_2K_L_C
/* LibTomMath, multiple-precision integer library -- Tom St Denis */
/* SPDX-License-Identifier: Unlicense */

/* determines if reduce_2k_l can be used */
bool mp_reduce_is_2k_l(const mp_int *a)
{
   if (mp_iszero(a)) {
      return false;
   } else if (a->used == 1) {
      return true;
   } else if (a->used > 1) {
      /* a = 2**p - d and reduce_2k_l is fast only for a small d, so the upper half of the digits must be -1 */
      int ix, iy;
      mp_digit top = a->dp[a->used - 1];
      /* the top digit can be partial, 2**k - 1 */
      if ((top & (top + 1u)) != 0u) {
         return false;
      }
      iy = (top == MP_DIGIT_MAX) ? 1 : 0;
      for (ix = a->used - 2; (ix >= 0) && (a->dp[ix] == MP_DIGIT_MAX); ix--) {
         ++iy;
      }
      return (iy >= (a->used/2));
   } else {
      return false;
   }
}

#endif
