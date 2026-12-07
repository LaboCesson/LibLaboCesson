/*!
 * \file 	LibIo.h
 * \brief 	Le fichier de définition de la classe LibJumperet LibLed
 * \author  LaboCesson
 * \version 3.0
 * \date    Décembre 2026
 */

#ifndef _LIB_IO_H_
#define _LIB_IO_H_

#include "arduino.h"

#define MAX_NB_JUMPERS 8
#define MAX_NB_LEDS    8

/// \deprecated
typedef enum {
      PAMI_TEAM_A = 0, ///< Jumper non positionné  :.. ....
      PAMI_TEAM_B = 1, ///< Jumper positionne      |.. ....
      PAMI_TEAM_C = 2, ///< Jumper positionne      ... .|..
      PAMI_TEAM_D = 3  ///< Jumper positionne      ... .|..
} t_pamiTeam;



/// \class LibJumper
/// \brief Gestion des Jumpers d'un PAMI
class LibJumper
{
  public:
    LibJumper(
	  unsigned char  pinJumperTeam,  ///< Le numéro de la pin connectée au Jumper Team
      unsigned char* jumpersPinList, ///< Pointeur vers la liste de pin de type Number
      unsigned char  nbPinInTab      ///< Nombre de pins dans la liste
    );

    LibJumper(
      unsigned char* jumpersPinTeamList, ///< Pointeur vers la liste de pin de type Team
      unsigned char  nbPinTeamTab,       ///< Nombre de pins dans la liste
      unsigned char* jumpersPinNoList,   ///< Pointeur vers la liste de pin de type Number
      unsigned char  nbPinNoInTab        ///< Nombre de pins dans la liste
    );

    /// \details Retourne le numéro de l'équipe auquel appartient le PAMI
	/// - \ref PAMI_TEAM_A pour l'équipe A
    /// - \ref PAMI_TEAM_B pour l'équipe B
    /// - \ref PAMI_TEAM_C pour l'équipe C
    /// - \ref PAMI_TEAM_D pour l'équipe D
    /// \deprecated
    t_pamiTeam getTeam(void);

    /// \details Retourne le numéro de l'équipe auquel appartient le PAMI (0-4)
    unsigned char getTeamNb(void);
    
	/// \details Retourne le numéro du PAMI  (1-\ref MAX_NB_JUMPERS)
     unsigned char getPami(void);

     /// \details Affiche les références du PAMI
     void displayPamiRef(void);


  private:
    unsigned char m_pinJumperTeam;

    unsigned char m_nbJumpersTeam;
    unsigned char m_jumpersTeam[MAX_NB_JUMPERS];
    unsigned char m_nbJumpersNo;
    unsigned char m_jumpersNo[MAX_NB_JUMPERS];

  protected:
};



/// \class LibLed
/// \brief Gestion des LEDs d'un PAMI
class LibLed
{
  public:
    LibLed(
      unsigned char* ledsPinList, ///< Pointeur vers la liste des pins associées aux Leds
      unsigned char  nbPinInTab   ///< Nombre de pins dans la liste
    );

    /// \details Allume une LED
    void setLedOn(
      unsigned char indexLed ///< Index de la LED (1-\ref MAX_NB_LEDS)
    );

    /// \details Eteint une LED
    void setLedOff(
      unsigned char indexLed ///< Index de la LED (1-\ref MAX_NB_LEDS)
    );

    /// \details Retourne le nombre de Leds (0-\ref MAX_NB_LEDS)
    unsigned char resetLed(void) { return m_nbLeds; }

  private:
    /// \details Retourne le nombre de Leds (0-\ref MAX_NB_LEDS)
    void setLed(
      unsigned char indexLed, ///< Index de la LED (1-\ref MAX_NB_LEDS)
      bool          ledStatus ///< Nouvel état de la pin associée à la LED
    );

    unsigned char m_nbLeds;
    unsigned char m_pinLeds[MAX_NB_LEDS];
};

#endif