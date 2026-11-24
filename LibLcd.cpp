/*!
 * \file 	LibLcd.cpp
 * \brief 	Le fichier source de la classe LibLcd
 * \author  LaboCesson
 * \version 1.0
 * \date    Mai 2026
 */

#include "LibLcd.h"
#include "Fonts/FreeSerif9pt7b.h"



/////////////////////////////////////////////////////////////
//
//
//
/////////////////////////////////////////////////////////////

LibLcdDriver::LibLcdDriver( t_lcdType lcdType, unsigned short width, unsigned short height ) {

  m_lcdType = lcdType;
  switch(m_lcdType) {
    case LIBLCD_1306: mp_lcd._1306 = new Adafruit_SSD1306(width,height,&Wire, -1); break;
    case LIBLCD_1309 :mp_lcd._1309 = new DIYables_OLED_SSD1309(width,height,&Wire, -1); break;
  }
  m_address = 0x3C;
  if((m_lcdType == LIBLCD_1306)&&(height==64)) m_address = 0x3D;
}


bool LibLcdDriver::begin() {
  Serial.print(F("LCD->"));
  switch(m_lcdType) {
    case LIBLCD_1306 :
      if(mp_lcd._1306->begin(SSD1306_SWITCHCAPVCC, m_address)) return true;
      Serial.println(F("SSD1306 allocation failed"));
      break;
    case LIBLCD_1309 :
      if(mp_lcd._1309->begin(SSD1309_SWITCHCAPVCC, m_address)) return true;
      Serial.println(F("SSD1309 allocation failed"));
      break;
    default :
      Serial.println(F("Unknown SSD"));
      break;
  }
  return false;
}


void LibLcdDriver::clearDisplay(){
  switch(m_lcdType) {
    case LIBLCD_1306: mp_lcd._1306->clearDisplay(); break;
    case LIBLCD_1309: mp_lcd._1309->clearDisplay(); break;
  }
}


void LibLcdDriver::display() {
  switch(m_lcdType) {
    case LIBLCD_1306: mp_lcd._1306->display(); break;
    case LIBLCD_1309: mp_lcd._1309->display(); break;
  }
}


void LibLcdDriver::setTextColor(unsigned short color) {
  switch(m_lcdType) {
    case LIBLCD_1306: mp_lcd._1306->setTextColor(color); break;
    case LIBLCD_1309: mp_lcd._1309->setTextColor(color); break;
  }
}

void LibLcdDriver::setTextSize(unsigned char size) {
  switch(m_lcdType) {
    case LIBLCD_1306: mp_lcd._1306->setTextSize(size); break;
    case LIBLCD_1309: mp_lcd._1309->setTextSize(size); break;
  }
}

void LibLcdDriver::setFont(const GFXfont *f) {
  switch(m_lcdType) {
    case LIBLCD_1306: mp_lcd._1306->setFont(f); break;
    case LIBLCD_1309: mp_lcd._1309->setFont(f); break;
  }
}

void LibLcdDriver::setCursor(unsigned char x, unsigned char y) {
  switch(m_lcdType) {
    case LIBLCD_1306: mp_lcd._1306->setCursor(x,y); break;
    case LIBLCD_1309: mp_lcd._1309->setCursor(x,y); break;
  }
}

unsigned char * LibLcdDriver::getBuffer() {
  switch(m_lcdType) {
    case LIBLCD_1306: return(mp_lcd._1306->getBuffer());
    case LIBLCD_1309: return(mp_lcd._1309->getBuffer());
  }
}

void LibLcdDriver::write(char car) {
  switch(m_lcdType) {
    case LIBLCD_1306: mp_lcd._1306->write(car); break;
    case LIBLCD_1309: mp_lcd._1309->write(car); break;
  }
}

void LibLcdDriver::fillRect(unsigned char x, unsigned char y, 
                            unsigned char size_x, unsigned char size_y,
                            unsigned short color) {
  switch(m_lcdType) {
    case LIBLCD_1306: mp_lcd._1306->fillRect(x,y,size_x,size_y,color); break;
    case LIBLCD_1309: mp_lcd._1309->fillRect(x,y,size_x,size_y,color); break;
  }
}


/////////////////////////////////////////////////////////////
//
//
//
/////////////////////////////////////////////////////////////

LibLcdMonochrome::LibLcdMonochrome( t_lcdType lcdType, t_lcdSize lcdSize) {
  m_lcdType = lcdType;
  m_lcdSize = lcdSize;

  switch(m_lcdSize) {
    case LIBLCD_32_128 : m_height=32; m_width=128; break;
    case LIBLCD_64_128 : m_height=64; m_width=128; break;
  }

  mp_lcd = new LibLcdDriver( lcdType, m_width, m_height ); 
}


bool LibLcdMonochrome::begin( t_lcdMode lcdMode ) {
  Serial.print("LCD");
  switch(m_lcdType) {
    case LIBLCD_1306 : Serial.print(" 1306"); break;
    case LIBLCD_1309 : Serial.print(" 1309"); break;
  }

  switch(m_lcdSize) {
    case LIBLCD_32_128 : Serial.print(" 32x128 : "); break;
    case LIBLCD_64_128 : Serial.print(" 64x128 : "); break;
  }

  if(!mp_lcd->begin()) return false;
  Serial.println(F("OK"));

  mp_lcd->display();
  setLcdMode(lcdMode);
  m_begin = true;
  return true;
}


void LibLcdMonochrome::setLcdMode(t_lcdMode lcdMode) {
  m_lcdMode = lcdMode;

  switch(m_lcdMode) {
    case LIBLCD_MODE_BASIC :
      setFont(LIBLCD_FONT_BASIC);
      m_fontSizeX=6;
		  m_fontSizeY=8;
      setCursorText(1,1);
      setTextSize(1);
      mp_lcd->setTextColor(SSD1306_WHITE);
      break;
  }
}


void LibLcdMonochrome::clearDisplay() {
  mp_lcd->clearDisplay();
  setCursorText(1,1);
  mp_lcd->display();
}


void LibLcdMonochrome::clearTextLine(unsigned char ligne) {
  if( ligne ==  0 ) return;
  if( ligne > getMaxLineText() ) return;

  unsigned char * p_buf = mp_lcd->getBuffer();
  unsigned short begin = (ligne-1) * m_textSize * m_width;
  unsigned short size = m_width * m_textSize;

  begin = min((unsigned short)begin,(unsigned short)((m_width*m_height)/8));
  size  = min((unsigned short)size, (unsigned short)(((m_width*m_height)/8)-begin));

  memset(&p_buf[begin], 0, size);
  mp_lcd->display();
}

void LibLcdMonochrome::clearChar(int nbChar) {
  for(int i = 0; i<nbChar ;i++) {
    if( getColumnText() > getMaxColumnText() ) break;
    mp_lcd->fillRect(m_curX,m_curY, m_textSize*m_fontSizeX, m_textSize*m_fontSizeY, 0);
    m_curX += m_textSize*m_fontSizeX;
  }
  mp_lcd->display();
}


bool LibLcdMonochrome::writeChar(char car) {
  if( getColumnText() > getMaxColumnText() ) return false;
  mp_lcd->setCursor(m_curX,m_curY);
  mp_lcd->write(car);
  m_curX += m_textSize*m_fontSizeX;
  return true;
}


void LibLcdMonochrome::print(char * text, bool cr, int scroll) {
  unsigned short len = strlen(text);

  for(int i=0; i<len; i++) {
    if( writeChar(text[i]) == false ) {
      i--;
      if( cr == false ) break;
      else {
        newLine();    
        mp_lcd->display();
        if(getLineText() > getMaxLineText()) {
          if( scroll == 0 ) break;
          delay(scroll);
          scrollUpText();
        }
      }
    }
  }
  mp_lcd->display();
}


void LibLcdMonochrome::print(int val, bool cr, int scroll) {
  this->print((char *)(String(val).c_str()), cr, scroll);
}


void LibLcdMonochrome::println(char * text, bool cr, int scroll) {
  if(getLineText() > getMaxLineText()) {
    scrollUpText();
  }
  print(text,cr,scroll);
  newLine();    
}


void LibLcdMonochrome::println(int val, bool cr, int scroll) {
  this->println((char *)(String(val).c_str()), cr, scroll);
}


void LibLcdMonochrome::newLine() {
  m_curX  = 0;
	m_curY += (m_textSize*m_fontSizeY);
}


void LibLcdMonochrome::setTextSize(unsigned char size) {
  if( (size!=1) && (size!=2) && (size!=4) ) return;
  m_textSize = size;
  mp_lcd->setTextSize(m_textSize);
}


void LibLcdMonochrome::setCursorText(unsigned short ligne, unsigned short colonne) {
  colonne = minMaxCursor( colonne, 1, getMaxColumnText()); 
  ligne   = minMaxCursor( ligne  , 1, getMaxLineText()); 
  m_curX = m_textSize*m_fontSizeX*(colonne-1);
  m_curY = (m_textSize*m_fontSizeY*(ligne-1))+(m_baseline*m_textSize);
}


void LibLcdMonochrome::setFont(t_font font) {
  m_font = font;
  switch(m_font) {
    default :
    case LIBLCD_FONT_BASIC : mp_lcd->setFont(NULL);            m_baseline= 0; m_fontSizeX= 6; m_fontSizeY=8 ; break;
    case LIBLCD_FONT_SERIF : mp_lcd->setFont(&FreeSerif9pt7b); m_baseline=14; m_fontSizeX=14; m_fontSizeY=14; break;
  }
}


void LibLcdMonochrome::scrollUpText() {
  unsigned char *  p_buf = mp_lcd->getBuffer();
  unsigned char lastLine = getMaxLineText();

  memcpy(&p_buf[0],&p_buf[m_width*m_textSize],((m_height-(m_textSize*m_fontSizeY))/m_fontSizeY)*m_width);
  clearTextLine(lastLine);
  setCursorText(lastLine,1);
  mp_lcd->display();
}


unsigned short LibLcdMonochrome::minMaxCursor( unsigned short value, unsigned short min, unsigned short max) {
  if( value < min)  return min;
  if( value > max)  return max;
  return value;
}


