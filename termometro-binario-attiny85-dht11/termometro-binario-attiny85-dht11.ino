
// My full article https://fritzenlab.net/2024/06/07/attiny85-thermometer-binary-display/
#include <DHT.h>
#include <DHT_U.h>

/*// REQUIRES the following Arduino libraries:
// - DHT Sensor Library: https://github.com/adafruit/DHT-sensor-library
// - Adafruit Unified Sensor Lib: https://github.com/adafruit/Adafruit_Sensor
#include "DHT.h"
#define DHTPIN 1     // Digital pin connected to the DHT sensor
// Feather HUZZAH ESP8266 note: use pins 3, 4, 5, 12, 13 or 14 --
// Pin 15 can work but DHT must be disconnected during program upload.
// Uncomment whatever type you're using!
#define DHTTYPE DHT11   // DHT 11
//#define DHTTYPE DHT22   // DHT 22  (AM2302), AM2321
//#define DHTTYPE DHT21   // DHT 21 (AM2301)*/

#define LM35 A2 // pin PB4, A2
#define PB0 0 // push button
#define PB1 1 // LEDs output 1
#define PB2 2 // LEDs output 2
#define PB3 3 // LEDs output 3

int bitsresultados[6];
int passagem= 0;

// Variables used on this code
unsigned long time1;
unsigned long previousTime;
boolean enterFunction = true;
unsigned long time2;
unsigned long previousTime2;
boolean enterFunction2 = true;
unsigned long time3;
unsigned long previousTime3;
boolean enterFunction3 = true;
bool startup = true;
bool startup3 = true;
bool _primed = false;  // becomes true after the first reading seeds the buffer
bool showTemperature = false;
bool clearOutput = true;
unsigned long fiveSecondsLED = 0;
unsigned long msLED = 0;
//-----------------------

int digitoaentrar = 1;
float h;
float t;
float f;
float smoothlm35;

// Connect pin 1 (on the left) of the sensor to +5V
// NOTE: If using a board with 3.3V logic like an Arduino Due connect pin 1
// to 3.3V instead of 5V!
// Connect pin 2 of the sensor to whatever your DHTPIN is
// Connect pin 3 (on the right) of the sensor to GROUND (if your sensor has 3 pins)
// Connect pin 4 (on the right) of the sensor to GROUND and leave the pin 3 EMPTY (if your sensor has 4 pins)
// Connect a 10K resistor from pin 2 (data) to pin 1 (power) of the sensor

// Initialize DHT sensor.
// Note that older versions of this library took an optional third parameter to
// tweak the timings for faster processors.  This parameter is no longer needed
// as the current DHT reading algorithm adjusts itself to work on faster procs.
//DHT dht(DHTPIN, DHTTYPE);

class MovingAverage {
  private:
    int _numReadings;
    uint32_t *_readings;     
    int _readIndex = 0;
    uint32_t _total = 0;   
  public:
    MovingAverage(int size) {
      _numReadings = size;
      _readings = new uint32_t[_numReadings];
      for (int i = 0; i < _numReadings; i++) _readings[i] = 0.0;
    }
    ~MovingAverage() {  // free memory
      delete[] _readings;
    }
    uint32_t update(uint32_t newValue) {
      if (!_primed) {
        // Seed every slot with the first reading, so the average starts at that
        // value instead of at value / _numReadings
        for (int i = 0; i < _numReadings; i++) _readings[i] = newValue;
        _total = newValue * (uint32_t)_numReadings;
        _primed = true;
      }
      _total -= _readings[_readIndex];
      _readings[_readIndex] = newValue;
      _total += newValue;
      _readIndex++;
      if (_readIndex >= _numReadings) _readIndex = 0;
      return _total / _numReadings; 
    }
};
MovingAverage avglm35(20);

void setup() {
  pinMode(PB0, INPUT_PULLUP);
  //dht.begin();
  //delay(5000); // used for DHT11 only
  //Serial.begin(9600);
}

void loop() {

  time1 = micros();
  time2 = micros();
  time3 = micros();
  showTemperature = readPushButton();
  if (enterFunction == true && showTemperature == true) { // only shows temperature for 5 seconds, if push button pressed
    previousTime = time1;
    passagem++;
    // Start your code below
    //-----------------------

    
    if (digitoaentrar == 1 && passagem == 1) {
      if (bitsresultados[5] == 1) {
        pinMode(PB1, OUTPUT);
        pinMode(PB2, OUTPUT);
        pinMode(PB3, INPUT);
        digitalWrite(PB1, HIGH);
        digitalWrite(PB2, LOW);
      }
      digitoaentrar = 2;
    }
    if (digitoaentrar == 2 && passagem == 2) {
      if (bitsresultados[4] == 1) {
        pinMode(PB1, OUTPUT);
        pinMode(PB2, OUTPUT);
        pinMode(PB3, INPUT);
        digitalWrite(PB1, LOW);
        digitalWrite(PB2, HIGH);
      }
      digitoaentrar = 3;
    }
    if (digitoaentrar == 3 && passagem == 3) {
      if (bitsresultados[3] == 1) {
        pinMode(PB1, INPUT);
        pinMode(PB2, OUTPUT);
        pinMode(PB3, OUTPUT);
        digitalWrite(PB2, HIGH);
        digitalWrite(PB3, LOW);
      }
      digitoaentrar = 4;
    }
    if (digitoaentrar == 4 && passagem == 4) {
      if (bitsresultados[2] == 1) {
        pinMode(PB1, INPUT);
        pinMode(PB2, OUTPUT);
        pinMode(PB3, OUTPUT);
        digitalWrite(PB2, LOW);
        digitalWrite(PB3, HIGH);
      }
      digitoaentrar = 5;
    }
    if (digitoaentrar == 5 && passagem == 5) {
      if (bitsresultados[1] == 1) {
        pinMode(PB1, OUTPUT);
        pinMode(PB2, INPUT);
        pinMode(PB3, OUTPUT);
        digitalWrite(PB1, HIGH);
        digitalWrite(PB3, LOW);
      }
      digitoaentrar = 6;
    }
    if (digitoaentrar == 6 && passagem == 6) {
      if (bitsresultados[0] == 1) {
        pinMode(PB1, OUTPUT);
        pinMode(PB2, INPUT);
        pinMode(PB3, OUTPUT);
        digitalWrite(PB1, LOW);
        digitalWrite(PB3, HIGH);
      }
      digitoaentrar= 1;
      passagem= 0;
    }

    //-----------------------
    // End of your code
  }else if(showTemperature == false && clearOutput == true){
    clearOutput = false;
    digitalWrite(PB1, LOW);
    digitalWrite(PB2, LOW);
    digitalWrite(PB3, LOW);
    pinMode(PB1, INPUT);
    pinMode(PB2, INPUT);
    pinMode(PB3, INPUT);
    
  }else if(clearOutput == false && showTemperature == false){ // this adds a 300ms blink to LED1, when everything else is OFF
    if(millis() - fiveSecondsLED < 5000){
      if(millis() - msLED < 200){
        pinMode(PB1, OUTPUT);
        pinMode(PB2, OUTPUT);
        digitalWrite(PB1, HIGH);
        digitalWrite(PB2, LOW);
      }else{
        digitalWrite(PB1, LOW);
        digitalWrite(PB2, LOW);
        pinMode(PB1, INPUT);
        pinMode(PB2, INPUT);
      }
    }else{
      fiveSecondsLED = millis();
      msLED = millis();
    }
  }

  if (enterFunction2 == true) {
    previousTime2 = time2;

    // Reading temperature or humidity takes about 250 milliseconds!
    // Sensor readings may also be up to 2 seconds 'old' (its a very slow sensor)
    //h = dht.readHumidity();
    // Read temperature as Celsius (the default)
    
    //t = dht.readTemperature(); // for DHT11
    // Read temperature as Fahrenheit (isFahrenheit = true)
    //f = dht.readTemperature(true);    

    for (int i = 0; i < 6; i++) {
      bitsresultados[i] = bitRead(int(round(smoothlm35)), i); //This is where the magic happens, I get the "t" value (temperature),
      // round it, convert it to integer and extract every bit of its binary equivalent. The bits are then used to enter
      // each charlieplexed LED bit value      
    }
   /* // Check if any reads failed and exit early (to try again).
    if (isnan(h) || isnan(t) || isnan(f)) {
      Serial.println(F("Failed to read from DHT sensor!"));
      return;
    }*/

    /*// Compute heat index in Fahrenheit (the default)
    float hif = dht.computeHeatIndex(f, h);
    // Compute heat index in Celsius (isFahreheit = false)
    float hic = dht.computeHeatIndex(t, h, false);*/
    

  }
  if(enterFunction3 == true){
    previousTime3 = time3;

    t = analogRead(LM35) * (5.0 / 1023.0) * 100.0;
    smoothlm35 = avglm35.update((uint32_t)(t*10.0+0.5))/10.0;

  }

  // The DELAY time is adjusted in the constant below >>
  if (time1 - previousTime < 990) { // 1 million microsencods= 1 second delay
    
    enterFunction = false;
  }
  else {
    enterFunction = true;
  }
  if ((time2 - previousTime2 > 29999990) || startup == true) { // 1 million microsencods= 1 second delay
    
    enterFunction2 = true;
    startup = false;
  }
  else {
    enterFunction2 = false;
  }
  if ((time3 - previousTime3 > 4999990) || startup3 == true) { // 1 million microsencods= 1 second delay
    
    enterFunction3 = true;
    startup3 = false;
  }
  else {
    enterFunction3 = false;
  }
}
bool readPushButton(){
  static bool returnStatus = false;
  static bool oldButtonStatus = false;
  static unsigned long LEDsCounter = 0;

  bool buttonStatus = !digitalRead(PB0);
  if(buttonStatus == true && oldButtonStatus == false){ // if push button is pressed and was previously not pressed
    oldButtonStatus = true;
    LEDsCounter = millis();
    returnStatus = true; // allow the LEDs to show temperature
    clearOutput = true; // flag to zero LED pins and make them input during "sleep"
  }
  
  if((millis() - LEDsCounter > 5000) && returnStatus == true){ // Let the LEDs show temperature for 5 seconds only
    oldButtonStatus = false;
    returnStatus = false; // turn OFF LEDs
  }

  return returnStatus;
}