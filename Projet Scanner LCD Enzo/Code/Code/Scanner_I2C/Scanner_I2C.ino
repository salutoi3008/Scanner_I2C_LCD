// Scanner I2C - Enzo Lethiais BTS Ciel2 - 06/12/2026
//Ce programme permet de faire défiler toutes les adresses I2C d'un module qu'on teste et l'affiche si une correspond à ce dernier.
//Une led s'active lorsqu'une adresse est trouvée 

#include <LiquidCrystal.h>
#include <Wire.h>

// Broche de l'écran
const int rs = PIN_PA0, en = PIN_PA1;
const int d4 = PIN_PA2, d5 = PIN_PA3, d6 = PIN_PB0, d7 = PIN_PB1;
const int led = PIN_PB2;

LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

void setup() {
  lcd.begin(16,2);      //Ecran de 2 lignes et 16 colones
  Wire.begin();         //Démarre le bus I2c
  pinMode(led, OUTPUT); //Active la LED
}

//Testeur des adresses de 1 à 126, s'arrête à la première qui répond
void loop(){
  int adresse, trouve = 0;

  for (adresse = 1; adresse <127&& trouve ==0; adresse++){  //Teste les adresse de 1 à 126 et s'arrête à la première qui répond
    Wire.beginTransmission(adresse);                       
    if (Wire.endTransmission() ==0) {                       //endTransmission renvoie un code en fonction du résultat : 0 si le module a répondu; autre si personne n'a répondu à l'adresse proposée
      trouve = adresse;                                     // On garde l'adresse trouvé et la boucle s'arrête
    }
  }

//Dans le " for(...){", adresse=1 signifie qu'on part de l'adresse 1; adresse <127 signifie que l'adresse ne dépassera pas 126 car l'adresse I2C tient sur 7 bits;
//trouve ==0 permet de continuer le chercheur d'adresse tant qu'aucun module ne répond et adresse++ permet de passer à l'adresse suivante

lcd.clear();
if (trouve !=0){
  lcd.print( "L'adresse trouvee :");        // Ligne 1 de l'écran
  lcd.setCursor(0, 1);                      // Ligne 2 de l'écran
  lcd.print("0x");                          
  if (trouve < 16) lcd.print("0");          //Garde 2 chiffres : Affiche 0x08 et non 0x8
  digitalWrite(led, HIGH);                  //Si un module de trouvé, alors la led s'allume
}else{
  lcd.print("Aucun module correspondant");
  digitalWrite(led, LOW);                   //Si aucune addresse ne correspond au module testé, alors la led restera éteinte
}

delay(1000);
}
