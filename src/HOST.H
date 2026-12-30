#ifdef GCWINNT
/***************************************************************************
 *   HOST.H                                                                *
 *                                                                         *
 *   The host's interface: Worldgroup 3 for Windows NT.                    *
 ***************************************************************************/

#ifndef HOST_H
#define HOST_H

#include "gcomm.h"
#include "majorbbs.h"

#define HOSTNAME "WG3NT"           /* part of the text a key is made from    */

#endif
#else
/***************************************************************************
 *   HOST.H                                                                *
 *                                                                         *
 *   The host's interface.  The sources use the names of the Worldgroup 3  *
 *   SDK, whose options define GCDOS.  MBBS6 is defined for the version    *
 *   for The Major BBS 6.25; without both it is Worldgroup 1/2.            *
 ***************************************************************************/
#ifndef HOST_H
#define HOST_H

#include "gcomm.h"
#include "majorbbs.h"

#ifdef GCDOS

#define HOSTNAME "WG3D"            /* part of the text a key is made from    */

#else

#ifdef MBBS6
#define HOSTNAME "MBBS"
#else
#define HOSTNAME "WG12"
#endif

typedef int GBOOL;
typedef FILE *HMCVFILE;            /* an open message file                   */
typedef BTVFILE DFAFILE;

#define dfaOpen(name,length,owner)   opnbtv(name,length)
#define dfaClose(file)               clsbtv(file)
#define dfaSetBlk(file)              setbtv(file)
#define dfaAcqLO(record,keynum)      alobtv(record,keynum)
#define dfaGetEQ(record,key,keynum)  geqbtv(record,key,keynum)
#define dfaInsert(record)            insbtv(record)
#define dfaUpdate(record)            updbtv(record)

#define usroff(chan)                 (&user[chan])
#define usrcls                       class

#endif

#endif
#endif
