/*!
 * \file 	LibJumper.cpp
 * \brief 	Le fichier source de la classe LibJumper
 * \author  LaboCesson
 * \version 2.0
 * \date    Octobre 2025
 */

#include "LibJumper.h"


LibJumper::LibJumper(unsigned char pinJumperTeam, unsigned char * jumpersPinList, unsigned char   nbPinInTab ) {

  m_nbJumpersTeam = 1;
  m_jumpersTeam[0] = pinJumperTeam;
  pinMode(m_jumpersTeam[0], INPUT_PULLUP);

  m_nbJumpersNo = nbPinInTab;
  if (m_nbJumpersNo > MAX_NB_JUMPERS) m_nbJumpersNo = MAX_NB_JUMPERS; // Par sécurité
  for (unsigned char i = 0; i < m_nbJumpersNo; i++) {
    m_jumpersNo[i] = jumpersPinList[i];
    pinMode(m_jumpersNo[i],  INPUT_PULLUP);
  }
}


LibJumper::LibJumper(unsigned char* jumpersPinTeamList, unsigned char nbPinTeamTab, unsigned char* jumpersPinNoList, unsigned char  nbPinNoInTab) {
  unsigned char i;

  m_nbJumpersTeam = nbPinTeamTab;
  if (m_nbJumpersTeam > MAX_NB_JUMPERS) m_nbJumpersTeam = MAX_NB_JUMPERS; // Par sécurité
  for (i = 0; i < m_nbJumpersTeam; i++) {
    m_jumpersTeam[i] = jumpersPinTeamList[i];
    pinMode(m_jumpersTeam[i], INPUT_PULLUP);
  }


  m_nbJumpersNo = nbPinNoInTab;
  if (m_nbJumpersNo > MAX_NB_JUMPERS) m_nbJumpersNo = MAX_NB_JUMPERS; // Par sécurité
  for (i = 0; i < m_nbJumpersNo; i++) {
    m_jumpersNo[i] = jumpersPinNoList[i];
    pinMode(m_jumpersNo[i], INPUT_PULLUP);
  }
}


t_pamiTeam LibJumper::getTeam(void) {
  return (t_pamiTeam)getTeamNb();
}


unsigned char LibJumper::getTeamNb(void) {
  unsigned char value = 0;

  for (unsigned char i = 0; i < m_nbJumpersTeam; i++) {
    value <<= 1;
    if (digitalRead(m_jumpersTeam[i]) == LOW) value |= 1;
  }
  return value;
}


unsigned char LibJumper::getPami(void) {
  unsigned char value = 0;

  for (unsigned char i = 0; i < m_nbJumpersNo; i++) {
    value <<= 1;
    if (digitalRead(m_jumpersNo[i]) == LOW) value |= 1;
  }
  return value;
}


void LibJumper::displayPamiRef(void) {
  Serial.print("PAMI Team = ");
  switch (getTeamNb()) {
    case 0: Serial.println('A'); break;
    case 1: Serial.println('B'); break;
    case 2: Serial.println('C'); break;
    case 3: Serial.println('D'); break;
    default : Serial.println('?');
  }

  Serial.print("PAMI No = ");
  Serial.println(getPami());
}
