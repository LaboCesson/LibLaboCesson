//
// Logiciel de test de PAMI
//
// Ce logiciel fait avancer un PAMI de 1 metre en ligne droite
//

#include "LibPami2027.h"

// #define DEBUG

#define PERIOD_GESTION_DIRECTION  20 // Période d'évaluation de la direction en ms
#define VITESSE_NOMINALE          50
#define CORRECTION_VITESSE_FORTE  15 // Valeur d'augmentation de la vitesse pour correction trajectoire
#define CORRECTION_VITESSE_FAIBLE 15 // Valeur d'augmentation de la vitesse pour correction trajectoire

#define DISTANCE_A_PARCOURIR 1000 // 1000 mm = 1m


LibPami2027 pami;

void setup(){
  Serial.begin(115200);
  delay(2000);
  Serial.println("Logiciel de test PAMI");
  Serial.println("Le PAMI parcoure 1 metre en ligne droite");

  pami.begin();
}


void loop(){
  static int etape = 0;
  int distance;

  pami.gestion();
  switch(etape) {
    case 0:
      delay(3000);
      pami.gyro.calibrate();
      pami.moteur.moteurs(VITESSE_NOMINALE);
      pami.distance.startDistanceDroite();
      etape = 1;
      break;
    case 1:
      gestionRun();
      distance = pami.distance.getDistance();
      // Serial.println(distance);
      if(distance >= DISTANCE_A_PARCOURIR) {
        pami.moteur.moteurs(0);
        etape = 2;
      }
      break;
    case 2:
      break;
  }
}


void gestionRun() {
  static unsigned long  nextTime = millis()+PERIOD_GESTION_DIRECTION;

  // On ne gére la direction que toutes les PERIOD_GESTION_DIRECTION ms
  if( millis() < nextTime) return;
  while( nextTime <= millis() ) nextTime += PERIOD_GESTION_DIRECTION;

  short anglePami = pami.gyro.getAngle();
  int vitesseGauche = VITESSE_NOMINALE;
  int vitesseDroite = VITESSE_NOMINALE;

  if( abs(anglePami) > 3 ) {
    if( anglePami > 0 ) {
      vitesseGauche += CORRECTION_VITESSE_FORTE;
    }
    if( anglePami < 0 ) {
      vitesseDroite += CORRECTION_VITESSE_FORTE;
    }

  } else {
    if( anglePami > 0 ) {
      vitesseGauche += CORRECTION_VITESSE_FAIBLE;
    }
    if( anglePami < 0 ) {
      vitesseDroite += CORRECTION_VITESSE_FAIBLE;
    }
  }

  pami.moteur.moteurGauche(vitesseGauche);
  pami.moteur.moteurDroit(vitesseDroite);

  #ifdef DEBUG
    Serial.print("angle=");Serial.println(anglePami);
    Serial.print("Vitesse=");Serial.print(vitesseGauche);Serial.print("/");Serial.println(vitesseDroite);
  #endif
}


