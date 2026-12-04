#include "tommath_private.h"
#ifdef MP_DIV_EXACT_D_C
/* LibTomMath, multiple-precision integer library -- Tom St Denis */
/* SPDX-License-Identifier: Unlicense */

/* TODO: pull them together? */
static mp_err s_mp_div_exact_odd_d(const mp_int *a, mp_digit d, mp_int *q)
{
   mp_err err = MP_OKAY;
   mp_digit d_inv, al, ql;
   mp_word carry, prod;
   int i;

   if ((err = mp_grow(q, a->used)) != MP_OKAY) {
      return err;
   }
   q->used = a->used;
   d_inv = s_mp_invmod_d(d);
   carry = 0;

   for (i = 0; i < a->used; i++) {
      /* Mainly for legibility, lines below are already overly long */
      al = a->dp[i];
      /*
         We can save a branch for a machine word addition by
         adding B unconditionally, so if branching is more
         expensive than the addition...
       */
      if (al >= (carry & MP_MASK)) {
         ql = (mp_digit)((((mp_word)al - (carry & MP_MASK)) * d_inv) & MP_MASK);
      } else {
         ql = (mp_digit)((((mp_word)al + ((mp_word)1 << MP_DIGIT_BIT) - (carry & MP_MASK)) * d_inv) & MP_MASK);
      }

      q->dp[i] = ql;

      prod = ((mp_word)ql * (mp_word)d) + carry;
      if (prod > al) {
         carry = (prod - al) >> MP_DIGIT_BIT;
      } else {
         carry = 0;
      }
   }

   /* No residual if d|a */
   if (carry != 0) {
      return MP_VAL;
   }

   mp_clamp(q);
   return MP_OKAY;
}

mp_err mp_div_exact_d(const mp_int *a, mp_digit d, mp_int *q)
{
   mp_err err = MP_OKAY;
   int shift_bits = 0;
   mp_int rem;

   if (d == 0) {
      return MP_VAL;
   }
   if (mp_iszero(a)) {
      mp_zero(q);
      return MP_OKAY;
   }
   if ((err = mp_init(&rem)) != MP_OKAY) {
      return err;
   }
   /* Shortcut for powers of two */
   if (MP_IS_2EXPT(d)) {
      shift_bits = s_mp_ctz_d(d);
      if ((err = mp_div_2d(a, shift_bits, q, &rem)) != MP_OKAY)                                           goto LTM_ERR;
      if (!mp_iszero(&rem)) {
         err = MP_VAL;
      }
      goto LTM_ERR;
   }

   /* If even, strip the trailing zeros to make it odd */
   if ((d & 1u) == 0) {
      shift_bits = s_mp_ctz_d(d);
      d >>= shift_bits;

      if ((err = mp_div_2d(a, shift_bits, q, &rem)) != MP_OKAY)                                           goto LTM_ERR;
      if (!mp_iszero(&rem)) {
         err = MP_VAL;
         goto LTM_ERR;
      }
      err = s_mp_div_exact_odd_d(q, d, q);
   } else {
      /* d is already odd, run exact division directly on 'a' */
      err = s_mp_div_exact_odd_d(a, d, q);
   }
LTM_ERR:
   mp_clear(&rem);
   return err;
}

#endif

