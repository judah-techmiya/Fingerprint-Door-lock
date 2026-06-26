#include <HardwareSerial.h>
#include <Adafruit_Fingerprint.h>

// ---------- Hardware Pins ----------
#define RELAY_PIN 15     // Solenoid relay
#define BUZZER_PIN 5     // Buzzer
#define RED_LED 18       // Invalid finger
#define GREEN_LED 19     // Valid finger

// ---------- Fingerprint Setup ----------
HardwareSerial mySerial(2); // UART2 -> RX(16), TX(17)
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

void setup() {
  Serial.begin(115200);

  // Fingerprint sensor start
  mySerial.begin(57600, SERIAL_8N1, 16, 17);
  
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  // Initial States
  digitalWrite(RELAY_PIN, HIGH);   // Locked
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(RED_LED, HIGH);    // Red LED ON = Locked
  digitalWrite(GREEN_LED, LOW);

  Serial.println("\nInitializing Fingerprint Sensor...");
  if (finger.verifyPassword()) {
    Serial.println("✅ Fingerprint Sensor Ready!");
  } else {
    Serial.println("❌ Fingerprint Sensor NOT detected! Check wiring!");
    while (1);
  }
}

void loop() {
  int result = getFingerprintID();
  if (result > 0) {
    Serial.println("✅ Access Granted! Unlocking Door...");
    unlockDoor();
  }
  delay(100);
}

// ---------- Fingerprint Check ----------
int getFingerprintID() {
  if (finger.getImage() != FINGERPRINT_OK) return -1;
  if (finger.image2Tz() != FINGERPRINT_OK) return -1;
  if (finger.fingerFastSearch() != FINGERPRINT_OK) {
    Serial.println("❌ Access Denied! Invalid Fingerprint!");
    invalidFeedback();
    return -1;
  }

  Serial.print("✅ Fingerprint Found! ID: ");
  Serial.println(finger.fingerID);
  return finger.fingerID;
}

void invalidFeedback() {
  digitalWrite(BUZZER_PIN, HIGH);
  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);
  delay(1000);
  digitalWrite(BUZZER_PIN, LOW);
}

// ---------- Unlock Door for 5 Seconds ----------
void unlockDoor() {
  digitalWrite(RELAY_PIN, LOW);  // Unlock door
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);

  Serial.println("🔓 Door Unlocked!");
  delay(5000);

  digitalWrite(RELAY_PIN, HIGH); // Lock again
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);
  Serial.println("🔒 Door Locked!");
}
