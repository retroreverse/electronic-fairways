/***************************************************************************
 *   ISQRT.C                                                               *
 *                                                                         *
 *   The square root in whole numbers.                                     *
 ***************************************************************************/

#include "HOST.H"
#include "SFALIB.H"

#ifdef GCWINNT
short
#else
int
#endif
isqrt(                             /* square root of value, rounded down     */
long value)
{
     long root;
     long square;

     regguard();
     if ((root=value) > 1L) {
          do {                     /* halve it until it is too small ...     */
               root/=2L;
          } while (root*root > value);
          while (root < value) {   /* ... and count up from there            */
               square=root*root;
               if (square > value) {
                    root--;
                    break;
               }
               if (square == value) {
                    break;
               }
               root++;
          }
     }
#ifdef GCWINNT
     return((short)root);
#else
     return((int)root);
#endif
}
