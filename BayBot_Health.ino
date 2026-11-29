#include "MAX30100_PulseOximeter.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>

SoftwareSerial mySerial(12, 11);  //SIM800L Tx & Rx is connected to Arduino #13 & #12

String phone_number = "01518944092";

//---------------
byte NTCPin = A0;
float Vin = 3.3;   // [V]
float Rt = 10000;  // Resistor t [ohm]
float R0 = 10000;  // value of rct in T0 [ohm]
float T0 = 298.15; // use T0 in Kelvin [K]
float Vout = 0.0;  // Vout in A0
float Rout = 0.0;  // Rout in A0
// use the datasheet to get this data.
float T1 = 273.15;    // [K] in datasheet 0º C
float T2 = 373.15;    // [K] in datasheet 100° C
float RT1 = 35563; // [ohms]  resistence in T1
float RT2 = 549;  // [ohms]   resistence in T2
float beta = 0.0;  // initial parameters [K]
float Rinf = 0.0;  // initial parameters [ohm]
float TempK = 0.0; // variable output
float TempC = 0.0; // variable output

#define G_LED    2
#define R_LED    3

#define BUZZER   4

// LCD Setup (Address 0x27, 16 columns, 2 rows)
// Note: If LCD doesn't work, try 0x3F instead of 0x27
LiquidCrystal_I2C lcd(0x27, 16, 2);

#define REPORTING_PERIOD_MS 1000

PulseOximeter pox;

float BPM, t, bpm_av = 0, t_av = 0;
int SpO2, spo2_av = 0;
int r = 0, co = 0;
int counterTS = 30;

uint32_t tsLastReport = 0;

void onBeatDetected()
{
  Serial.println("Beat Detected!");
}

void setup()
{
  beta = (log(RT1 / RT2)) / ((1 / T1) - (1 / T2));
  Rinf = R0 * exp(-beta / T0);
  Serial.begin(9600);
    mySerial.begin(9600);

  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Initializing...");
  delay(1000);

  pinMode(G_LED, OUTPUT);
  pinMode(R_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(G_LED, LOW);
  digitalWrite(R_LED, LOW);
  digitalWrite(BUZZER, LOW);

  Serial.print("Initializing Pulse Oximeter..");

  if (!pox.begin())
  {
    Serial.println("FAILED");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("MAX30100 FAILED!");
    while(1){
      
    }
  }
  else
  {
    Serial.println("SUCCESS");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("SUCCESS!");
    delay(1000);
    pox.setOnBeatDetectedCallback(onBeatDetected);
  }

  pox.begin();
}

void loop()
{
  pox.update();

  BPM = pox.getHeartRate();
  if (BPM > 120) {
    BPM = (BPM - (BPM * 0.40));
  }
  SpO2 = pox.getSpO2();

  Vout = Vin * ((float)(analogRead(NTCPin)) / 1024.0); // calc for ntc
  Rout = (Rt * Vout / (Vin - Vout));

  TempK = (beta / log(Rout / Rinf)); // calc for temperature
  TempC = TempK - 273.15;
  TempC = ((TempC * 1.8) + 32);
  t = TempC;

  if (millis() - tsLastReport > REPORTING_PERIOD_MS)
  {
    Serial.print("Heart rate:");
    Serial.print(BPM);
    Serial.print(" bpm / SpO2:");
    Serial.print(SpO2);
    Serial.println(" %");

    if (BPM <= 10 || SpO2 <= 10) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("  Please Press  ");
      lcd.setCursor(0, 1);
      lcd.print("    Finger...   ");

      BPM = 00.00;
      SpO2 = 00.00;
      t = 00.00;
      co = 0;
      bpm_av = 0;
      spo2_av = 0;
      t_av = 0;
    }
    else {
      int counterT = (counterTS - co);
      Serial.println(counterT);

      lcd.clear();
      lcd.setCursor(0, 0);
      if (counterT < 10)
        lcd.print("Please Wait 0");
      else
        lcd.print("Please Wait ");
      lcd.print(counterT);
      lcd.print(" S");

      lcd.setCursor(0, 1);
      lcd.print("B:");
      lcd.print((int)BPM);
      lcd.print(" S:");
      lcd.print(SpO2);
      lcd.print(" T:");
      lcd.print(t, 1);
      lcd.print("F");

      if (co == counterTS) {
        BPM = bpm_av / counterTS;
        SpO2 = spo2_av / counterTS;
        t = t_av / counterTS;
        if ((t <= 98.40) && (t >= 97.00) && (SpO2 <= 100) && (SpO2 >= 95)  && (BPM <= 100) && (BPM >= 60)) {
          digitalWrite(G_LED, HIGH);
          digitalWrite(R_LED, LOW);
          digitalWrite(BUZZER, LOW);

          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Normal!");
          lcd.setCursor(0, 1);
          lcd.print("B:");
          lcd.print((int)BPM);
          lcd.print(" S:");
          lcd.print(SpO2);
          lcd.print(" T:");
          lcd.print(t, 1);
          lcd.print("F");
        }
        else {
          digitalWrite(G_LED, LOW);
          digitalWrite(R_LED, HIGH);
          digitalWrite(BUZZER, HIGH);

          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Emergency Alert!");
          lcd.setCursor(0, 1);
          lcd.print("B:");
          lcd.print((int)BPM);
          lcd.print(" S:");
          lcd.print(SpO2);
          lcd.print(" T:");
          lcd.print(t, 1);
          lcd.print("F");          
        sendSMS("Emergency Alert....\nCheck your present!");
        }
        delay(3000);
        pox.begin();
        digitalWrite(G_LED, LOW);
        digitalWrite(R_LED, LOW);
        digitalWrite(BUZZER, LOW);
      }
      bpm_av = bpm_av + BPM;
      spo2_av = spo2_av + SpO2;
      t_av = t_av + t;
    }
    tsLastReport = millis();
    co++;
  }
}

void sendSMS(String msg) {
  String NUMBER = "AT+CMGS=\"+88" + String(phone_number) + "\"";
  mySerial.println("AT");  //Once the handshake test is successful, it will back to OK
  updateSerial();

  mySerial.println("AT+CMGF=1");  // Configuring TEXT mode
  updateSerial();
  mySerial.println(NUMBER);  //change ZZ with country code and xxxxxxxxxxx with phone number to sms
  updateSerial();
  mySerial.print(msg);  //text content
  updateSerial();
  mySerial.write(26);
  delay(3000);
}

void updateSerial() {
  delay(500);
  while (mySerial.available()) {
    Serial.write(mySerial.read());
  }
}