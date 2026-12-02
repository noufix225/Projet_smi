#include "affichage.h"
#include "uart.h"
#include "lcd_driver.h"

#define LARGEUR_ECRAN 240
#define HAUTEUR_ECRAN 320

static uint16_t couleur_texte = 0xFFFF;
static uint16_t couleur_fond  = 0x0000;
static uint16_t curseur_x = 0, curseur_y = 0;
static char    cmd[8];
static uint8_t cmd_n = 0;

static int hex(char c)
{
	if (c >= '0' && c <= '9') return c - '0';
	if (c >= 'A' && c <= 'F') return c - 'A' + 10;
	if (c >= 'a' && c <= 'f') return c - 'a' + 10;
	return -1;
}

static uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b)
{
	return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
}

static void nouvelle_ligne(void)
{
	curseur_x = 0;
	curseur_y += CHAR_HEIGHT_16;
	if (curseur_y + CHAR_HEIGHT_16 > HAUTEUR_ECRAN) curseur_y = 0;
}

static void afficher_char(char c)
{
	if (c == '\n') { curseur_y += CHAR_HEIGHT_16;
	                 if (curseur_y + CHAR_HEIGHT_16 > HAUTEUR_ECRAN) curseur_y = 0;
	                 return; }
	if (c == '\r') { curseur_x = 0; return; }
	if (c < 32 || c > 126) return;

	if (curseur_x + CHAR_WIDTH_16 > LARGEUR_ECRAN) nouvelle_ligne();
	LCD_WriteChar(c, couleur_fond, couleur_texte, curseur_x, curseur_y);
	curseur_x += CHAR_WIDTH_16;
}

static void effacer_ecran(void)
{
	LCD_CopyColorToFrameBuffer(couleur_fond);
	LCD_TransmitFrameBuffer();
	curseur_x = 0;
	curseur_y = 0;
}

static void appliquer_commande(void)
{
	uint8_t r = (hex(cmd[2]) << 4) | hex(cmd[3]);
	uint8_t g = (hex(cmd[4]) << 4) | hex(cmd[5]);
	uint8_t b = (hex(cmd[6]) << 4) | hex(cmd[7]);
	uint16_t c = rgb565(r, g, b);

	if (cmd[0] == 'S') couleur_texte = c;
	else { couleur_fond = c; effacer_ecran(); }
}

static void traiter_octet(char c)
{
	if (cmd_n == 0) {
		if (c == 'S' || c == 'B') { cmd[cmd_n++] = c; return; }
		afficher_char(c);
		return;
	}

	int ok = (cmd_n == 1) ? (c == 'C') : (hex(c) >= 0);
	if (ok) {
		cmd[cmd_n++] = c;
		if (cmd_n == 8) { appliquer_commande(); cmd_n = 0; }
		return;
	}


	for (uint8_t i = 0; i < cmd_n; i++) afficher_char(cmd[i]);
	cmd_n = 0;
	traiter_octet(c);
}

void Affichage_Init(void)
{
	effacer_ecran();
}

void Affichage_Traiter(void)
{
	uint8_t c;
	while (UART5_Rx(&c)) traiter_octet((char)c);
}
