#include <termios.h>
#include <stdio.h>
#include <unistd.h>
#include "termios_printer.h"

void print_iflag(struct termios t){
  printf("C_IFLAG: %d\n", t.c_iflag);
    if(t.c_iflag & IGNBRK)  printf("\tIGNBRK\n");
    if(t.c_iflag & BRKINT)  printf("\tBRKINT\n");
    if(t.c_iflag & IGNPAR)  printf("\tIGNPAR\n");
    if(t.c_iflag & PARMRK)  printf("\tPARMRK\n");
    if(t.c_iflag & INPCK)   printf("\tINPCK\n");
    if(t.c_iflag & ISTRIP)  printf("\tISTRIP\n");
    if(t.c_iflag & INLCR)   printf("\tINLCR\n");
    if(t.c_iflag & IGNCR)   printf("\tIGNCR\n");
    if(t.c_iflag & ICRNL)   printf("\tICRNL\n");
#ifdef IUCLC
    if(t.c_iflag & IUCLC)   printf("\tIUCLC\n");
#endif
    if(t.c_iflag & IXON)    printf("\tIXON\n");
    if(t.c_iflag & IXANY)   printf("\tIXANY\n");
    if(t.c_iflag & IXOFF)   printf("\tIXOFF\n");
#ifdef IMAXBEL
    if(t.c_iflag & IMAXBEL) printf("\tIMAXBEL\n");
#endif
#ifdef IUTF8
    if(t.c_iflag & IUTF8)   printf("\tIUTF8\n");
#endif
}

void print_oflag(struct termios t){
  printf("C_OFLAG: %d\n", t.c_oflag);
    if(t.c_oflag & OPOST)  printf("\tOPOST\n");
#ifdef OLCUC
    if(t.c_oflag & OLCUC)  printf("\tOLCUC\n");
#endif
#ifdef ONLCR
    if(t.c_oflag & ONLCR)  printf("\tONLCR\n");
#endif
#ifdef OCRNL
    if(t.c_oflag & OCRNL)  printf("\tOCRNL\n");
#endif
#ifdef ONOCR
    if(t.c_oflag & ONOCR)  printf("\tONOCR\n");
#endif
#ifdef ONLRET
    if(t.c_oflag & ONLRET) printf("\tONLRET\n");
#endif
#ifdef OFILL
    if(t.c_oflag & OFILL)  printf("\tOFILL\n");
#endif
#ifdef OFDEL
    if(t.c_oflag & OFDEL)  printf("\tOFDEL\n");
#endif

    /* Delay masks (each group requires special decoding) */
#ifdef NLDLY
    switch(t.c_oflag & NLDLY){
        case NL0: printf("(NL0)\n"); break;
        case NL1: printf("(NL1)\n"); break;
    }
#endif

#ifdef CRDLY
    switch(t.c_oflag & CRDLY){
        case CR0: printf("(CR0)\n"); break;
        case CR1: printf("(CR1)\n"); break;
        case CR2: printf("(CR2)\n"); break;
        case CR3: printf("(CR3)\n"); break;
    }
#endif

#ifdef TABDLY
    switch(t.c_oflag & TABDLY){
        case TAB0: printf("(TAB0)\n"); break;
        case TAB1: printf("(TAB1)\n"); break;
        case TAB2: printf("(TAB2)\n"); break;
        case TAB3: printf("(TAB3 / XTABS)\n"); break;
    }
#endif

#ifdef BSDLY
    switch(t.c_oflag & BSDLY){
        case BS0: printf("(BS0)\n"); break;
        case BS1: printf("(BS1)\n"); break;
    }
#endif

#ifdef VTDLY
    switch(t.c_oflag & VTDLY){
        case VT0: printf("(VT0)\n"); break;
        case VT1: printf("(VT1)\n"); break;
    }
#endif

#ifdef FFDLY
    switch(t.c_oflag & FFDLY){
        case FF0: printf("(FF0)\n"); break;
        case FF1: printf("(FF1)\n"); break;
    }
#endif
}

void print_cflag(struct termios t){
    printf("C_CFLAG: %d\n", t.c_cflag);

#ifdef CBAUD
    if(t.c_cflag & CBAUD)  printf("\tCBAUD (baud mask)\n");
#endif
#ifdef CBAUDEX
    if(t.c_cflag & CBAUDEX) printf("\tCBAUDEX (extra baud bit)\n");
#endif

    /* Character size (mask) */
#ifdef CSIZE
    printf("\tCSIZE ");
    switch(t.c_cflag & CSIZE){
        case CS5: printf("(CS5)\n"); break;
        case CS6: printf("(CS6)\n"); break;
        case CS7: printf("(CS7)\n"); break;
        case CS8: printf("(CS8)\n"); break;
        default:  printf("(unknown)\n"); break;
    }
#endif

    if(t.c_cflag & CSTOPB) printf("\tCSTOPB\n");
    if(t.c_cflag & CREAD)  printf("\tCREAD\n");
    if(t.c_cflag & PARENB) printf("\tPARENB\n");
    if(t.c_cflag & PARODD) printf("\tPARODD\n");
    if(t.c_cflag & HUPCL)  printf("\tHUPCL\n");
    if(t.c_cflag & CLOCAL) printf("\tCLOCAL\n");

#ifdef LOBLK
    if(t.c_cflag & LOBLK)  printf("\tLOBLK\n");
#endif

#ifdef CIBAUD
    if(t.c_cflag & CIBAUD) printf("\tCIBAUD (input baud mask)\n");
#endif

#ifdef CMSPAR
    if(t.c_cflag & CMSPAR) printf("\tCMSPAR (mark/space parity)\n");
#endif

#ifdef CRTSCTS
    if(t.c_cflag & CRTSCTS) printf("\tCRTSCTS (RTS/CTS flow control)\n");
#endif
}

void print_lflag(struct termios t){
    printf("C_LFLAG: %d\n", t.c_lflag);

    if(t.c_lflag & ISIG)    printf("\tISIG\n");
    if(t.c_lflag & ICANON)  printf("\tICANON\n");
#ifdef XCASE
    if(t.c_lflag & XCASE)   printf("\tXCASE\n");
#endif
    if(t.c_lflag & ECHO)    printf("\tECHO\n");
    if(t.c_lflag & ECHOE)   printf("\tECHOE\n");
    if(t.c_lflag & ECHOK)   printf("\tECHOK\n");
    if(t.c_lflag & ECHONL)  printf("\tECHONL\n");
#ifdef ECHOCTL
    if(t.c_lflag & ECHOCTL) printf("\tECHOCTL\n");
#endif
#ifdef ECHOPRT
    if(t.c_lflag & ECHOPRT) printf("\tECHOPRT\n");
#endif
#ifdef ECHOKE
    if(t.c_lflag & ECHOKE)  printf("\tECHOKE\n");
#endif
#ifdef DEFECHO
    if(t.c_lflag & DEFECHO) printf("\tDEFECHO\n");
#endif
#ifdef FLUSHO
    if(t.c_lflag & FLUSHO)  printf("\tFLUSHO\n");
#endif
    if(t.c_lflag & NOFLSH)  printf("\tNOFLSH\n");
    if(t.c_lflag & TOSTOP)  printf("\tTOSTOP\n");
#ifdef PENDIN
    if(t.c_lflag & PENDIN)  printf("\tPENDIN\n");
#endif
    if(t.c_lflag & IEXTEN)  printf("\tIEXTEN\n");
}

void print_cc(struct termios t){
    printf("Special control characters (c_cc):\n"); 

#ifdef VINTR
    printf("\tVINTR: %d\n", t.c_cc[VINTR]);
#endif
#ifdef VQUIT
    printf("\tVQUIT: %d\n", t.c_cc[VQUIT]);
#endif
#ifdef VERASE
    printf("\tVERASE: %d\n", t.c_cc[VERASE]);
#endif
#ifdef VKILL
    printf("\tVKILL: %d\n", t.c_cc[VKILL]);
#endif
#ifdef VEOF
    printf("\tVEOF: %d\n", t.c_cc[VEOF]);
#endif
#ifdef VEOL
    printf("\tVEOL: %d\n", t.c_cc[VEOL]);
#endif
#ifdef VEOL2
    printf("\tVEOL2: %d\n", t.c_cc[VEOL2]);
#endif
#ifdef VSTART
    printf("\tVSTART: %d\n", t.c_cc[VSTART]);
#endif
#ifdef VSTOP
    printf("\tVSTOP: %d\n", t.c_cc[VSTOP]);
#endif
#ifdef VSUSP
    printf("\tVSUSP: %d\n", t.c_cc[VSUSP]);
#endif
#ifdef VREPRINT
    printf("\tVREPRINT: %d\n", t.c_cc[VREPRINT]);
#endif
#ifdef VWERASE
    printf("\tVWERASE: %d\n", t.c_cc[VWERASE]);
#endif
#ifdef VLNEXT
    printf("\tVLNEXT: %d\n", t.c_cc[VLNEXT]);
#endif
#ifdef VMIN
    printf("\tVMIN: %d\n", t.c_cc[VMIN]);
#endif
#ifdef VTIME
    printf("\tVTIME: %d\n", t.c_cc[VTIME]);
#endif
#ifdef VDISCARD
    printf("\tVDISCARD: %d\n", t.c_cc[VDISCARD]);
#endif
#ifdef VSTATUS
    printf("\tVSTATUS: %d\n", t.c_cc[VSTATUS]);
#endif
#ifdef VSWTCH
    printf("\tVSWTCH: %d\n", t.c_cc[VSWTCH]);
#endif
#ifdef VDSUSP
    printf("\tVDSUSP: %d\n", t.c_cc[VDSUSP]);
#endif
}

void print_baud_rates(struct termios t){
  printf("Input Baud: %d\n", cfgetispeed(&t));
  printf("Output Baud: %d\n", cfgetospeed(&t));
}

void print_termios_config(struct termios t){
  printf("TERMIOS CONFIG:\n" ); 
  print_cc(t);
  print_iflag(t);
  print_oflag(t);
  print_cflag(t);
  print_lflag(t);

  printf("\n\tBAUDE RATES\n");
  print_baud_rates(t);

}
