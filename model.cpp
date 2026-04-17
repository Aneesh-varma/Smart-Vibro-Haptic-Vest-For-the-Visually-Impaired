// SMART VIBRO-HAPTIC VEST
// ESP32 CODE

#define NUM_US 6
#define NUM_MOTORS 6

// Ultrasonic Pins
int trigPins[NUM_US] = {5, 17, 4, 15, 12, 27};
int echoPins[NUM_US] = {18, 16, 2, 13, 14, 26};

// Motor Pins
int motorPins[NUM_MOTORS] = {25, 23, 22, 21, 19, 18};

// PWM Channels
int pwmChannels[NUM_MOTORS] = {0, 1, 2, 3, 4, 5};

// Distance Array
float distanceCM[NUM_US];

void setup() {
  Serial.begin(115200);

  // Ultrasonic Setup
  for (int i = 0; i < NUM_US; i++) {
    pinMode(trigPins[i], OUTPUT);
    pinMode(echoPins[i], INPUT);
  }

  // Motor PWM Setup
  for (int i = 0; i < NUM_MOTORS; i++) {
    ledcSetup(pwmChannels[i], 5000, 8);
    ledcAttachPin(motorPins[i], pwmChannels[i]);
  }

  // LiDAR Serial Ports
  Serial1.begin(115200, SERIAL_8N1, 35, 34);
  Serial2.begin(115200, SERIAL_8N1, 33, 32);

  Serial.println("Smart Vibro-Haptic Vest Started");
}

void loop() {

  // Read 6 Ultrasonic Sensors
  for (int i = 0; i < NUM_US; i++) {
    distanceCM[i] = readUltrasonic(trigPins[i], echoPins[i]);
  }

  // Activate Motors Based on Distance
  for (int i = 0; i < NUM_MOTORS; i++) {
    int intensity = mapDistanceToPWM(distanceCM[i]);
    ledcWrite(pwmChannels[i], intensity);
  }

  // Read LiDAR Sensors
  int lidar1 = readLiDAR(Serial2);
  int lidar2 = readLiDAR(Serial1);

  // If LiDAR detects close object, activate front motors strongly
  if (lidar1 > 0 && lidar1 < 200) {
    ledcWrite(pwmChannels[1], 255); // Front Center
  }

  if (lidar2 > 0 && lidar2 < 200) {
    ledcWrite(pwmChannels[5], 255); // Back
  }

  // Debug Output
  Serial.println("Distances:");
  for (int i = 0; i < NUM_US; i++) {
    Serial.print(distanceCM[i]);
    Serial.print(" cm  ");
  }

  Serial.print(" LiDAR1: ");
  Serial.print(lidar1);
  Serial.print(" cm");

  Serial.print(" LiDAR2: ");
  Serial.println(lidar2);

  delay(100);
}

// ----------------------------
// Ultrasonic Function
// ----------------------------
float readUltrasonic(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  float distance = duration * 0.034 / 2;

  if (distance == 0 || distance > 300) distance = 300;

  return distance;
}

// ----------------------------
// Distance to PWM
// ----------------------------
int mapDistanceToPWM(float d) {
  if (d <= 30) return 255;      // Very close
  if (d <= 60) return 180;
  if (d <= 100) return 120;
  if (d <= 150) return 80;
  if (d <= 200) return 40;
  return 0;                    // Far
}

// ----------------------------
// LiDAR Reading Function
// ----------------------------
int readLiDAR(HardwareSerial &serialPort) {
  if (serialPort.available() >= 9) {
    if (serialPort.read() == 0x59 && serialPort.read() == 0x59) {
      int dist = serialPort.read();
      dist += serialPort.read() * 256;

      for (int i = 0; i < 5; i++) serialPort.read();

      return dist;
    }
  }
  return -1;
}
