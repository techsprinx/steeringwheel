
/*
  ESP32-C3 Super Mini
  Racing Simulator Steering Controller
  Potentiometer B10K
*/

#define STEERING_PIN 0

// ADC calibration (12-bit)
#define ADC_LEFT   200
#define ADC_CENTER 2048
#define ADC_RIGHT  3900

// Joystick range
#define JOY_MIN 0
#define JOY_CENTER 16384
#define JOY_MAX 32767

// Filter configuration
#define FILTER_SAMPLES 10

int readings[FILTER_SAMPLES];
int readIndex = 0;
long total = 0;

int rawValue = 0;
int filteredValue = 0;
int steeringValue = JOY_CENTER;

void setup() {

  Serial.begin(115200);

  analogReadResolution(12);
  analogSetPinAttenuation(STEERING_PIN, ADC_11db);

  for (int i = 0; i < FILTER_SAMPLES; i++) {
    readings[i] = analogRead(STEERING_PIN);
    total += readings[i];
  }

  Serial.println("STEERING_CONTROLLER_READY");
}

void loop() {

  // 1. Read potentiometer
  rawValue = analogRead(STEERING_PIN);

  // 2. Moving average filter
  total -= readings[readIndex];

  readings[readIndex] = rawValue;

  total += readings[readIndex];

  readIndex++;
  readIndex %= FILTER_SAMPLES;

  filteredValue = total / FILTER_SAMPLES;

  // 3. Convert ADC into joystick axis
  if (filteredValue <= ADC_CENTER) {

    steeringValue = map(
      filteredValue,
      ADC_LEFT,
      ADC_CENTER,
      JOY_MIN,
      JOY_CENTER
    );

  } else {

    steeringValue = map(
      filteredValue,
      ADC_CENTER,
      ADC_RIGHT,
      JOY_CENTER,
      JOY_MAX
    );

  }

  // 4. Constrain output
  steeringValue = constrain(
    steeringValue,
    JOY_MIN,
    JOY_MAX
  );

  // 5. Send to PC
  Serial.println(steeringValue);

  delay(5);
}
