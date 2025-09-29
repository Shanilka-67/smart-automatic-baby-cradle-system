#include <Arduino.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

#include <DHT.h>;
//#define DHTPIN 2     // what pin we're connected to
//#define DHTTYPE DHT22   // DHT 22  (AM2302)
//DHT dht(DHTPIN, DHTTYPE); //// Initialize DHT sensor for normal 16mhz Arduino


// i/p Pins
const int C_SW = 7;
const int pirPin = 5;  
const int soundPin = 4;
const int T = 2;
DHT dht(T, DHT22);

// Control Pins
const int Vol_POT = A0;
const int Mot_POT = A1;
const int Fan_POT = A2;

// o/p Pin
const int motorPin = 6;      // Motor driver PWM input
const int FAN = 9;

// DFPlayer Mini serial communication
SoftwareSerial mySoftwareSerial(10, 11); // RX, TX
DFRobotDFPlayerMini myDFPlayer;

// Music control
bool musicPlaying = false;
unsigned long musicStartTime = 0;

void setup() {
  pinMode(C_SW, INPUT);
  pinMode(pirPin, INPUT);
  pinMode(soundPin, INPUT);
  pinMode(T, INPUT);
  pinMode(Vol_POT, INPUT);
  pinMode(Mot_POT, INPUT);
  pinMode(Fan_POT, INPUT);
  pinMode(motorPin, OUTPUT);
  pinMode(FAN, OUTPUT);

  Serial.begin(9600);
  mySoftwareSerial.begin(9600);
  dht.begin();
  Serial.println(F("Initializing DFPlayer Mini..."));
  if (!myDFPlayer.begin(mySoftwareSerial)) {
    Serial.println(F("Unable to begin DFPlayer Mini. Check connection and SD card."));
    while (true); // Halt
  }
  Serial.println(F("DFPlayer Mini is ready."));
}

void loop() {
  bool Cr_SW = digitalRead(C_SW);
   Serial.print("Switch: ");
   Serial.print(Cr_SW);  
  if(Cr_SW == 1){
    // Cradle motion
    int Cra_Speed = analogRead(Mot_POT);
    analogWrite(motorPin, Cra_Speed);

    //Temperature
    float temp = dht.readTemperature();
    int Fan_Speed = analogRead(Fan_POT);
    Serial.print(Fan_Speed);
    Serial.print(temp);
    Serial.println(" Celsius");
    if(temp>=22){
        analogWrite(FAN, Fan_Speed);
    }
    else {
        analogWrite(FAN, 0);
    }
    delay(100); 

    // Music
    bool motion = digitalRead(pirPin);
    bool sound = digitalRead(soundPin); 

    int volumeRaw = analogRead(Vol_POT);
    int volume = map(volumeRaw, 0, 1023, 0, 30);  
    myDFPlayer.volume(volume);
    // Debug info
    Serial.print("Motion: ");
    Serial.print(motion);
    Serial.print(" | Sound: ");
    Serial.print(sound);
    Serial.print(" | Volume: ");
    Serial.print(volume);

    if (motion == HIGH && sound == HIGH && !musicPlaying) {
      Serial.println("Both sensors detected - playing music");
      myDFPlayer.play(1); // Play track 1 (001.mp3)
      musicStartTime = millis();
      musicPlaying = true;
    }

    // Stop music after 45 seconds
    if (musicPlaying && (millis() - musicStartTime >= 45000)) {
      Serial.println("Stopping music after 45 seconds");
      myDFPlayer.stop();
      musicPlaying = false;
    }
    delay(100); // Stability delay
  }
  else{
    analogWrite(FAN, 0);
    analogWrite(motorPin, 0);
    myDFPlayer.stop();
  }
}
