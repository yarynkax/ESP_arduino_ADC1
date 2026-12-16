// #include <Arduino.h>

// #define ADC_PIN 4
// #define RELAY_PIN 15
// #define ADC_THRESHOLD 2000
// #define VREF 3100
// #define ADC_RESOLUTION 4095

// unsigned long previousMillis = 0;
// unsigned long adcIntervalMs = 200;

// int RawToMillivolts(int adcRawData)
// {
//   return ((long)adcRawData * VREF) / ADC_RESOLUTION;
// }

// float calcRelativeErrorPercent(int calcVoltageMv, int calibVoltageMv)
// {
//   if (calibVoltageMv == 0)
//   {
//     return 0.0;
//   }
//   return ((float)abs(calcVoltageMv - calibVoltageMv) * 100.0) / calibVoltageMv;
// }

// void setup()
// {
//   // Start the Serial Monitor
//   Serial.begin(115200);
//   delay(1000);


//   pinMode(RELAY_PIN, OUTPUT);
//   digitalWrite(RELAY_PIN, LOW);

//   // Set the ADC resolution to 12 bits (0-4095)
//   analogReadResolution(12);

//   analogSetAttenuation(ADC_11db);
// }

// void loop()
// {
//   unsigned long currentMillis = millis();
//   if (currentMillis - previousMillis >= adcIntervalMs)
//   {
//     previousMillis = currentMillis;

//     // Read the ADC RAW value
//     int adcRawData = analogRead(ADC_PIN);
//     // Convert the RAW value to millivolts
//     int calcVoltageMv = RawToMillivolts(adcRawData);
//     // Read the millivolts
//     int calibVoltageMv = analogReadMilliVolts(ADC_PIN);

//     float relErrorPercent = calcRelativeErrorPercent(calcVoltageMv, calibVoltageMv);

//     Serial.printf("ADC value %d, Millivolts %d, Millivolts %d, Relative Error %.1f%% | ", adcRawData, calcVoltageMv, calibVoltageMv, relErrorPercent);

//       if (adcRawData < ADC_THRESHOLD) {
//       digitalWrite(RELAY_PIN, HIGH);
//       Serial.println("RELAY ON");
//     } else {
//       digitalWrite(RELAY_PIN, LOW);
//       Serial.println("RELAY OFF");
//     }


//     // delay(200); // Wait for 200ms
//   }
// }




// #include <Arduino.h>

// #define ADC_PIN 4
// #define RELAY_PIN 16
// #define ADC_THRESHOLD_ON 1800
// #define ADC_THRESHOLD_OFF 2200
// #define VREF 3100
// #define ADC_RESOLUTION 4095

// unsigned long previousMillis = 0;
// unsigned long adcIntervalMs = 200;
// bool relayState = false;

// int RawToMillivolts(int adcRawData)
// {
//   return ((long)adcRawData * VREF) / ADC_RESOLUTION;
// }

// float calcRelativeErrorPercent(int calcVoltageMv, int calibVoltageMv)
// {
//   if (calibVoltageMv == 0)
//   {
//     return 0.0;
//   }
//   return ((float)abs(calcVoltageMv - calibVoltageMv) * 100.0) / calibVoltageMv;
// }

// void setup()
// {
//   Serial.begin(115200);
//   delay(1000);

//   pinMode(RELAY_PIN, OUTPUT);
//   digitalWrite(RELAY_PIN, LOW);

//   analogReadResolution(12);
//   analogSetAttenuation(ADC_11db);
// }

// void loop()
// {
//   unsigned long currentMillis = millis();
//   if (currentMillis - previousMillis >= adcIntervalMs)
//   {
//     previousMillis = currentMillis;

//     int adcRawData = analogRead(ADC_PIN);
//     int calcVoltageMv = RawToMillivolts(adcRawData);
//     int calibVoltageMv = analogReadMilliVolts(ADC_PIN);
//     float relErrorPercent = calcRelativeErrorPercent(calcVoltageMv, calibVoltageMv);

//     Serial.printf("ADC value %d, Millivolts %d, Millivolts %d, Relative Error %.1f%% | ",
//                   adcRawData, calcVoltageMv, calibVoltageMv, relErrorPercent);


//     if (!relayState && adcRawData <= ADC_THRESHOLD_ON) {
//       relayState = true;
//       digitalWrite(RELAY_PIN, HIGH);
//       Serial.println("RELAY ON");
//     } 
//     else if (relayState && adcRawData >= ADC_THRESHOLD_OFF) {
//       relayState = false;
//       digitalWrite(RELAY_PIN, LOW);
//       Serial.println("RELAY OFF");
//     } 
//     else {
//       Serial.println(relayState ? "RELAY ON (hold)" : "RELAY OFF (hold)");
//     }
//   }
// }



#include <Arduino.h>
#include "Button.h"

#define ADC_PIN 4
#define RELAY_PIN 16
#define LED_PIN 17
#define MODE_PIN 18
#define ONOFF_PIN 15

#define ADC_THRESHOLD_ON 1800
#define ADC_THRESHOLD_OFF 2200

unsigned long previousMillis = 0;
const unsigned long adcIntervalMs = 200;

bool relayState = false;
bool isAutoMode = true;

Button Mode(MODE_PIN);
Button OnOff(ONOFF_PIN);

void updateLeds()
{
  digitalWrite(LED_PIN, isAutoMode ? LOW : HIGH);
}

void setup()
{
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  Mode.begin();
  OnOff.begin();

  digitalWrite(RELAY_PIN, LOW);
  updateLeds();

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
}

void loop()
{

  if (Mode.isPressed()) {
    isAutoMode = !isAutoMode;
    updateLeds();
  }

  if (OnOff.isPressed() && !isAutoMode) {
    relayState = !relayState;
    digitalWrite(RELAY_PIN, relayState ? HIGH : LOW);
  }

  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= adcIntervalMs) {
    previousMillis = currentMillis;

    if (isAutoMode) {
      int adcRawData = analogRead(ADC_PIN);

      if (!relayState && adcRawData <= ADC_THRESHOLD_ON) {
        relayState = true;
        digitalWrite(RELAY_PIN, HIGH);
      } 
      else if (relayState && adcRawData >= ADC_THRESHOLD_OFF) {
        relayState = false;
        digitalWrite(RELAY_PIN, LOW);
      }
    }
  }
}

