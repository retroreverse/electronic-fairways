/***************************************************************************
 *   SFAELF.C                                                              *
 *                                                                         *
 *   Electronic Fairways (Soft Arts Ltd.): eighteen holes of golf.         *
 ***************************************************************************/

#include "HOST.H"
#ifdef GCWINNT
#include "SFAELF.H"
#endif
#include "SFALIB.H"
#ifndef GCWINNT
#include "SFAELF.H"
#endif

void EXPORT init__sfaelf(void);
GBOOL elf_sttrou(void);
void menu_command(void);
void next_hole(void);
void choose_club(void);
void ask_swing(void);
#ifdef GCWINNT
void swing(short strength);
#else
void swing(int strength);
#endif
void ask_putt(void);
#ifdef GCWINNT
void putt(short strength);
void on_green(short feet);
void penalty(short msg);
#else
void putt(int strength);
void on_green(int feet);
void penalty(int msg);
#endif
void show_scores(void);
#ifdef GCWINNT
short enter_score(short score);
short count_players(void);
#else
int enter_score(int score);
int count_players(void);
#endif
char *txv_scores(void);
void elf_stsrou(void);
void elf_huprou(void);
void elf_finrou(void);

/*--- the module's data ---------------------------------------------------*/

char version[]="1.00";
char mdfname[]="SFAELF.MDF";
struct module elfmod={
     "",NULL,elf_sttrou,elf_stsrou,NULL,NULL,elf_huprou,NULL,NULL,elf_finrou
};
char *lies[]={
     "the fairway",
     "rough patches of grass and dirt",
     "trees",
     "adjacent fairway",
     "a sand trap",
     "a small pond"
};
#ifdef GCWINNT
short holes[NHOLES][NCOLS]={       /* the course: yards, par, right, left   */
#else
int holes[NHOLES][NCOLS]={         /* the course: yards, par, right, left   */
#endif
     {361,4,SAND_TRAP,TREES    },
     {389,4,ADJACENT ,ADJACENT },
     {206,3,SAND_TRAP,TREES    },
     {500,5,ROUGH    ,TREES    },
     {408,4,TREES    ,SAND_TRAP},
     {359,4,POND     ,SAND_TRAP},
     {424,4,SAND_TRAP,TREES    },
     {388,4,SAND_TRAP,SAND_TRAP},
     {196,3,ROUGH    ,TREES    },
     {400,4,ROUGH    ,TREES    },
     {560,5,ROUGH    ,TREES    },
     {132,3,TREES    ,TREES    },
     {357,4,SAND_TRAP,SAND_TRAP},
     {294,4,TREES    ,SAND_TRAP},
     {475,5,TREES    ,ADJACENT },
     {375,4,SAND_TRAP,TREES    },
     {180,3,POND     ,TREES    },
     {550,5,POND     ,POND     }
};
#ifdef GCWINNT
short regmsgs[]={ACTCOD,0};
#else
int regmsgs[]={ACTCOD,0};
#endif

#ifdef GCWINNT
char scoretxt[1000];               /* text of the variable SFAELF_HGHSCR     */
#else
char scoretxt[1000]={0};           /* text of the variable SFAELF_HGHSCR     */
#endif
char *hostname;
#ifdef GCWINNT
short modstt;
#else
int modstt;
#endif
struct topten top;                 /* the best scores                        */
DFAFILE *elfdat;
HMCVFILE elfmb;

void EXPORT                        /* the module's entry point               */
init__sfaelf(void)
{
#ifdef GCWINNT
     short i;
#else
     int i;
#endif

     hostname=HOSTNAME;
     vertxt=version;
     elfmb=regcheck("SFAELF",regmsgs,0);
     stzcpy(elfmod.descrp,gmdnam(mdfname),MNMSIZ);
     modstt=register_module(&elfmod);
     register_textvar("SFAELF_HGHSCR",txv_scores);
     elfdat=dfaOpen("SFAELF.DAT",sizeof(struct topten),NULL);
     if (!dfaAcqLO(&top,0)) {
          setmem(&top,sizeof(struct topten),0);
          for (i=0 ; i < NTOP ; i++) {
               setmem(top.userid[i],UIDSIZ-1,NOBODY);
               top.score[i]=0;
          }
          dfaInsert(&top);
     }
     dclvda(sizeof(struct elfvda));
     show_product_line(elfmod.descrp);
}

GBOOL                              /* a line of input                        */
elf_sttrou(void)
{
     if (usrptr->flags&OPCHAT) {
          elf_huprou();
          return(0);
     }
     setmbk(elfmb);
     dfaSetBlk(elfdat);
     if (usrptr->flags&INJOIP) {
          if (usrptr->flags&ABOIP) {
               switch (usrptr->substt) {
               case RDFILE:
                    closefile(&elfptr->fp);
                    show_prompt(ELFPMT);
                    break;
               default:
                    show_prompt(usrptr->substt);
               }
          }
          else {
               show_prompt(usrptr->substt);
          }
     }
     else {
          switch (usrptr->substt) {
          case RDFILE:
               btuclo(usrnum);
               closefile(&elfptr->fp);
               show_prompt(ELFPMT);
               break;
          default:
               do {
                    bgncnc();
                    if (margc == 0) {
                         switch (usrptr->substt) {     /* all the same       */
                         default:
                              if (elfptr->dfltchr) {
                                   input[0]=elfptr->dfltchr;
                                   input[1]='\0';
                                   margv[0]=input;
                                   margn[0]=input+1;
                                   margc=1;
                                   inplen=1;
                                   bgncnc();
                              }
                              else {
                                   show_prompt(usrptr->substt);
                              }
                         }
                    }
                    else if (sameto("?",nxtcmd)) {
                         switch (usrptr->substt) {
                         case ELFPMT:
                              show_prompt(ELFMNU);
                              break;
                         case SELCLB:
                              prfmsg(CLBCHC);
                              msgreprompt(WHEREB,elfptr->distance,
                                          lies[elfptr->lie]);
                              break;
                         case PCTSWG:
                              msgreprompt(POSHLP);
                              break;
                         case SELPOT:
                              prfmsg(POPHLP);
                              msgreprompt(ONGREEN,elfptr->distance);
                              break;
                         default:
                              show_prompt(usrptr->substt);
                              break;
                         }
                         cncall();
                    }
                    else if (sameas("x",nxtcmd)) {
                         switch (usrptr->substt) {
                         case ELFPMT:
                              prfmsg(EXIELF);
                              elfptr->flags|=ELF_EXIT;
                              break;
                         default:
                              show_prompt(ELFPMT);
                              break;
                         }
                         cncall();
                    }
                    else {
                         switch (usrptr->substt) {
                         case 0:
                              cncchr();
                              show_prompt(ELFMNU);
                              break;
                         case ELFPMT:
                              menu_command();
                              break;
                         case SELCLB:
                              choose_club();
                              break;
                         case PCTSWG:
                              ask_swing();
                              break;
                         case SELPOT:
                              ask_putt();
                              break;
                         default:
                              fatalmsg("Sub-state Error");
                         }
                    }
               } while (!endcnc());
          }
     }
     outprf(usrnum);
     return(!(elfptr->flags&ELF_EXIT));
}

void
#ifdef GCWINNT
show_prompt(                       /* ask for input; the menu is followed    */
short substt)                      /*   by its prompt                       */
#else
show_prompt(                       /* ask for input; the menu is followed    */
int substt)                        /*   by its prompt                        */
#endif
{
     char *last;

     switch (substt) {
     case ELFMNU:
     case ELFPMT:
          elfptr->flags&=~ELF_PLAY;
          prfmsg(substt,reglabel());
          substt=ELFPMT;
          break;
     default:
          prfmsg(substt);
     }
     usrptr->substt=substt;
     elfptr->dfltchr='\0';
     if (prfptr > prfbuf) {        /* a last character is the default answer */
          last=prfptr-1;
          if (!isspace(*last) && *last != ':' && *last != '\b') {
               elfptr->dfltchr=*last;
               *last='\0';
          }
     }
}

void
menu_command(void)
{
     char command;

     switch (command=cncchr()) {
     case 'I':
          if ((elfptr->fp=showopen("SFAELF.INS")) == NULL) {
               msgreprompt(CNTOPN);
          }
          else {
               show_prompt(RDFILE);
          }
          break;
     case 'T':
          show_scores();
          break;
     case 'P':
          if (!hasmkey(ACSKEY)) {
               msgreprompt(NOACCS);
          }
          else if (regedition > 0 && count_players() >= regedition) {
               msgreprompt(PLRLIM);
          }
          else {
               setmem(elfptr,sizeof(struct elfvda),0);
               elfptr->flags|=ELF_PLAY;
               prfmsg(WELCOME,usaptr->userid);
               next_hole();
          }
          break;
     default:
          msgreprompt(*nxtcmd == '\0' ? BADSEL : BADCMD,command);
     }
}

void
next_hole(void)                    /* the ball is in the cup: go on          */
{
#ifdef GCWINNT
     short hole;
     short par;
#else
     int hole;
     int par;
#endif

     if (++elfptr->hole > 1) {
          elfptr->score+=elfptr->strokes;
          par=holes[elfptr->hole-2][PAR];
          prfmsg(SCRPT1,elfptr->hole-1,elfptr->strokes);
          if (elfptr->strokes == 1) {
               prf("  *** A hole in one! ***");
          }
          else if (elfptr->strokes > par+2) {
               prf("  (Keep your head down!)");
          }
          else if (elfptr->strokes == par) {
               prf("  A par--nice going!");
          }
          else if (elfptr->strokes == par-1) {
               prf("  A birdie!");
          }
          else if (elfptr->strokes == par-2) {
               prf("  An eagle!");
          }
          if (elfptr->hole <= NHOLES) {
               prfmsg(SCRPT2,elfptr->hole-1 == 1
                             ? "first hole"
                             : spr2("last %d holes",elfptr->hole-1),
                      elfptr->totpar,elfptr->score);
          }
     }
     if (regdemo && elfptr->hole > 1) {
          prfmsg(DEMOVR);
          show_prompt(ELFPMT);
     }
     else if (elfptr->hole > NHOLES) {
          prfmsg(FINSCR,elfptr->totpar,elfptr->score);
          prfmsg(enter_score(elfptr->score) ? MADTOP : NOTTOP);
          show_prompt(ELFPMT);
     }
     else {
          hole=elfptr->hole-1;
          prfmsg(HOLDSC,elfptr->hole,holes[hole][YARDS],holes[hole][PAR],
                 lies[holes[hole][RIGHT]],lies[holes[hole][LEFT]]);
          elfptr->lie=FAIRWAY;
          elfptr->strokes=0;
          elfptr->totpar+=holes[hole][PAR];
          elfptr->distance=holes[hole][YARDS];
          show_prompt(SELCLB);
     }
}

void
choose_club(void)
{
#ifdef GCWINNT
     short club;
#else
     int club;
#endif

     if (!isdigit(*nxtcmd) || (club=cncint()) < 1 || club > NCLUBS) {
          msgreprompt(INVCLB);
     }
     else {
          elfptr->club=club;
          show_prompt(PCTSWG);
     }
}

void
ask_swing(void)                    /* how strong the swing is to be          */
{
#ifdef GCWINNT
     short strength;
#else
     int strength;
#endif
     char command;

     if (isdigit(*nxtcmd)) {
          if ((strength=cncint()) < 1 || strength > MAXSWING) {
               msgreprompt(POSHLP);
          }
          else {
               swing(strength);
          }
     }
     else if ((command=cncchr()) == 'C') {
          show_prompt(SELCLB);
     }
     else {
          msgreprompt(*nxtcmd == '\0' ? BADSEL : BADCMD,command);
     }
}

void
#ifdef GCWINNT
swing(
short strength)                    /* 1 to MAXSWING                         */
#else
swing(
int strength)                      /* 1 to MAXSWING                          */
#endif
{
#ifdef GCWINNT
     short lie=FAIRWAY;            /* where it lies, then where it lands     */
     short distance;
     short yards;
     short offline;
     short msg;
#else
     int lie;
     int distance;
     int yards;
     int offline;
     int msg;
#endif

     elfptr->strokes++;
     distance=elfptr->distance;
     switch (lie=elfptr->lie) {
     case ROUGH:
     case TREES:
     case SAND_TRAP:
          if (rndint(1,10) < lie+4 && (distance > 75 || lie == SAND_TRAP)) {
               if (lie != SAND_TRAP || rndint(1,10) > 6) {
                    distance-=PERCENT(distance,2);
                    prfmsg(lie == TREES ? HITREE : DUBBED,distance);
                    elfptr->lie=ROUGH;
                    elfptr->distance=distance;
               }
               else {
                    prfmsg(TRAPPED);
               }
               show_prompt(SELCLB);
               return;
          }
     }
     yards=PERCENT(strength,300-elfptr->club*20);
     yards+=PERCENT(PERCENT(strength,yards/6),rndint(0,99));
     offline=PERCENT(PERCENT(strength,PERCENT(yards,20)),rndint(0,99));
     distance=isqrt(power(offline,2)+power(abs(distance-yards),2));
     if (distance < 1) {
          prfmsg(INHOLE);
          next_hole();
     }
     else if (distance < 27) {
          prfmsg(HOWFAR,yards);
          on_green(distance*3);
     }
     else {
#ifdef GCWINNT
          if ((elfptr->distance-yards < 0 && offline < 30)
           || distance > elfptr->distance+75) {
#else
          if ((elfptr->distance-yards < 0 && offline < 30)
           || elfptr->distance+75 < distance) {
#endif
               prfmsg(TOOHARD);
#ifdef GCWINNT
               if (distance > elfptr->distance+75) {
#else
               if (elfptr->distance+75 < distance) {
#endif
                    lie=OUTSIDE;
               }
          }
          else if (offline < 0) {
               lie=FAIRWAY;
          }
          else {
               if (rndint(1,10) > 5) {
                    msg=SLICED;
                    lie=holes[elfptr->hole-1][LEFT];
               }
               else {
                    msg=HOOKED;
                    lie=holes[elfptr->hole-1][RIGHT];
               }
               if (offline > 45) {
                    msg=(msg == SLICED ? BADSLC : BADHOOK);
                    lie=OUTSIDE;
               }
               prfmsg(msg);
          }
          prfmsg(HOWFAR,yards);
          switch (lie) {
          case POND:
               penalty(INWATR);
               break;
          case OUTSIDE:
               penalty(OUTBND);
               break;
          default:
               elfptr->lie=lie;
               elfptr->distance=distance;
               prfmsg(LANDED,distance,
                      offline > 0 ? spr2("%d yard%s offline ",offline,
                                         offline > 1 ? "s" : "") : "",
                      lies[lie]);
          }
          show_prompt(SELCLB);
     }
}

void
ask_putt(void)                     /* how strong the putt is to be           */
{
#ifdef GCWINNT
     short strength;
#else
     int strength;
#endif

     if (isdigit(*nxtcmd) && (strength=cncint()) >= 1
      && strength <= MAXPUTT) {
          putt(strength);
     }
     else {
          msgreprompt(POPHLP);
     }
}

void
#ifdef GCWINNT
putt(
short strength)                    /* 1 to MAXPUTT                          */
#else
putt(
int strength)                      /* 1 to MAXPUTT                           */
#endif
{
#ifdef GCWINNT
     short force;
     short feet;
#else
     int force;
     int feet;
#endif

     elfptr->strokes++;
     force=strength*33/10;
     feet=elfptr->distance;
     feet-=PERCENT(force,60);
     feet-=PERCENT(rndint(0,99),force*11/100);
     if (feet < -2) {
          prf("\rPassed by the cup!");
          feet=-feet;
          on_green(feet);
     }
     else if (feet > 2) {
          prf("\rPutt short.");
          on_green(feet);
     }
     else {
          prf("\rYou holed it!\r");
          next_hole();
     }
}

void
#ifdef GCWINNT
on_green(                          /* the ball is on the green               */
short feet)                        /*   this far from the cup               */
#else
on_green(                          /* the ball is on the green               */
int feet)                          /*   this far from the cup                */
#endif
{
     elfptr->distance=feet;
     prfmsg(ONGREEN,feet);
     show_prompt(SELPOT);
}

void
#ifdef GCWINNT
penalty(                           /* tell why, and count a stroke           */
short msg)
#else
penalty(                           /* tell why, and count a stroke           */
int msg)
#endif
{
     prfmsg(msg);
     elfptr->strokes++;
}

void
show_scores(void)
{
#ifdef GCWINNT
     short i;
#else
     int i;
#endif

     prfmsg(TOPHDR);
     for (i=0 ; i < NTOP ; i++) {
          prfmsg(i == 0 ? SCRLN1 : SCRLN2,i+1,top.userid[i],top.score[i]);
     }
     show_prompt(ELFPMT);
}

#ifdef GCWINNT
short                              /* returns 1 if the score comes into the */
enter_score(                       /*   list; the lowest is the best         */
short score)
#else
int                                /* returns 1 if the score comes into the  */
enter_score(                       /*   list; the lowest is the best         */
int score)
#endif
{
#ifdef GCWINNT
     short i;
#else
     int i;
#endif

     for (i=0 ; i < NTOP ; i++) {
          if (top.score[i] > score || top.userid[i][0] == NOBODY) {
#ifdef GCWINNT
               movmem(&top.score[i],&top.score[i+1],
                      (NTOP-1-i)*sizeof(short));
#else
               movmem(&top.score[i],&top.score[i+1],
                      (NTOP-1-i)*sizeof(int));
#endif
               movmem(top.userid[i],top.userid[i+1],(NTOP-1-i)*UIDSIZ);
               top.score[i]=score;
               strcpy(top.userid[i],usaptr->userid);
               dfaGetEQ(NULL,&top,0);
               dfaUpdate(&top);
               return(1);
          }
     }
     return(0);
}

#ifdef GCWINNT
short                              /* how many are playing now              */
#else
int                                /* how many are playing now               */
#endif
count_players(void)
{
#ifdef GCWINNT
     short i;
     short n;
#else
     int i;
     int n;
#endif

     n=0;
     for (i=0 ; i < nterms ; i++) {
          if (usroff(i)->usrcls == ACTUSR && usroff(i)->state == modstt
           && (((struct elfvda *)vdaoff(i))->flags&ELF_PLAY)) {
               n++;
          }
     }
     return(n);
}

char *                             /* the best scores, for other modules     */
txv_scores(void)
{
#ifdef GCWINNT
     short i;
#else
     int i;
#endif

     setmem(scoretxt,sizeof(scoretxt),0);
     if (top.userid[0][0] != NOBODY) {
          clrprf();
          prfmsg(TOPHDR);
          for (i=0 ; i < NTOP ; i++) {
               prfmsg(i == 0 ? SCRLN1 : SCRLN2,i+1,top.userid[i],
                      top.score[i]);
          }
          movmem(prfbuf,scoretxt,strlen(prfbuf));
          clrprf();
     }
     return(scoretxt);
}

void                               /* a status of the channel                */
elf_stsrou(void)
{
     setmbk(elfmb);
     switch (status) {
     case CYCLE:
          if (usrptr->substt == RDFILE) {
               if (!showpage(&elfptr->fp)) {
                    show_prompt(ELFPMT);
                    outprf(usrnum);
               }
               break;
          }
     default:
          dfsthn();
     }
}

void                               /* a user hangs up                        */
elf_huprou(void)
{
     if (usrptr->state == modstt) {
          closefile(&elfptr->fp);
     }
}

void                               /* the system shuts down                  */
elf_finrou(void)
{
     clsmsg(elfmb);
     dfaClose(elfdat);
}
