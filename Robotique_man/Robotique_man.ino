#include <Wire.h>                      // Bibliothèque pour la communication I2C (utilisée par le LCD)
#include <DHT.h>                       // Bibliothèque pour le capteur de température et d’humidité DHT
#include <LiquidCrystal_I2C.h>        // Bibliothèque pour contrôler un écran LCD I2C

// === Capteurs ===
#define DHTPIN 2                       // Pin numérique à laquelle est connecté le capteur DHT11
#define DHTTYPE DHT11                 // Type de capteur utilisé : DHT11
DHT dht(DHTPIN, DHTTYPE);             // Création de l’objet DHT avec la pin et le type

const int pinHumSol = A0;             // Capteur d’humidité du sol connecté à la broche analogique A0
const int pinLuminosite = A1;         // Capteur de luminosité (LDR) connecté à la broche analogique A1

#define LDR_MIN 3                   // Valeur minimale du LDR (obscurité)
#define LDR_MAX 832                   // Valeur maximale du LDR (forte lumière)

// === Actionneurs ===
const int pinVentilo = 5;             // Ventilateur contrôlé par un relais connecté à la broche numérique D5
const int pinPompe = 7;               // Pompe à eau contrôlée par un relais connecté à la broche D7
const int ledRouge = 3;               // LED rouge indiquant que la température est trop basse
const int ledJaune = 4;               // LED jaune représentant une lampe pour la lumière

// === LCD ===
LiquidCrystal_I2C lcd(0x27, 16, 2);   // Création de l’objet LCD (adresse I2C 0x27, 16 colonnes x 2 lignes)

// === Seuils calibrés ===
const int HUMSOL_SEC = 370;          // Seuil indiquant un sol trop sec
const int HUMSOL_HUMIDE = 298;       // Seuil indiquant que le sol est assez humide
const float TEMP_MIN = 21.0;         // Température minimale idéale
const float TEMP_MAX = 29.0;         // Température maximale avant ventilation
const float HUMAIR_MIN = 60.0;       // Humidité de l'air minimale idéale
const float HUMAIR_MAX = 70.0;       // Humidité de l'air maximale idéale

void setup() {
  Serial.begin(9600);                // Démarre la communication série pour débogage
  dht.begin();                       // Initialise le capteur DHT
  lcd.begin(16, 2);                  // Initialise l'écran LCD 16x2
  lcd.backlight();                   // Active le rétroéclairage du LCD

  pinMode(pinVentilo, OUTPUT);       // Configure la pin du ventilateur en sortie
  pinMode(pinPompe, OUTPUT);         // Configure la pin de la pompe en sortie
  pinMode(ledRouge, OUTPUT);         // Configure la pin de la LED rouge en sortie
  pinMode(ledJaune, OUTPUT);         // Configure la pin de la LED jaune (lampe) en sortie
}

void loop() {
  // === Lecture des capteurs ===
  float temp = dht.readTemperature();        // Lecture de la température ambiante
  float humAir = dht.readHumidity();         // Lecture de l’humidité de l’air
  int humSolBrut = analogRead(pinHumSol);    // Lecture analogique brute de l’humidité du sol
  int lumiereRaw = analogRead(pinLuminosite); // Lecture analogique brute de la luminosité

  // Mapping luminosité en pourcentage (optionnel, mais utilisé ici pour l'affichage)
  int lum = map(lumiereRaw, LDR_MIN, LDR_MAX, 0, 100);  // Convertit la valeur LDR en pourcentage
  lum = constrain(lum, 0, 100);                         // Limite la valeur entre 0% et 100%

  // Mapping humidité du sol en pourcentage
  int pourcentageHumSol = map(humSolBrut, 543, 208, 0, 100); // Convertit la valeur brute en pourcentage
  pourcentageHumSol = constrain(pourcentageHumSol, 0, 100);  // Limite entre 0% et 100%

  // === Affichage LCD ===
  lcd.setCursor(0, 0);                     // Place le curseur sur la première ligne
  lcd.print("T:");                         // Affiche "T:" pour la température
  lcd.print(temp);                         // Affiche la température mesurée
  lcd.print(" H:");                        // Affiche "H:" pour l'humidité de l’air
  lcd.print(humAir);                       // Affiche l’humidité de l’air mesurée

  lcd.setCursor(0, 1);                     // Passe à la deuxième ligne
  lcd.print("Sol:");                       // Affiche "Sol:" pour humidité du sol
  lcd.print(pourcentageHumSol);            // Affiche l’humidité du sol en %
  lcd.print("% Lum:");                     // Affiche "Lum:" pour luminosité
  lcd.print(lum);                          // Affiche la luminosité en %
  lcd.print("%");

  // === Gestion température ===
  if (temp < TEMP_MIN) {
    digitalWrite(ledRouge, HIGH);          // Allume la LED rouge (trop froid)
    digitalWrite(pinVentilo, LOW);         // Ventilateur éteint
  } else if (temp > TEMP_MAX) {
    digitalWrite(ledRouge, LOW);           // Éteint la LED rouge
    digitalWrite(pinVentilo, HIGH);        // Allume le ventilateur (trop chaud)
  } else {
    digitalWrite(ledRouge, HIGH);          // Température dans la plage => LED rouge ON
    digitalWrite(pinVentilo, LOW);         // Ventilateur OFF
  }

  // === Gestion humidité de l’air ===
  if (humAir > HUMAIR_MAX) {
    digitalWrite(pinVentilo, HIGH);        // Si humidité trop élevée => ventilateur ON
  } else if (humAir <= HUMAIR_MAX && temp <= TEMP_MAX) {
    digitalWrite(pinVentilo, LOW);         // Sinon (humidité OK) => ventilateur OFF
  }

  // === Gestion humidité du sol ===
  if (humSolBrut > HUMSOL_SEC) {
    digitalWrite(pinPompe, HIGH);          // Trop sec => pompe ON
  } else if (humSolBrut < HUMSOL_HUMIDE) {
    digitalWrite(pinPompe, LOW);           // Sol suffisamment humide => pompe OFF
  }

  // === Gestion de la lumière ambiante via LDR ===
  if (lumiereRaw > LDR_MIN) {
    digitalWrite(ledJaune, HIGH);          // Si la lumière est faible => allume la lampe
  } else {
    digitalWrite(ledJaune, LOW);           // Si la lumière est suffisante => éteint la lampe
  }

  delay(2000);                             // Pause de 2 secondes avant une nouvelle lecture
}


















