// Scanner I2C - ATtiny84 - Enzo Lethiais
// Si un module répond sur le bus, la LED s'allume.

#include
#include

#define SDA PA6   // ligne de données I2C
#define SCL PA4   // ligne d'horloge I2C
#define LED PB2   // LED sur la broche PB2 (via R4)

// ---- Gestion des lignes I2C ----
// Une ligne passe à 0 en la mettant en sortie (à 0).
// Elle passe à 1 en la mettant en entrée : la résistance
// de rappel (R1 ou R2) la tire alors à 5 V.
#define SDA_BAS()  (DDRA |=  (1 << SDA))
#define SDA_HAUT() (DDRA &= ~(1 << SDA))
#define SCL_BAS()  (DDRA |=  (1 << SCL))
#define SCL_HAUT() (DDRA &= ~(1 << SCL))

// Début de communication : SDA descend pendant que SCL est haut
void i2c_start(void) {
  SDA_HAUT(); SCL_HAUT(); delayMicroseconds(5);
  SDA_BAS();  delayMicroseconds(5);
  SCL_BAS();
}

// Fin de communication : SDA monte pendant que SCL est haut
void i2c_stop(void) {
  SDA_BAS();  SCL_HAUT(); delayMicroseconds(5);
  SDA_HAUT(); delayMicroseconds(5);
}

// Envoie un octet bit par bit (poids fort en premier).
// Retourne 1 si le module a répondu (ACK), sinon 0.
unsigned char i2c_ecrire(unsigned char octet) {
  unsigned char i, ack;
  for (i = 0; i < 8; i++) {
    if (octet & 0x80) SDA_HAUT(); else SDA_BAS();  // bit à envoyer
    SCL_HAUT(); delayMicroseconds(5);              // le module lit le bit
    SCL_BAS();
    octet <<= 1;                                   // bit suivant
  }
  SDA_HAUT();                                      // on libère SDA
  SCL_HAUT(); delayMicroseconds(5);
  ack = !(PINA & (1 << SDA));                      // le module tire SDA à 0 s'il répond
  SCL_BAS();
  return ack;
}

// Teste une adresse : retourne 1 si un module répond
unsigned char module_present(unsigned char adresse) {
  unsigned char ack;
  i2c_start();
  ack = i2c_ecrire(adresse << 1);   // adresse sur 7 bits + bit 0 (écriture)
  i2c_stop();
  return ack;
}

// ---- Programme principal ----
void setup(void) {
  DDRB |= (1 << LED);               // LED en sortie
}

void loop(void) {
  unsigned char adresse, trouve = 0;

  // On teste toutes les adresses de 1 à 126 et on s'arrête à la première qui répond
  for (adresse = 1; adresse < 127 && !trouve; adresse++) {
    if (module_present(adresse)) trouve = 1;
  }

  if (trouve) PORTB |= (1 << LED);    // module trouvé : LED allumée
  else        PORTB &= ~(1 << LED);   // aucun module : LED éteinte

  delay(500);                         // pause avant le prochain scan
}
