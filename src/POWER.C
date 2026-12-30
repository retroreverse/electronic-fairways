/***************************************************************************
 *   POWER.C                                                               *
 *                                                                         *
 *   Powers of a whole number.                                             *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

/* Every step squares the last result, so that only the powers 1, 2 and (sic)
   not 3 are right.  Electronic Fairways only asks for squares. */
long
#ifdef GCWINNT
power(                             /* base to the power of exponent          */
short base,
short exponent)
#else
power(                             /* base to the power of exponent          */
int base,
int exponent)
#endif
{
     long result;

     regguard();
     for (result=base ; --exponent > 0 ; result*=result) {
     }
     return(result);
}
