/***************************************************************************
 *   SFAELF.H                                                              *
 *                                                                         *
 *   Electronic Fairways (Soft Arts Ltd.): records and constants of        *
 *   SFAELF.C.                                                             *
 ***************************************************************************/
#ifdef GCWINNT
#ifndef SFAELF_H
#define SFAELF_H

#include "SFAELFM.H"               /* message and option numbers             */

#define NHOLES   18                /* holes of the course                    */
#define NCLUBS   12                /* clubs in the bag                       */
#define MAXSWING 100               /* full swing, in percent                 */
#define MAXPUTT  30                /* hardest putt                           */
#define NTOP     10                /* players in the list of best scores     */
#define NOBODY   '.'               /* fills the names of empty places        */

/* where a ball lies, or what is beside a hole: index of lies[] */
#define FAIRWAY    0
#define ROUGH      1
#define TREES      2
#define ADJACENT   3
#define SAND_TRAP  4
#define POND       5               /* costs a stroke                         */
#define OUTSIDE    6               /* out of bounds, costs a stroke; no text */

/* columns of holes[][] */
#define YARDS    0                 /* from tee to cup                        */
#define PAR      1
#define RIGHT    2                 /* what is on its right, see above        */
#define LEFT     3                 /*   and on its left                      */
#define NCOLS    4

struct elfvda {                    /* what is kept for each channel          */
     short hole;                   /* +00 1 to NHOLES                        */
     short totpar;                 /* +02 par of the holes so far            */
     short lie;                    /* +04 where the ball lies                */
     short distance;               /* +06 to the cup: yards, feet if on green*/
     short club;                   /* +08 1 to NCLUBS                        */
     short strokes;                /* +0A for this hole                      */
     short score;                  /* +0C for the holes before it            */
     short flags;                  /* +0E ELF_ flags                         */
     FILE *fp;                     /* +10 the file that is being shown       */
     char dfltchr;                 /* +14 default answer of the prompt       */
};

#define ELF_EXIT 0x01              /* leaves the module                      */
#define ELF_PLAY 0x02              /* is playing                             */

#define elfptr ((struct elfvda *)vdaptr)

struct topten {                    /* the only record of SFAELF.DAT          */
     char key[1];                  /* +000 always empty                      */
     char userid[NTOP][UIDSIZ];    /* +001 who, best first                   */
     short score[NTOP];            /* +12E                                   */
     char spare[694];              /* +142                                   */
};

extern char scoretxt[];            /* text of the variable SFAELF_HGHSCR     */

#define PERCENT(n,pct) ((short)(((long)(n)*(long)(pct)+50L)/100L))

#endif
#else
#ifndef SFAELF_H
#define SFAELF_H

#include "SFAELFM.H"               /* message and option numbers             */

#define NHOLES   18                /* holes of the course                    */
#define NCLUBS   12                /* clubs in the bag                       */
#define MAXSWING 100               /* full swing, in percent                 */
#define MAXPUTT  30                /* hardest putt                           */
#define NTOP     10                /* players in the list of best scores     */
#define NOBODY   '.'               /* fills the names of empty places        */

/* where a ball lies, or what is beside a hole: index of lies[] */
#define FAIRWAY    0
#define ROUGH      1
#define TREES      2
#define ADJACENT   3
#define SAND_TRAP  4
#define POND       5               /* costs a stroke                         */
#define OUTSIDE    6               /* out of bounds, costs a stroke; no text */

/* columns of holes[][] */
#define YARDS    0                 /* from tee to cup                        */
#define PAR      1
#define RIGHT    2                 /* what is on its right, see above        */
#define LEFT     3                 /*   and on its left                      */
#define NCOLS    4

struct elfvda {                    /* what is kept for each channel          */
     int hole;                     /* +00 1 to NHOLES                        */
     int totpar;                   /* +02 par of the holes so far            */
     int lie;                      /* +04 where the ball lies                */
     int distance;                 /* +06 to the cup: yards, feet if on green*/
     int club;                     /* +08 1 to NCLUBS                        */
     int strokes;                  /* +0A for this hole                      */
     int score;                    /* +0C for the holes before it            */
     int flags;                    /* +0E ELF_ flags                         */
     FILE *fp;                     /* +10 the file that is being shown       */
     char dfltchr;                 /* +14 default answer of the prompt       */
};

#define ELF_EXIT 0x01              /* leaves the module                      */
#define ELF_PLAY 0x02              /* is playing                             */

#define elfptr ((struct elfvda *)vdaptr)

struct topten {                    /* the only record of SFAELF.DAT          */
     char key[1];                  /* +000 always empty                      */
     char userid[NTOP][UIDSIZ];    /* +001 who, best first                   */
     int score[NTOP];              /* +12D                                   */
     char spare[697];              /* +141                                   */
};

#define PERCENT(n,pct) ((int)(((long)(n)*(long)(pct)+50L)/100L))

#endif
#endif
