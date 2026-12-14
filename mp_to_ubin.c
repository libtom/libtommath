#include "tommath_private.h"
#ifdef MP_TO_UBIN_C
/* LibTomMath, multiple-precision integer library -- Tom St Denis */
/* SPDX-License-Identifier: Unlicense */

/* store in unsigned [big endian] format */
mp_err mp_to_ubin(const mp_int *a, uint8_t *buf, size_t maxlen, size_t *written)
{
   size_t count = mp_ubin_size(a), pos = count;
   mp_word pending = 0;
   int i, bits = 0;

   if (count > maxlen) {
      return MP_BUF;
   }

   /* Carry up to seven bits between digits and fill the big-endian buffer
    * backwards. The top digit may contain fewer than MP_DIGIT_BIT bits. */
   for (i = 0; i < a->used; ++i) {
      pending |= (mp_word)a->dp[i] << bits;
      bits += MP_DIGIT_BIT;
      while ((bits >= 8) && (pos > 0u)) {
         buf[--pos] = (uint8_t)(pending & 255u);
         pending >>= 8;
         bits -= 8;
      }
   }
   if (pos > 0u) {
      buf[--pos] = (uint8_t)(pending & 255u);
   }

   if (written != NULL) {
      *written = count;
   }

   return MP_OKAY;
}
#endif
