#include "tommath_private.h"
#ifdef S_MP_INVMOD_D_C
/* LibTomMath, multiple-precision integer library -- Tom St Denis */
/* SPDX-License-Identifier: Unlicense */



mp_digit s_mp_invmod_d(mp_digit b)
{
   mp_digit x = b;
   x = (x * (mp_digit)(2 - b * x)) & MP_MASK;
   x = (x * (mp_digit)(2 - b * x)) & MP_MASK;
   x = (x * (mp_digit)(2 - b * x)) & MP_MASK;
   /* MP_xBIT with x in 31,32 */
#if MP_DIGIT_BIT > 16
   x = (x * (mp_digit)(2 - b * x)) & MP_MASK;
#endif
   /* MP_64BIT */
#if MP_DIGIT_BIT > 32
   x = (x * (mp_digit)(2 - b * x)) & MP_MASK;
#endif
   return x;
}


#endif
