typedef unsigned long clock_t;
clock_t clock(void);
#include <stdint.h>
#include <stdio.h>
/*
 ****************************************************************************
 *
 *                   "DHRYSTONE" Benchmark Program
 *                   -----------------------------
 *                                                                            
 *  Version:    C, Version 2.1
 *                                                                            
 *  File:       dhry_1.c (part 2 of 3)
 *
 *  Date:       May 25, 1988
 *
 *  Author:     Reinhold P. Weicker
 *
 ****************************************************************************
 */

/*
  Original from https://github.com/sifive/benchmark-dhrystone
  Modified for the NEORV32 Processor
*/

#define TIME

#include <string.h>
#include "dhry.h"


#ifndef DHRY_ITERS
#define DHRY_ITERS 20000
#endif

/* Global Variables: */

Rec_Pointer     Ptr_Glob,
                Next_Ptr_Glob;
int             Int_Glob;
Boolean         Bool_Glob;
char            Ch_1_Glob,
                Ch_2_Glob;
int             Arr_1_Glob [50];
int             Arr_2_Glob [50] [50];

//extern char     *malloc ();
Enumeration     Func_1 ();
  /* forward declaration necessary since Enumeration may not simply be int */

#ifndef REG
        Boolean Reg = false;
#define REG
        /* REG becomes defined as empty */
        /* i.e. no register variables   */
#else
        Boolean Reg = true;
#endif

/* variables for time measurement: */

#ifdef TIMES
struct tms      time_info;
extern  int     times ();
                /* see library function "times" */
#define Too_Small_Time (2*HZ)
                /* Measurements should last at least about 2 seconds */
#endif
#ifdef TIME
// extern long time();
                /* see library function "time"  */
#define Too_Small_Time 2
                /* Measurements should last at least 2 seconds */
#endif
#ifdef MSC_CLOCK
#define Too_Small_Time (2*HZ)
#endif

long            Begin_Time,
                End_Time,
                User_Time;
float           Microseconds,
                Dhrystones_Per_Second;

/* end of variables for time measurement */


int main (void)
/*****/

  /* main program, corresponds to procedures        */
  /* Main and Proc_0 in the Ada version             */
{
#define GPIO_PORT_DIR (*(volatile unsigned int*)0xFFFC0008UL)
#define GPIO_PORT_OUT (*(volatile unsigned int*)0xFFFC0004UL)
        One_Fifty       Int_1_Loc;
  REG   One_Fifty       Int_2_Loc;
        One_Fifty       Int_3_Loc;
  REG   char            Ch_Index;
        Enumeration     Enum_Loc;
        Str_30          Str_1_Loc;
        Str_30          Str_2_Loc;
  REG   int             Run_Index;
  REG   int             Number_Of_Runs;


  { /* *****  NEORV32-SPECIFIC ***** */
    //neorv32_rte_setup();
    //neorv32_cpu_csr_write(CSR_MIE, 0); // no interrupt, thanks
    
    //neorv32_uart1_setup(19200, 0);
    // check available hardware extensions and compare with compiler flags
    //neorv32_rte_check_isa(0); // silent = 0 -> show message if isa mismatch

    //printf("NEORV32: Processor running at %u Hz\n", (uint32_t)125000000UL);
    //printf("NEORV32: Executing Dhrystone (%u iterations). This may take some time...\n\n", (uint32_t)DHRY_ITERS);

    // clear cycle counter
    //neorv32_cpu_set_mcycle(0);

#ifndef RUN_DHRYSTONE
    #warning DHRYSTONE HAS NOT BEEN COMPILED! Use >>make USER_FLAGS+=-DRUN_DHRYSTONE clean_all exe<< to compile it.

    // inform the user if you are actually executing this
    //printf("ERROR! DhryStone has not been compiled. Use >>make USER_FLAGS+=-RUN_DHRYSTONE clean_all exe<< to compile it.\n");

    while(1);
#endif
  } /* ***** /NEORV32-SPECIFIC ***** */


  /* Initializations */
  { /* *****  NEORV32-SPECIFIC ***** */
    // use static memory allocation, no dynamic malloc
    //Next_Ptr_Glob = (Rec_Pointer) malloc (sizeof (Rec_Type));
    //Ptr_Glob = (Rec_Pointer) malloc (sizeof (Rec_Type));
    static Rec_Type Rec_Type_v0, Rec_Type_v1;
    Next_Ptr_Glob = &Rec_Type_v0;
    Ptr_Glob = &Rec_Type_v1;
  } /* ***** /NEORV32-SPECIFIC ***** */


  Ptr_Glob->Ptr_Comp                    = Next_Ptr_Glob;
  Ptr_Glob->Discr                       = Ident_1;
  Ptr_Glob->variant.var_1.Enum_Comp     = Ident_3;
  Ptr_Glob->variant.var_1.Int_Comp      = 40;
  strcpy (Ptr_Glob->variant.var_1.Str_Comp, 
          "DHRYSTONE PROGRAM, SOME STRING");
  strcpy (Str_1_Loc, "DHRYSTONE PROGRAM, 1'ST STRING");

  Arr_2_Glob [8][7] = 10;
        /* Was missing in published program. Without this statement,    */
        /* Arr_2_Glob [8][7] would have an undefined value.             */
        /* Warning: With 16-Bit processors and Number_Of_Runs > 32000,  */
        /* overflow may occur for this array element.                   */

  //printf ("\n");
  //printf ("Dhrystone Benchmark, Version 2.1 (Language: C)\n");
  //printf ("\n");
  if (Reg)
  {
    //printf ("Program compiled with 'register' attribute\n");
    //printf ("\n");
  }
  else
  {
    //printf ("Program compiled without 'register' attribute\n");
    //printf ("\n");
  }
#ifdef DHRY_ITERS
  Number_Of_Runs = DHRY_ITERS;
#else
  //printf ("Please give the number of runs through the benchmark: ");
  {
    int n;
    n = 300000;
    Number_Of_Runs = n;
  }
  //printf ("\n");
#endif


  /***************/
  /* Start timer */
  /***************/

/*
#ifdef TIMES
  times (&time_info);
  Begin_Time = (long) time_info.tms_utime;
#endif
#ifdef TIME
  Begin_Time = time ( (long *) 0);
#endif
#ifdef MSC_CLOCK
  Begin_Time = clock();
#endif
*/
//uint32_t JJ=0;
  //while (1)
  //{
  
  // { /* *****  NEORV32-SPECIFIC ***** */
  Begin_Time = (long)clock();
  // } /* ***** /NEORV32-SPECIFIC ***** */

  for (Run_Index = 1; Run_Index <= Number_Of_Runs; ++Run_Index)
  {

    Proc_5();
    Proc_4();
      /* Ch_1_Glob == 'A', Ch_2_Glob == 'B', Bool_Glob == true */
    Int_1_Loc = 2;
    Int_2_Loc = 3;
    strcpy (Str_2_Loc, "DHRYSTONE PROGRAM, 2'ND STRING");
    Enum_Loc = Ident_2;
    Bool_Glob = ! Func_2 (Str_1_Loc, Str_2_Loc);
      /* Bool_Glob == 1 */
    while (Int_1_Loc < Int_2_Loc)  /* loop body executed once */
    {
      Int_3_Loc = 5 * Int_1_Loc - Int_2_Loc;
        /* Int_3_Loc == 7 */
      Proc_7 (Int_1_Loc, Int_2_Loc, &Int_3_Loc);
        /* Int_3_Loc == 7 */
      Int_1_Loc += 1;
    } /* while */
      /* Int_1_Loc == 3, Int_2_Loc == 3, Int_3_Loc == 7 */
    Proc_8 (Arr_1_Glob, Arr_2_Glob, Int_1_Loc, Int_3_Loc);
      /* Int_Glob == 5 */
    Proc_1 (Ptr_Glob);
    for (Ch_Index = 'A'; Ch_Index <= Ch_2_Glob; ++Ch_Index)
                             /* loop body executed twice */
    {
      if (Enum_Loc == Func_1 (Ch_Index, 'C'))
          /* then, not executed */
        {
        Proc_6 (Ident_1, &Enum_Loc);
        strcpy (Str_2_Loc, "DHRYSTONE PROGRAM, 3'RD STRING");
        Int_2_Loc = Run_Index;
        Int_Glob = Run_Index;
        }
    }
      /* Int_1_Loc == 3, Int_2_Loc == 3, Int_3_Loc == 7 */
    Int_2_Loc = Int_2_Loc * Int_1_Loc;
    Int_1_Loc = Int_2_Loc / Int_3_Loc;
    Int_2_Loc = 7 * (Int_2_Loc - Int_3_Loc) - Int_1_Loc;
      /* Int_1_Loc == 1, Int_2_Loc == 13, Int_3_Loc == 7 */
    Proc_2 (&Int_1_Loc);
      /* Int_1_Loc == 5 */

  } /* loop "for Run_Index" */

  /**************/
  /* Stop timer */
  /**************/

/*
#ifdef TIMES
  times (&time_info);
  End_Time = (long) time_info.tms_utime;
#endif
#ifdef TIME
  End_Time = time ( (long *) 0);
#endif
#ifdef MSC_CLOCK
  End_Time = clock();
#endif
*/

  // { /* *****  NEORV32-SPECIFIC ***** */
     End_Time = (long)clock();
  // } /* ***** /NEORV32-SPECIFIC ***** */
  

   
  // printf ("\n");
  // printf ("Final values of the variables used in the benchmark:\n");
  // printf ("\n");
  printf ("%d,", (uint32_t)Int_Glob);
  //neorv32_uart1_printf ("%u\n", (uint32_t)Int_Glob);
  // printf ("        should be:   %u\n", 5);
  printf ("%d,", (uint32_t)Bool_Glob);
  //neorv32_uart1_printf ("%u\n", (uint32_t)Bool_Glob);
  // printf ("        should be:   %u\n", 1);
  //printf ("%c\n", (uint32_t)Ch_1_Glob);
  //neorv32_uart1_printf ("%c\n", (uint32_t)Ch_1_Glob);
  // printf ("        should be:   %c\n", 'A');
  //printf ("%c\n", (uint32_t)Ch_2_Glob);
  //neorv32_uart1_printf ("%c\n", (uint32_t)Ch_2_Glob);
  // printf ("        should be:   %c\n", 'B');
  printf ("%d,", (uint32_t)Arr_1_Glob[8]);
  //neorv32_uart1_printf ("%u\n", (uint32_t)Arr_1_Glob[8]);
  // printf ("        should be:   %u\n", 7);
  // printf ("Arr_2_Glob[8][7]:    %u\n", (uint32_t)Arr_2_Glob[8][7]);
  // printf ("        should be:   Number_Of_Runs + 10\n");
  // printf ("Ptr_Glob->\n");
  // printf ("  Ptr_Comp:          %u\n", (uint32_t) Ptr_Glob->Ptr_Comp);
  // printf ("        should be:   (implementation-dependent)\n");
  // printf ("  Discr:             %u\n", (uint32_t)Ptr_Glob->Discr);
  // printf ("        should be:   %u\n", 0);
  printf ("%d,", (uint32_t)Ptr_Glob->variant.var_1.Enum_Comp);
  //neorv32_uart1_printf ("%u\n", (uint32_t)Ptr_Glob->variant.var_1.Enum_Comp);
  // printf ("        should be:   %u\n", 2);
  // printf ("  Int_Comp:          %u\n", (uint32_t)Ptr_Glob->variant.var_1.Int_Comp);
  // printf ("        should be:   %u\n", 17);
  // printf ("  Str_Comp:          %s\n", Ptr_Glob->variant.var_1.Str_Comp);
  // printf ("        should be:   DHRYSTONE PROGRAM, SOME STRING\n");
  // printf ("Next_Ptr_Glob->\n");
  // printf ("  Ptr_Comp:          %u\n", (uint32_t) Next_Ptr_Glob->Ptr_Comp);
  // printf ("        should be:   (implementation-dependent), same as above\n");
  // printf ("  Discr:             %u\n", (uint32_t)Next_Ptr_Glob->Discr);
  // printf ("        should be:   %u\n", 0);
  // printf ("  Enum_Comp:         %u\n", (uint32_t)Next_Ptr_Glob->variant.var_1.Enum_Comp);
  // printf ("        should be:   %u\n", 1);
  printf ("%d,", (uint32_t)Next_Ptr_Glob->variant.var_1.Int_Comp);
  //neorv32_uart1_printf ("%u\n", (uint32_t)Next_Ptr_Glob->variant.var_1.Int_Comp);
  // printf ("        should be:   %u\n", 18);
  //printf ("  Str_Comp:          %s\n",
  //                              Next_Ptr_Glob->variant.var_1.Str_Comp);
  //printf ("        should be:   DHRYSTONE PROGRAM, SOME STRING\n");
  printf ("%d,", (uint32_t)Int_1_Loc);
  //neorv32_uart1_printf ("%u\n", (uint32_t)Int_1_Loc);
  //printf ("        should be:   %u\n", 5);
  printf ("%d,", (uint32_t)Int_2_Loc);
  //neorv32_uart1_printf ("%u\n", (uint32_t)Int_2_Loc);
  //printf ("        should be:   %u\n", 13);
  printf ("%d,", (uint32_t)Int_3_Loc);
  //neorv32_uart1_printf ("%u\n", (uint32_t)Int_3_Loc);
  //printf ("        should be:   %u\n", 7);
  printf ("%d", (uint32_t)Enum_Loc);
  //neorv32_uart1_printf ("%u\n", (uint32_t)Enum_Loc);
  //printf ("        should be:   %u\n", 1);
  //printf ("Str_1_Loc:           %s\n", Str_1_Loc);
  //printf ("        should be:   DHRYSTONE PROGRAM, 1'ST STRING\n");
  //printf ("Str_2_Loc:           %s\n", Str_2_Loc);
  //printf ("        should be:   DHRYSTONE PROGRAM, 2'ND STRING\n");
  //printf ("\n");

  User_Time = End_Time - Begin_Time;
  // neorv32_gpio_pin_set(JJ);
	// for (size_t i = 0; i < 8; i++)
	// {
	// 	if (i != JJ)
	// 	{
	// 		neorv32_gpio_pin_clr(i);
	// 	}
	// }
	

	// JJ++;
	// if (JJ >= 8)
	// {
	// 	JJ = 0;
	// }
  printf (" Done_Done\n");
  //neorv32_uart1_printf (" Done_Done\n");
//  if (User_Time < Too_Small_Time)
//  {
//    printf ("Measured time too small to obtain meaningful results\n");
//    printf ("Please increase number of runs\n");
//    printf ("\n");
//  }
//  else
  //{
/*
#ifdef TIME
    Microseconds = (float) User_Time * Mic_secs_Per_Second 
                        / (float) Number_Of_Runs;
    Dhrystones_Per_Second = (float) Number_Of_Runs / (float) User_Time;
#else
    Microseconds = (float) User_Time * Mic_secs_Per_Second 
                        / ((float) HZ * ((float) Number_Of_Runs));
    Dhrystones_Per_Second = ((float) HZ * (float) Number_Of_Runs)
                        / (float) User_Time;
#endif
*/
    //{ /* *****  NEORV32-SPECIFIC ***** */



      //printf("NEORV32: << DETAILED RESULTS (integer parts only) >>\n");
      //printf("NEORV32: Total cycles:      %u\n", (uint32_t)User_Time);
      //printf("NEORV32: Cycles per second: %u\n", (uint32_t)125000000UL);
      //printf("NEORV32: Total runs:        %u\n", (uint32_t)Number_Of_Runs);

      //printf("\n");
      //printf("NEORV32: DMIPS/s:           %u\n", (uint32_t)dhry_per_sec);
      //printf("NEORV32: DMIPS/s/MHz:       %u\n", (uint32_t)(dhry_per_sec / (125000000UL / 1000000)));

      //printf("\n");
      //printf("NEORV32: VAX DMIPS/s:       %u\n", (uint32_t)dhry_per_sec/1757);
      //printf("NEORV32: VAX DMIPS/s/MHz:   %u/1757\n", (uint32_t)(dhry_per_sec / (125000000UL / 1000000)));
    //} /* ***** /NEORV32-SPECIFIC ***** */
    /*
      //printf ("%6.1f \n", Microseconds);
      printf ("%d \n", (int)Microseconds);
      printf ("Dhrystones per Second:                      %u \n\n", (uint32_t)dhry_per_sec); }
      //printf ("%6.1f \n", Dhrystones_Per_Second);
      printf ("%d \n", (int)Dhrystones_Per_Second);
      printf ("\n");
    */
  //}
  //}
  return 0;
}


void Proc_1 (Ptr_Val_Par)
/******************/

REG Rec_Pointer Ptr_Val_Par;
    /* executed once */
{
  REG Rec_Pointer Next_Record = Ptr_Val_Par->Ptr_Comp;  
                                        /* == Ptr_Glob_Next */
  /* Local variable, initialized with Ptr_Val_Par->Ptr_Comp,    */
  /* corresponds to "rename" in Ada, "with" in Pascal           */
  
  structassign (*Ptr_Val_Par->Ptr_Comp, *Ptr_Glob); 
  Ptr_Val_Par->variant.var_1.Int_Comp = 5;
  Next_Record->variant.var_1.Int_Comp 
        = Ptr_Val_Par->variant.var_1.Int_Comp;
  Next_Record->Ptr_Comp = Ptr_Val_Par->Ptr_Comp;
  Proc_3 (&Next_Record->Ptr_Comp);
    /* Ptr_Val_Par->Ptr_Comp->Ptr_Comp 
                        == Ptr_Glob->Ptr_Comp */
  if (Next_Record->Discr == Ident_1)
    /* then, executed */
  {
    Next_Record->variant.var_1.Int_Comp = 6;
    Proc_6 (Ptr_Val_Par->variant.var_1.Enum_Comp, 
           &Next_Record->variant.var_1.Enum_Comp);
    Next_Record->Ptr_Comp = Ptr_Glob->Ptr_Comp;
    Proc_7 (Next_Record->variant.var_1.Int_Comp, 10, 
           &Next_Record->variant.var_1.Int_Comp);
  }
  else /* not executed */
    structassign (*Ptr_Val_Par, *Ptr_Val_Par->Ptr_Comp);
} /* Proc_1 */


void Proc_2 (Int_Par_Ref)
/******************/
    /* executed once */
    /* *Int_Par_Ref == 1, becomes 4 */

One_Fifty   *Int_Par_Ref;
{
  One_Fifty  Int_Loc;  
  Enumeration   Enum_Loc;

  Int_Loc = *Int_Par_Ref + 10;
  do /* executed once */
    if (Ch_1_Glob == 'A')
      /* then, executed */
    {
      Int_Loc -= 1;
      *Int_Par_Ref = Int_Loc - Int_Glob;
      Enum_Loc = Ident_1;
    } /* if */
  while (Enum_Loc != Ident_1); /* true */
} /* Proc_2 */


void Proc_3 (Ptr_Ref_Par)
/******************/
    /* executed once */
    /* Ptr_Ref_Par becomes Ptr_Glob */

Rec_Pointer *Ptr_Ref_Par;

{
  if (Ptr_Glob != Null)
    /* then, executed */
    *Ptr_Ref_Par = Ptr_Glob->Ptr_Comp;
  Proc_7 (10, Int_Glob, &Ptr_Glob->variant.var_1.Int_Comp);
} /* Proc_3 */


void Proc_4 (void) /* without parameters */
/*******/
    /* executed once */
{
  Boolean Bool_Loc;

  Bool_Loc = Ch_1_Glob == 'A';
  Bool_Glob = Bool_Loc | Bool_Glob;
  Ch_2_Glob = 'B';
} /* Proc_4 */


void Proc_5 (void) /* without parameters */
/*******/
    /* executed once */
{
  Ch_1_Glob = 'A';
  Bool_Glob = false;
} /* Proc_5 */


        /* Procedure for the assignment of structures,          */
        /* if the C compiler doesn't support this feature       */
#ifdef  NOSTRUCTASSIGN
memcpy (d, s, l)
register char   *d;
register char   *s;
register int    l;
{
        while (l--) *d++ = *s++;
}
#endif


/* Compare S1 and S2, returning less than, equal to or
   greater than zero if S1 is lexicographically less than,
   equal to or greater than S2. [from glibc] */
int strcmp(const char *p1, const char *p2)
{
  const unsigned char *s1 = (const unsigned char *) p1;
  const unsigned char *s2 = (const unsigned char *) p2;
  unsigned char c1, c2;
  do
    {
      c1 = (unsigned char) *s1++;
      c2 = (unsigned char) *s2++;
      if (c1 == '\0')
        return c1 - c2;
    }
  while (c1 == c2);
  return c1 - c2;
}
