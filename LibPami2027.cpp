/*!
 * \file 	LibPami2027.cpp
 * \brief 	Le fichier source des classes de gestion des PAMIs 2027 
 * \author  LaboCesson
 * \version 1.0
 * \date    Décembre 2026
 */

#include "LibPami2027.h"
#include "Wire.h"

 // Définition des jumpers de la carte
#define PAMI_2026_JUMPER_PIN1   1
#define PAMI_2026_JUMPER_PIN2   2
#define PAMI_2026_JUMPER_PIN3   3
#define PAMI_2026_JUMPER_PIN4   4
#define PAMI_2026_JUMPER_PIN5  34

// Définition des jumpers associant une carte à un PAMI
#define PAMI_JUMPER_TEAM_L  PAMI_2026_JUMPER_PIN1
#define PAMI_JUMPER_TEAM_H  PAMI_2026_JUMPER_PIN5
#define PAMI_JUMPER_NB_L    PAMI_2026_JUMPER_PIN2
#define PAMI_JUMPER_NB_M    PAMI_2026_JUMPER_PIN3
#define PAMI_JUMPER_NB_H    PAMI_2026_JUMPER_PIN4

unsigned char jumpersPinListNb2027[]   = { PAMI_JUMPER_NB_H,PAMI_JUMPER_NB_M,PAMI_JUMPER_NB_L };
unsigned char nbjumpersPinNb2027 = 3;

unsigned char jumpersPinListTeam2027[] = { PAMI_JUMPER_TEAM_H,PAMI_JUMPER_TEAM_L };
unsigned char nbjumpersPinTeam2027 = 2;

// Définition des pins associées aux LEDs
#define PAMI_PIN_LED_1 17
#define PAMI_PIN_LED_2 18
#define PAMI_PIN_LED_3 21

unsigned char ledsPinListNb2027[] = { PAMI_PIN_LED_1,PAMI_PIN_LED_2,PAMI_PIN_LED_3 };
unsigned char nbLedsPin2027 = 3;


// Définition des pins de controle d'un couple de moteurs
#define PAMI_MOTEURS1_IN1 5
#define PAMI_MOTEURS1_IN2 6
#define PAMI_MOTEURS1_IN3 7
#define PAMI_MOTEURS1_IN4 8

// Définition des pins de controle de deux couples de moteurs associés à des roues omnidirectionnelles
#define PAMI_MOTEUR_AVANT_IN1 PAMI_MOTEURS1_IN1
#define PAMI_MOTEUR_AVANT_IN2 PAMI_MOTEURS1_IN2
#define PAMI_MOTEUR_AVANT_IN3 PAMI_MOTEURS1_IN3
#define PAMI_MOTEUR_AVANT_IN4 PAMI_MOTEURS1_IN4

#define PAMI_MOTEUR_ARRIERE_IN1 39
#define PAMI_MOTEUR_ARRIERE_IN2 38
#define PAMI_MOTEUR_ARRIERE_IN3 37
#define PAMI_MOTEUR_ARRIERE_IN4 36

// Définition des pins associées aux GPIO
#define PAMI_PIN_GPIO_1  9
#define PAMI_PIN_GPIO_2 10
#define PAMI_PIN_GPIO_3 11
#define PAMI_PIN_GPIO_4 12
#define PAMI_PIN_GPIO_5 13
#define PAMI_PIN_GPIO_6 14

// Définition des GPIO des PAMIs (les GPIO 1 et 2 sont associés aux servomoteurs 360°, PAMI_PIN_GPIO_3 au capteur optique)
unsigned char gpioPinList2027[] = {PAMI_PIN_GPIO_4,PAMI_PIN_GPIO_5,PAMI_PIN_GPIO_6};
unsigned char nbGpioPin2027 = 3;

// Définitions associées au calcul de distance
#define PAMI_PIN_LECTEUR_OPTIQUE PAMI_PIN_GPIO_3
#define PAMI_DIAMETRE_ROUE   60 // Diametre des roues en mm
#define PAMI_NB_DETECTEURS   12 // Nombre de points de détection pour le calcul des distances
#define PAMI_LEVEL_DETECTOR LOW // Niveau géré pour le détecteur
#define PAMI_ANTIREBOND       5 // Duréee possible de rebond du détecteur en ms


// Définition des pins associées aà l'afficheur 7 segments
#define PAMI_AFF1637_DATA 15
#define PAMI_AFF1637_CLK  16

// Définition des pins associées au récepteur Radio
#define PAMI_433MHZ_PIN     40
#define PAMI_433MHZ_SPEED   2000
#define PAMI_433MHZ_PATTERN "LaboCesson"

//
// Gestion d'un PAMI
//

LibPami2027::LibPami2027() :
  afficheur(PAMI_AFF1637_CLK,PAMI_AFF1637_DATA),
  jumper(jumpersPinListTeam2027, nbjumpersPinTeam2027, jumpersPinListNb2027, nbjumpersPinNb2027),
  moteur(PAMI_PIN_GPIO_1, PAMI_PIN_GPIO_2,50,10,0),
  gpio(gpioPinList2027,nbGpioPin2027),
  led(ledsPinListNb2027, nbLedsPin2027),
  distance(PAMI_PIN_LECTEUR_OPTIQUE, 0),
  gyro(),
  radio(RADIO433MHZ_RECV, PAMI_433MHZ_SPEED, PAMI_433MHZ_PIN, PAMI_433MHZ_PATTERN),
  chrono()
{
  // LibChrono::setDisplay(dynamic_cast<LibAff1637*>(this));
  gyro.setDisplay(&afficheur);
  chrono.setDisplay(&afficheur);

}


void LibPami2027::begin(void) {
  Wire.begin();
  Wire.setClock(400000); // 400kHz I2C clock. Comment on this line if having compilation difficulties

  moteur.begin();
  moteur.moteurs(0);
  moteur.setDirection(false, true);

  distance.begin(PAMI_DIAMETRE_ROUE,PAMI_NB_DETECTEURS,PAMI_LEVEL_DETECTOR,PAMI_ANTIREBOND);

  gyro.begin();
  gyro.selectAxis(GYROSCOPE_AXIS_X);

  radio.begin(16);
}


void LibPami2027::gestion(void) {
  afficheur.gestion();
  gyro.gestion();
  chrono.gestion();
  moteur.gestion();
}

