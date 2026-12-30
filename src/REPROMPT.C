#ifdef GCWINNT
/***************************************************************************
 *   REPROMPT.C                                                            *
 *                                                                         *
 *   msgreprompt() sends a message and repeats the prompt of the state the *
 *   player is in.                                                         *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   REPROMPT.C                                                            *
 *                                                                         *
 *   Message helper for SFAELF.  msgreprompt() sends a message from        *
 *   the .MSG file and then puts the player back at the prompt of the      *
 *   state being played.                                                   *
 *                                                                         *
 **************************************************************************/
#endif

#include "HOST.H"
#include "SFALIB.H"

#ifdef GCWINNT
/*
Sends message number msgno (with its arguments) to the player, takes the
rest of the input line away with cncall() and shows the prompt of the
current substate again.
*/
void msgreprompt(           /* send a message, then re-prompt       */
                 short msgno, /*   message number in the .MSG file    */
                 ...)       /*   arguments for the message's %s etc */
#else
/*
Sends message number msgno (with its arguments) to the player, takes the
rest of the input line away with cncall() and re-displays the prompt of his
current substate.
*/
void msgreprompt(           /* send a message, then re-prompt       */
                 int msgno, /*   message number in the .MSG file    */
                 ...)       /*   arguments for the message's %s etc */
#endif
{
  va_list ap;

  va_start(ap, msgno);
  vprfmsg(msgno, ap);
  cncall();
  show_prompt(usrptr->substt);
}
