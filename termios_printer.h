#ifndef TERMIOS_PRINTER_H
#define TERMIOS_PRINTER_H

#include <termios.h>

void print_iflag(struct termios t);
void print_oflag(struct termios t);
void print_cflag(struct termios t);
void print_lflag(struct termios t);
void print_cc(struct termios t);
void print_baud_rates(struct termios t);
void print_termios_config(struct termios t);

#endif /* !TERMIOS_PRINTER_H */
