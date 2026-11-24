#include "LibLcd.h"

#define LIBLCD_1306_32_128
// #define LIBLCD_1306_64_128
// #define LIBLCD_1309_64_128

#ifdef LIBLCD_1306_32_128
LibLcdMonochrome lcd(LIBLCD_1306,LIBLCD_32_128);
#endif

#ifdef LIBLCD_1306_64_128
LibLcdMonochrome lcd(LIBLCD_1306,LIBLCD_64_128);
#endif

#ifdef LIBLCD_1309_64_128
LibLcdMonochrome lcd(LIBLCD_1309,LIBLCD_64_128);
#endif


void setup(void){
  Serial.begin(115200);
  delay(4000);
  Serial.println("Test de la librairie LibLcd");

  lcd.begin(LIBLCD_MODE_BASIC);
  lcd.setTextSize(1);
  lcd.clearDisplay();

  lcd.println("12345678A12345678B12345678C12345678D12345678E12345678F12345678G",true);
  delay(2000);
  lcd.println("Ceci");
  lcd.println("est");
  lcd.println("un");
  lcd.println("test");
  lcd.println("complet12345678A12345678B123456",true,1000);

  delay(1000);

  unsigned short ligne;
  unsigned short maxligne = lcd.getMaxLineText();


  lcd.clearDisplay();
  for(ligne = 1; ligne<=maxligne; ligne++) {
    lcd.print("Ligne ");
    lcd.println((char *)(String(ligne).c_str()));
  }

  delay(2000);
  lcd.scrollUpText();
  lcd.print("Ligne ");
  lcd.println(maxligne+1);

  delay(2000);
  lcd.setCursorText(maxligne,7);
  lcd.clearChar(4);
  lcd.setCursorText(maxligne,7);
  lcd.print(maxligne);
}


void loop(void){
}

