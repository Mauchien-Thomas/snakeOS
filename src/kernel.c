#include "kernel.h"
#include <stddef.h>
#include <stdint.h>

/* adresse mémoire VGA textmode x86 */
volatile uint16_t *vga_buffer = (uint16_t *)0xb8000;

/* par défaut VGA TEXTMODE 80*25 */
const int VGA_COLS = 80;
const int VGA_ROWS = 25;

/* affiche du texte en haut a gauche de l'écran (column = 0, row = 0) */
int term_col = 0;
int term_row = 0;
uint8_t term_color = 0x0F; // fond noir, couleur blanche texte

void clear_screen()
{
	/* vide les affichage bios (boot from floppy....)*/
	for (int col = 0; col < VGA_COLS; col++)
	{
		for (int row = 0; row < VGA_ROWS; row++)
		{
			const size_t index = (VGA_COLS * row) + col;
			vga_buffer[index] = ((uint16_t)term_color << 8) | ' '; // caractere espace + couleur blanche
		}
	}
}

/* fonction qui affiche un seul caractere a l'écran */
void term_putc(char c)
{
	switch (c)
	{
	case '\n': /* retour a la ligne */
	{
		term_col = 0;
		term_row++;
		break;
	}

	default: // cas ppas défaut affiche le caractere et incrémente la colone
	{
		const size_t index = (VGA_COLS * term_row) + term_col;
		vga_buffer[index] = ((uint16_t)term_color << 8) | c;
		term_col++;
		break;
	}
	}

	/* si l'on dépasse la dernière colonne, réinitialise la colonne et la ligne a 0 afin de revenir en hauut de l'écran */
	if (term_col >= VGA_COLS)
	{
		term_col = 0;
		term_row++;
	}

	/* si l'on dépasse la dernière ligne, réinitialise la colonne et la ligne a 0 afin de revenir en hauut de l'écran */
	if (term_row >= VGA_ROWS)
	{
		term_col = 0;
		term_row = 0;
	}
}

/* fonction qui affiche une chaine de caractere a l'écran */
void term_print(const char *str)
{
	for (size_t i = 0; str[i] != '\0'; i++) // place les caracteres jusquua \0
		term_putc(str[i]);
}

void kernel_main()
{
	clear_screen();
	term_print("Hello, World!\n");
	term_print("Welcome to the kernel.\n");

	while (1)
	{
	}
}
