//
// Définition du protocole de controle d'un robot bia un bus CAN
//

#ifndef _LIB_CAN_PROT_DEF_H_
#define _LIB_CAN_PROT_DEF_H_

/**
  Format général d'une commande
    1 byte : CAN_MAGIC_TAG = 0xC7
    1 bit  : 0
    7 bits : Commande
    1 byte : Longueur de la commande excluant le byte commande/longueur (n) et le Magic tag
    n bytes: Paramètres de la commande (0-5)

    commande BUS_CAN_PING_ACK :

    commande BUS_CAN_SET_PIN_DIGITAL :
      1 byte : Numéro de pin
      1 byte : Nouvel état (LOW,HIGH)

    commande BUS_CAN_GET_PIN_DIGITAL :
      1 byte : Numéro de pin

    commande BUS_CAN_SET_PIN_ANALOGIQUE :
      1 byte : Numéro de pin
      1 byte : Poids fort de la valeur analogique
      1 byte : Poids faible de la valeur analogique

    commande BUS_CAN_GET_PIN_ANALOGIQUE :
      1 byte : Numéro de pin

    commande BUS_CAN_SET_MOTEUR_1 :
    commande BUS_CAN_SET_MOTEUR_2 :
      1 byte : vitesse du moteur Gauche (-100 <-> 100, 0=stop)
      1 byte : vitesse du moteur Droit (-100 <-> 100, 0=stop)

    commande BUS_CAN_DISPLAY_STRING :
      1 bytes : Nombre de caratère à afficher (n)
      n bytes : Code ASCII des caractères à afficher

    commande BUS_CAN_GET_COLOR :
      1 bytes : Nombre de couleurs à lire

    commande BUS_CAN_SET_PWM :
      1 byte : Numéro de GPIO (0-7)
      1 byte : Angle (0-90/180)

    commande BUS_CAN_SET_RELAY :
      1 byte : Index du relai (1-8)
      1 byte : Nouvel état (LOW=ouvert HIGH=Fermé)

    commande BUS_CAN_LCD_CONTROL:
      1 byte : LCD_COMMAND (t_busCanLcdCmd)
      n byte : Paramètres

    commande BUS_CAN_LCD_DISPLAY :
      n bytes: Caractères à afficher (0-5)

  Format général d'une réponse
    1 byte : CAN_MAGIC_TAG = 0xC7
    1 bit  : 1
    7 bits : Commande reçue
    1 byte : Longueur de la réponse excluant le byte commande/longueur (n) et le Magic tag
    n bytes: Paramètres de la réponse

    réponse BUS_CAN_GET_PIN_DIGITAL :
      1 byte : Numéro de pin
      1 byte : Nouvel état (LOW,HIGH)

    réponse BUS_CAN_GET_PIN_ANALOGIQUE :
      1 byte : Numéro de pin
      1 byte : Poids fort de la valeur analogique
      1 byte : Poids faible de la valeur analogique

    réponse BUS_CAN_GET_COLOR :
      2 bits : Couleur détecteur 1
      2 bits : Couleur détecteur 2
      2 bits : Couleur détecteur 3
      2 bits : Couleur détecteur 4
        typedef t_robot_color
        ROBOT_COULEUR_INCONNUE = 0 : Aucune couleur
        ROBOT_COULEUR_JAUNE    = 1 : Couleur Jaune
        ROBOT_COULEUR_BLEU     = 2 : Couleur Bleu
        L'ordre des bits est le suivant : 11223344

    réponse BUS_CAN_GET_LCD_CONTROL :
       1 byte : Commande spécifique à un LCD (t_busCanLcdCmd)
       n byte : Paramètres

    réponse BUS_CAN_DISPLAY_LCD :
 
 */

#define CAN_MAGIC_TAG            0xC7

#define BUS_CAN_PING_ACK           0
#define BUS_CAN_SET_PIN_DIGITAL    1
#define BUS_CAN_GET_PIN_DIGITAL    2
#define BUS_CAN_SET_PIN_ANALOGIQUE 3
#define BUS_CAN_GET_PIN_ANALOGIQUE 4
#define BUS_CAN_SET_MOTEUR_1       5
#define BUS_CAN_SET_MOTEUR_2       6
#define BUS_CAN_DISPLAY_STRING     7
#define BUS_CAN_GET_COLOR          8
#define BUS_CAN_SET_GPIO_PWM       9
#define BUS_CAN_SET_RELAY          10
#define BUS_CAN_LCD_CONTROL        11
#define BUS_CAN_LCD_DISPLAY        12
#define BUS_CAN_CUSTOM_COMMAND     15

/**
  Format des commandes de controle d'un LCD
  
    Format général d'une commande
      1 byte : Commande spécifique à un LCD (t_busCanLcdCmd)

    Commande BUS_CAN_LCD_CMD_CLEAR : Efface le display

    Commande BUS_CAN_LCD_CMD_GET_MAX_LINE : Demande le nombre maximum de lignes

    Commande BUS_CAN_LCD_CMD_GET_MAX_COLUMN : Demande le nombre maximum de colonnes

    Commande BUS_CAN_LCD_CMD_GET_CUR_LINE : Demande la ligne courante du curseur

    Commande BUS_CAN_LCD_CMD_GET_CUR_COLUMN: Demande la colonne courante du curseur

    Commande BUS_CAN_LCD_CMD_SET_CURSOR: Positionne le curseur sur une ligne (1-max) et sur une colonne (1-max)
      1 byte : Numéro de ligne (1-max)
      1 byte : Numéro de colonne(1-max)

    Commande BUS_CAN_LCD_CMD_SET_TEXT_SIZE: Selectionne la taille des caractères (1-4)
      1 byte : Taille d'un caractère (1-4)


  Format des réponse de controle d'un LCD
 
    Format général d'une réponse
      1 byte : Commande spécifique à un LCD (t_busCanLcdCmd)

    Réponse BUS_CAN_LCD_CMD_GET_MAX_LINE : Retourne le nombre maximum de lignes
      1 byte : Nombre de lignes (1-n)
      Attention le nombre retourné dépend de la taille des caractères au moment de la demande

    Réponse BUS_CAN_LCD_CMD_GET_MAX_COLUMN : Retourne le nombre maximum de colonnes
      1 byte : Nombre de colonnes (1-n)
      Attention le nombre retourné dépend de la taille des caractères au moment de la demande

    Réponse BUS_CAN_LCD_CMD_GET_CUR_LINE : Retourne la ligne courante du curseur
      1 byte : Numéro de ligne (1-max)

    Réponse BUS_CAN_LCD_CMD_GET_CUR_COLUMN: Retourne la colonne courante du curseur      1 byte : BUS_CAN_LCD_CMD_GET_CUR_COLUMN
      1 byte : Numéro de colonne(1-max)

 */

typedef enum {
  BUS_CAN_LCD_CMD_CLEAR          = 0, ///< Efface le display
  BUS_CAN_LCD_CMD_GET_MAX_LINE   = 1, ///< Retourne le nombre maximum de lignes
  BUS_CAN_LCD_CMD_GET_MAX_COLUMN = 2, ///< Retourne le nombre maximum de colonnes
  BUS_CAN_LCD_CMD_GET_CUR_LINE   = 3, ///< Retourne la ligne courante ou est le curseur (1-max)
  BUS_CAN_LCD_CMD_GET_CUR_COLUMN = 4, ///< Retourne la colonne courante ou est le curseur (1-max)
  BUS_CAN_LCD_CMD_SET_CURSOR     = 5, ///< Positionne le curseur sur une ligne (1-max) et sur une colonne (1-max)
  BUS_CAN_LCD_CMD_SET_TEXT_SIZE  = 6, ///< Selectionne la taille des caractères (1-4)
} t_busCanLcdCmd;


#endif