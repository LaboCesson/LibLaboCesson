/*!
 * \file 	LibPami2027.h
 * \brief 	Le fichier de définition de la classe LibPami2027
 * \author  LaboCesson
 * \version 1.0
 * \date    Décembre 2026
 */



#ifndef _LIB_PAMI2027_H_
#define _LIB_PAMI2027_H_

#include "arduino.h"

#include "LibAff1637.h"
#include "LibIo.h"
#include "LibMoteur.h"
#include "LibMoteurOmni.h"
#include "LibGpio.h"
#include "LibGyroscope.h"
#include "Lib433Mhz.h"
#include "LibChrono.h"
#include "LibTelemetre.h"

typedef enum {
  PAMI_GPIO_1 = 0, ///< GPIO1
  PAMI_GPIO_2 = 1, ///< GPIO2
  PAMI_GPIO_3 = 2, ///< GPIO3
  PAMI_GPIO_4 = 3, ///< GPIO4
  PAMI_GPIO_5 = 4, ///< GPIO5
  PAMI_GPIO_6 = 5  ///< GPIO6
} t_pami_gpio;



/// \class LibPami2027
/// \brief Librairies de gestion des PAMI basiques de l'année 2027
/// \details Librairies requises :
/// \details    MPU6050   : **MPU6050** par ElectronicCats
/// \details    Servo     : **Esp32servo** par Kevin Harrington
/// \details    RadioHead : **RadioHead** par Mike McCauley
/// \details    TCS34725  : **Adafruit TCS34725** par Adafruit
/// \details    I2C       : **Adafruit BusIO** par Adafruit
/// \details    Wire

//#define PAMI_GPIO_CHAPEAU            PAMI_GPIO_1
//#define PAMI_DEFAULT_ANGLE_CHAPEAU   90  ///< L'angle au repos en degré du chapeau
//#define PAMI_MAX_ROTATION_CHAPEAU    45  ///< Angle maximum de rotation du chapeau


class LibPami2027
{
  public:
    LibPami2027();

    /// \details Cette fonction permet d'initialiser les différents organes du PAMI
    /// Les initialisations effectuées sont les suivantes
    /// - Les moteurs
    /// - Le servomoteur chapeau
    /// - Le gyroscope
    /// - La radio
    void begin(void);

    /// \details Cette fonction doit être appelée régulièrement pour la gestion des différents éléments d'un PAMI
    void gestion(void);

    LibAff1637   afficheur; ///< Librairie de gestion d'un afficheur
    LibJumper    jumper;    ///< Librairie de gestion des jumpers d'un PAMI
    LibLed       led;       ///< Librairie de gestion des LEDs d'un PAMI
    LibGpio      gpio;      ///< Librairie de gestion des GPIO
    LibGyroscope gyro;      ///< Librairie de gestion d'un gyroscope
    LibMoteurS   moteur;    ///< Librairie de gestion d'un couple de moteur
    LibDistance  distance;  ///< Librairie de calcul de distance
    Lib433Mhz    radio;     ///< Librairie de gestion d'un récepteur 433Mhz
    LibChrono    chrono;    ///< Librairie de gestion d'un chronometre

  private:


  protected:
};



#endif