/*!
 * \file 	LibLcd.h
 * \brief 	Le fichier de définition de la classe LibLcd
 * \author  LaboCesson
 * \version 1.0
 * \date    Mai 2026
 */

#ifndef _LIB_LCD_H_
#define _LIB_LCD_H_

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DIYables_OLED_SSD1309.h>


typedef enum {
    LIBLCD_1306 = 0, ///< Driver 1306
    LIBLCD_1309 = 1  ///< Driver 1309
} t_lcdType;

typedef enum {
    LIBLCD_32_128 = 0, ///< LCD 1306 32x128 pixels
    LIBLCD_64_128 = 1, ///< LCD 1306 64x128 pixels
} t_lcdSize;

typedef enum {
    LIBLCD_MODE_BASIC = 0, ///< Affichage basique de texte
} t_lcdMode;

typedef enum {
    LIBLCD_FONT_BASIC = 0, ///< Caractère basique 5x7
    LIBLCD_FONT_SERIF = 1, ///< caractère serif 9x9
} t_font;


//
// La librairie LibLcdDriver permet de s'adapter à plusieurs chip de gestion de LCD
class LibLcdDriver
{
  public:

  LibLcdDriver( t_lcdType lcdType, unsigned short width, unsigned short height );

  bool begin();
	void clearDisplay();
	void display();
	void setTextColor(unsigned short color);
	void setTextSize(unsigned char size);
	void setFont(const GFXfont *f = NULL);
	void setCursor(unsigned char x, unsigned char y);
	void write(char car);
    void fillRect(unsigned char x, unsigned char y, unsigned char size_x, unsigned char size_y, unsigned short color);

	unsigned char * getBuffer();

  private:

	t_lcdType     m_lcdType;
	unsigned char m_address;

	union {
		Adafruit_SSD1306      * _1306;
		DIYables_OLED_SSD1309 * _1309;
	} mp_lcd;
};



/// \class LibLcdMonochrome
/// \brief La librairie LibLcd permet de gérer l'affichage sur un écran LCD Monochrome
/// \details Cette librairie permet de gérer plusieurs type d'afficheur LCD monochrome
///			 en fonction de la taille \ref t_lcdSize 
///          et du type composant de contrôle du LCD \ref t_lcdType
/// \details Librairies requises :
/// \details  - **Adafruit_GFX_Library** par Adafruit
/// \details  - **Adafruit_SSD1306** par Adafruit
/// \details  - **DIYables_OLED_SSD1309**
class LibLcdMonochrome
{
  public:

  LibLcdMonochrome(
		t_lcdType lcdType, ///< Controleur LCD : \ref t_lcdType
		t_lcdSize lcdSize  ///< Taille de l'affichage : \ref t_lcdSize
	);

	/// \details Permet de valider l'utilisation du LCD
 	/// \return true si l'affichage est prêt ou false si aucun afficheur n'a été détecté
  bool begin(
		t_lcdMode lcdMode ///< Mode d'affichage mis en oeuvre
	);

	/// \details Permet de définir le mode de gestion de l'affichage
	void setLcdMode(
		t_lcdMode lcdMode ///< Mode d'affichage mis en oeuvre \ref t_lcdMode
	);

	/// \details Permet d'effacer l'ensemble du display
	void clearDisplay();

	/// \details Permet d'effacer une ligne de texte
	void clearTextLine(
		unsigned char ligne ///< Numéro de la ligne à effacer (entre 1 et maxLigne)
	);

	/// \details Permet d'effacer des caractèrespointés par le curseur
	void clearChar(
		int nbChar = 1 /// Nombre de caractère à effacer
	);

	/// \details Permet d'afficher un caractère à l'emplacement pointé par le curseur.<br>
	/// Le curseur est avancé en conséquence
	/// \return True si la caractère a été affiché et False sinon
	bool writeChar(
		char car ///< Caractère à afficher
	);

	/// \details Permet de passer à la ligne suivante
	void newLine();

	/// \details Permet d'afficher une ligne de texte à l'emplacement pointé par le curseur.<br>
	/// Suivant la valeur du paramètre 'cr', le texte est soit tronqué en fin de ligne, soit il y a passage à la ligne suivante.<br>
	/// Suivant la valeur de scroll soit le texte est soit tronqué en fin de page, soit il y a un scroll vers le haut.<br>
	/// \warning Lorsque le scroll est différent de 0, la librairie ne rend pas la main avant la fin de l'affichage dans cette version de la librairie
	void print(
		char * text,     ///< Pointeur vers le texte à afficher
		bool cr = false, ///< si false le texte est tronqué sinon il y a passage à la ligne suivante
		int  scroll = 0  ///< si 0, le texte est tronqué en fin de page, sinon il y a un délai égal a scroll entre chaque décalage vers le haut
	);

	/// \details Permet d'afficher un nombre entier à l'emplacement pointé par le curseur.<br>
	/// Suivant la valeur du paramètre 'cr', le texte est soit tronqué en fin de ligne, soit il y a passage à la ligne suivante.<br>
	/// Suivant la valeur de scroll soit le texte est soit tronqué en fin de page, soit il y a un scroll vers le haut.<br>
	/// \warning Lorsque le scroll est différent de 0, la librairie ne rend pas la main avant la fin de l'affichage dans cette version de la librairie
	void print(
		int  val,     	 ///< Valeur à afficher
		bool cr = false, ///< si false le texte est tronqué sinon il y a passage à la ligne suivante
		int  scroll = 0  ///< si 0, le texte est tronqué en fin de page, sinon il y a un délai égal a scroll entre chaque décalage vers le haut
	);

	/// \details Permet d'afficher une ligne de texte à l'emplacement pointé par le curseur
	/// et de passer au début de la ligne suivante.<br>
	/// Suivant la valeur du paramètre 'cr', le texte est soit tronqué en fin de ligne, soit il y a passage à la ligne suivante.<br>
	/// Suivant la valeur de scroll soit le texte est soit tronqué en fin de page, soit il y a un scroll vers le haut.<br>
	/// \warning Lorsque le scroll est différent de 0, la librairie ne rend pas la main avant la fin de l'affichage dans cette version de la librairie
	void println(
		char * text,     ///< Pointeur vers le texte à afficher
		bool cr = false, ///< si false le texte est tronqué sinon il y a passage à la ligne suivante
		int  scroll = 0  ///< si 0, le texte est tronqué en fin de page, sinon il y a un délai égal a scroll entre chaque décalage vers le haut
	);

	/// \details Permet d'afficher un nombre entier à l'emplacement pointé par le curseur
	/// et de passer au début de la ligne suivante.<br>
	/// Suivant la valeur du paramètre 'cr', le texte est soit tronqué en fin de ligne, soit il y a passage à la ligne suivante.<br>
	/// Suivant la valeur de scroll soit le texte est soit tronqué en fin de page, soit il y a un scroll vers le haut.<br>
	/// \warning Lorsque le scroll est différent de 0, la librairie ne rend pas la main avant la fin de l'affichage dans cette version de la librairie
	void println(
		int  val,     	 ///< Valeur à afficher
		bool cr = false, ///< si false le texte est tronqué sinon il y a passage à la ligne suivante
		int  scroll = 0  ///< si 0, le texte est tronqué en fin de page, sinon il y a un délai égal a scroll entre chaque décalage vers le haut
	);

	/// \details Permet de sélectionner la taille des caractères.
	void setTextSize(
		unsigned char size ///< Taille des caractères. Les valeurs autorisées sont 1, 2 et 4
	);

	/// \details Permet de positionner l'emplacemment du prochain caractère à écrire
	void setCursorText(
		unsigned short ligne,     ///< Numéro de la ligne où positionner le curseur (entre 1 et maxLigne)
		unsigned short colonne=1  ///< Numéro de la colonne où positionner le curseur (entre 1 et maxColonne)
	);

	/// \details Permet de slectionner une police de caractère : \ref t_lcdFont
	/// \warning Pour la police serif 9x9; le scroll n'est pas correctement géré dans cette version de la librairie
	void setFont(t_font font);

	/// \details Permet de scroller d'une ligne vers le haut le texte affiché
	void scrollUpText();

	/// \details Retourne le nombre maximum de ligne 
	unsigned short getMaxLineText()   { return m_height/(m_textSize*m_fontSizeY); }

	/// \details Retourne le nombre maximum de colonne
	unsigned short getMaxColumnText() { return m_width /(m_textSize*m_fontSizeX); }

	/// \details Retourne la ligne courante ou se trouve le curseur (1-maxLigne)
	unsigned short getLineText()   { return (m_curY/(m_textSize*m_fontSizeY))+1; }

	/// \details Retourne la colonne courante ou se trouve le curseur (1-maxcolonne)
	unsigned short getColumnText() { return (m_curX/(m_textSize*m_fontSizeX))+1; }

	/// \details Permet de valider l'affichage de message de debug
	void setDebug(
		bool debug ///< si true les messages de debug sont affichés
	) { m_debug = debug; }

  private:
    bool m_begin = false;
    bool m_debug = false;

		t_lcdType m_lcdType;
		t_lcdSize m_lcdSize;
		t_lcdMode m_lcdMode;
		t_font    m_font = LIBLCD_FONT_BASIC;

		// unsigned char m_address = 0;
		unsigned short m_height  = 0;
		unsigned short m_width   = 0;
   
		unsigned short m_curX=0;
		unsigned short m_curY=0;
		unsigned short m_baseline=0;
		unsigned char  m_textSize=1;
		unsigned char  m_fontSizeX=6;
		unsigned char  m_fontSizeY=8;

		LibLcdDriver * mp_lcd;

	unsigned short minMaxCursor( unsigned short value, unsigned short min, unsigned short max);

  protected:
};

#endif