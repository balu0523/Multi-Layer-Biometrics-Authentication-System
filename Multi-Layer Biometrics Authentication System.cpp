#include <Adafruit_Fingerprint.h>

SoftwareSerial mySerial(2, 3);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

#define RELAY_PIN       4
#define ACCESS_DELAY    5000
#define NUM_FINGERPRINTS 4  // Number of fingerprints in a set

uint8_t registeredFingerprints[NUM_FINGERPRINTS];  // Array to store registered fingerprints

void setup() {
  finger.begin(57600);
  delay(5);
  if (finger.verifyPassword()) {
    Serial.begin(9600);
    Serial.println("Fingerprint sensor detected!");
  } else {
    Serial.println("Fingerprint sensor not found.");
    while (1) { delay(1); }
  }

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);  

  // Register the fingerprints
  registerFingerprints();
}

void loop() {
  if (verifyFingerprintSet()) {
    digitalWrite(RELAY_PIN, LOW);
    delay(ACCESS_DELAY);
    digitalWrite(RELAY_PIN, HIGH);
  }
  delay(50);  // Add some delay before the next scan.
}

// Function to register a set of fingerprints
void registerFingerprints() {
  for (uint8_t i = 0; i < NUM_FINGERPRINTS; i++) {
    Serial.print("Place finger to register fingerprint #");
    Serial.println(i + 1);
    while (getFingerPrint() == -1) {
      delay(100);
    }
    registeredFingerprints[i] = finger.fingerID;
    Serial.print("Registered fingerprint ID: ");
    Serial.println(finger.fingerID);
    delay(1000);  // Give time to remove finger
  }
  Serial.println("All fingerprints registered!");
}

// Function to verify the set of fingerprints
bool verifyFingerprintSet() {
  uint8_t currentFingerprints[NUM_FINGERPRINTS];

  for (uint8_t i = 0; i < NUM_FINGERPRINTS; i++) {
    Serial.print("Place finger for fingerprint #");
    Serial.println(i + 1);
    while (getFingerPrint() == -1) {
      delay(100);
    }
    currentFingerprints[i] = finger.fingerID;
    Serial.print("Scanned fingerprint ID: ");
    Serial.println(finger.fingerID);
    delay(1000);  // Give time to remove finger
  }

  for (uint8_t i = 0; i < NUM_FINGERPRINTS; i++) {
    if (currentFingerprints[i] != registeredFingerprints[i]) {
      Serial.println("Fingerprint set did not match.");
      return false;  // Fingerprints did not match
    }
  }

  Serial.println("Fingerprint set matched!");
  return true;  // All fingerprints matched in the correct order
}

// Function to capture and convert a fingerprint image
int getFingerPrint() {
  int p = finger.getImage();
  if (p != FINGERPRINT_OK) return -1;

  p = finger.image2Tz();
  if (p != FINGERPRINT_OK) return -1;

  p = finger.fingerFastSearch();
  if (p != FINGERPRINT_OK) return -1;

  return finger.fingerID;
}
