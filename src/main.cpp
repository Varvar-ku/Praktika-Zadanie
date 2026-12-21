#include <Arduino.h>

// K0, K1
const int PIN_K0 = 4;
const int PIN_K1 = 5;

// первый рычаг
const int PIN_P1 = 32;

// светодиоды
const int PIN_LED_I1 = 13; 
const int PIN_LED_I2 = 14;
const int PIN_LED_I3 = 27; 
const int PIN_LED_I4 = 26; 
const int PIN_LED_I5 = 25; 
const int PIN_LED_I6 = 17; 
const int PIN_LED_IR = 19; 

const int ALL_LEDS[] = {13, 14, 27, 26, 25, 17, 23, 22, 21, 19};
const int NUM_LEDS = sizeof(ALL_LEDS) / sizeof(ALL_LEDS[0]);

enum P1State { P1_H, P1_F1, P1_F2, P1_F3, P1_R };

P1State readP1() 
{
  int val = analogRead(PIN_P1); // диапозон от 0 до 4095

  if (val < 820)  
    return P1_H;
  if (val < 1640)
    return P1_F1;
  if (val < 2460)
    return P1_F2;
  if (val < 3280)
    return P1_F3;
  
  return P1_R;
}

const char* p1Name(P1State s) 
{
  switch (s) 
  {
    case P1_H:  return "H";
    case P1_F1: return "F1";
    case P1_F2: return "F2";
    case P1_F3: return "F3";
    case P1_R:  return "R";
  }
  return "?";
}

void setup() 
{
  Serial.begin(115200);
  Serial.println("Stage 2: P1 lever read + indication");

  pinMode(PIN_K0, INPUT_PULLUP);
  pinMode(PIN_K1, INPUT_PULLUP);

  for (int i = 0; i < NUM_LEDS; i++) 
  {
    pinMode(ALL_LEDS[i], OUTPUT);
    digitalWrite(ALL_LEDS[i], LOW);
  }
}

void loop() 
{
  bool k0On = (digitalRead(PIN_K0) == LOW);

  if (!k0On) 
  {
    for (int i = 0; i < NUM_LEDS; i++) 
      digitalWrite(ALL_LEDS[i], LOW);
    
    Serial.println("SYSTEM OFF (K0=OFF)");
    delay(200);
    return;
  }

  bool k1On = (digitalRead(PIN_K1) == LOW);
  P1State p1 = readP1();

  Serial.print("SYSTEM ON | K1: ");
  Serial.print(k1On ? "ON" : "OFF");
  Serial.print(" | P1: ");
  Serial.println(p1Name(p1));

  digitalWrite(PIN_LED_I1, HIGH);
  digitalWrite(PIN_LED_I2, k1On ? HIGH : LOW);

  digitalWrite(PIN_LED_I3, p1 == P1_H  ? HIGH : LOW);
  digitalWrite(PIN_LED_I4, p1 == P1_F1 ? HIGH : LOW);
  digitalWrite(PIN_LED_I5, p1 == P1_F2 ? HIGH : LOW);
  digitalWrite(PIN_LED_I6, p1 == P1_F3 ? HIGH : LOW);
  digitalWrite(PIN_LED_IR, p1 == P1_R  ? HIGH : LOW);

  delay(100);
}