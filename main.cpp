//******************************************/
// Universidad del Valle de Guatemala 
// BE3029 - Electrónica Digital 2
// Pablo Gómez - 24412
// Laboratorio No3
//******************************************/


//******************************************/
// Librerias
//******************************************/
#include <Arduino.h>
#include <LiquidCrystal.h>

//******************************************/
// Definiciones
//******************************************/


//******************************************/
// Variables globales
//******************************************/
const int pinPotRojo = 34;
const int pinPotVerde = 35;

// Pines para el LED RGB
const int pinPWM_R = 18; 
const int pinPWM_V = 19; 
const int pinPWM_A = 21;  

const int rs = 33, en = 32, d4 = 25, d5 = 26, d6 = 27, d7 = 14;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

uint8_t valRojo = 0;
uint8_t valVerde = 0;
uint8_t valAzul = 0; // Contador de 8 bits (0-255) para poder leer los datos del serial. 

unsigned long prevTimeUART = 0; // tecnicamente se usa para que el print de la terminal serial se haga cada 250 ms, no cada loop, y asu no se cargue de datnos texto. 

// Parámetros PWM para la led RGB
const int chR = 0;
const int chV = 1;
const int chA = 2;
const int freqPWM = 5000;  // 5 kHz
const int resPWM = 8;      // Resolución de 8 bits (0-255)


//*************************************/
// ISRs Rutinas de Interrupcion
//******************************************/

//******************************************/
// Configuracion
//******************************************/
void setup() {
  Serial.begin(115200); // Inicializar UART a 115200 baudios

  lcd.begin(16, 2); // Inicializar LCD con 16 columnas y 2 filas
  lcd.clear();

  // Despliegue de encabezados en la fila 0
  lcd.setCursor(0, 0);
  lcd.print("ROJO");
  lcd.setCursor(5, 0);
  lcd.print("VERDE");
  lcd.setCursor(11, 0);
  lcd.print("AZUL");
  
  // Configuración e interacción de canales PWM
  ledcSetup(chR, freqPWM, resPWM);
  ledcAttachPin(pinPWM_R, chR);

  ledcSetup(chV, freqPWM, resPWM);
  ledcAttachPin(pinPWM_V, chV);

  ledcSetup(chA, freqPWM, resPWM);
  ledcAttachPin(pinPWM_A, chA);


}

//******************************************/
// Loop Principal
//******************************************/
void loop() {
  // Lectura del ADC de 12 bits (0-4095) y ajuste a 8 bits (0-255)
  valRojo = analogRead(pinPotRojo) / 16; 
  valVerde = analogRead(pinPotVerde) / 16; 

  if (Serial.available() > 0) {
    char az = Serial.read();

    if (az == '+') {
      if (valAzul < 255) { // Tope superior en 255
        valAzul++;
      }
    } else if (az == '-') {
      if (valAzul > 0) { // Tope inferior en 0
        valAzul--;
      }
    }
  }

  // Envío periódico a la terminal serial cada 250 ms
  if (millis() - prevTimeUART >= 250) {
    prevTimeUART = millis();
    Serial.print("Rojo: ");
    Serial.print(valRojo);
    lcd.setCursor(0, 1);
    lcd.print("   "); // Limpiar caracteres previos
    lcd.setCursor(0, 1);
    lcd.print(valRojo);

    Serial.print(" | Verde: ");
    Serial.print(valVerde);
    lcd.setCursor(5, 1);
    lcd.print("   "); // Limpiar caracteres previos
    lcd.setCursor(5, 1);
    lcd.print(valVerde);

    Serial.print(" | Azul: ");
    Serial.println(valAzul);
    lcd.setCursor(11, 1);
    lcd.print("   "); // Limpiar caracteres previos
    lcd.setCursor(11, 1);
    lcd.print(valAzul);
  }
  // Aplicar ciclo de trabajo a cada color según su valor
  ledcWrite(chR, valRojo);
  ledcWrite(chV, valVerde);
  ledcWrite(chA, valAzul);

}

//******************************************/
// Otras funciones
//******************************************/