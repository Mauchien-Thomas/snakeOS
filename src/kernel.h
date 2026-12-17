#ifndef KERNEL_H
#define KERNEL_H

void clear_screen();
void term_putc(char c);
void term_print(const char *str);
void kernel_main();

#endif
