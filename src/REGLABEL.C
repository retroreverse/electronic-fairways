#ifdef GCWINNT
/***************************************************************************
 *   REGLABEL.C                                                            *
 *                                                                         *
 *   The version text with the state of the registration, and the version  *
 *   as a number.                                                          *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   REGLABEL.C                                                            *
 *                                                                         *
 *   The registration label of SFAELF.  reglabel() gives the text          *
 *   shown in the start-up line: the version, then "-DEMO" when the        *
 *   copy is not registered or the edition (the player limit) when         *
 *   there is one.  version_number() gives the version as a number for     *
 *   the registration key.                                                 *
 *                                                                         *
 **************************************************************************/
#endif

#include "HOST.H"
#include "SFALIB.H"

#ifdef GCWINNT
/*
Returns the label of this copy: "1.00-DEMO" for a copy that is not
registered, "1.00-2" for a registered one with a limit of 2 players, "1.00"
for one without a limit.  The text lives in the ring of VSPR2.C, so it is
good until a few more strings are built.
*/
#else
/*
Returns the label of this copy: "1.01-DEMO" for a copy that is not
registered, "1.01-2" for a registered one with a limit of 2 players, "1.01"
for one without a limit.  The text lives in the ring of VSPR2.C, so it is
good until a few more strings are built.
*/
#endif
char* reglabel(void) /* label of this copy                   */
{
  /* a demo copy: say so in the label */
  if (regdemo) {
    return (spr2("%s-DEMO", vertxt));
  }
  /* the edition's player limit */
  if (regedition > 0) {
    return (spr2("%s-%d", vertxt, regedition));
  }
  return (spr2("%s", vertxt));
}

#ifdef GCWINNT
/*
Returns the digits of the version text as a number: 100 for "1.00".
*/
#else
/*
Returns the digits of the version text as a number: 101 for "1.01".
*/
#endif
long version_number(void) /* version text as a number             */
{
  char* s;
  long n = 0;

  for (s = vertxt; *s; ++s) {
    if (isdigit(*s)) {
      n = n * 10 + (*s - '0');
    }
  }
  return (n);
}
