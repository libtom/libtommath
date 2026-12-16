#include "tommath_private.h"
#ifdef S_MP_CTZ_D_C
/* LibTomMath, multiple-precision integer library -- Tom St Denis */
/* SPDX-License-Identifier: Unlicense */




#if (defined _MSC_VER)
#include <intrin.h>
#endif
/* TODO: C_ount T_railing Z_eros, but LTM has mp_cnt_lsb, change? */
int s_mp_ctz_d(mp_digit v)
{
#if !( (defined __GNUC__)  || (defined __clang__)|| (defined __INTEL_COMPILER) || (defined MP_DIV_EXACT_USE_FALLBACK) )
#if (defined _MSC_VER)
   unsigned long count_ms = 0;
#else
   int count = 0;
#endif
#endif
   if (v == 0u) {
      return (sizeof(mp_digit) * CHAR_BIT);
   }

   /*
      __builtin_ctz

      Supported by GCC >=3.4
      clang, exact version unknown

      GCC > 14 has __builtin_ctzg (type generic)

      MSVC has _BitScanForward and _BitScanForward64, needs intrin.h
      Also _tzcnt_u32 and _tzcnt_u64 in immintrin.h if supported (needs BMI1)

      C23 has stdc_trailing_zeros() in stdbit.h
   */
#if (\
      (defined(__GNUC__) && ((__GNUC__ >= 3) || ((__GNUC__ == 3) && (__GNUC_MINOR__ >= 4))))\
      || (defined __clang__)\
      || (defined __INTEL_COMPILER)\
    )
#ifdef MP_16BIT
   return __builtin_ctz(v);
#elif (defined MP_64BIT)
   return __builtin_ctzll(v);
#else
   return __builtin_ctzl(v);
#endif

#elif (defined _MSC_VER)
#ifdef MP_64BIT
   /*
      MSVC accepts zero as the input, sets output to zero and
      returns zero.
      Zero has already been caught above, so no need for that check.
    */
   (void) _BitScanForward64(&count_ms, (unsigned __int64)v);
   return (int)count_ms;
#else
   (void) _BitScanForward(&count_ms, (unsigned long)v);
   return (int)count_ms;
#endif

#else
   while ((v & 1u) == 0) {
      count++;
      v >>= 1;
   }
   return count;
#endif
}



#endif
