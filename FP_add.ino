#include <HardwareSerial.h>
#include <Adafruit_Fingerprint.h>

HardwareSerial mySerial(2); // RX/TX -> 16 / 17
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

void setup() {
  Serial.begin(115200);
  mySerial.begin(57600, SERIAL_8N1, 16, 17);

  if (finger.verifyPassword()) {
    Serial.println("Fingerprint sensor detected!");
  } else {
    Serial.println("Sensor not found :(");
    while (1);
  }
}

void loop() {
  Serial.println("Place finger to enroll...");
  enrollFinger();
}

void enrollFinger() {
  int id = 1; // Change for new fingerprint position (1-127)

  while (finger.getImage() != FINGERPRINT_OK);
  finger.image2Tz(1);

  Serial.println("Remove finger");
  delay(2000);

  Serial.println("Place same finger again...");
  while (finger.getImage() != FINGERPRINT_OK);
  finger.image2Tz(2);

  if (finger.createModel() == FINGERPRINT_OK) {
    if (finger.storeModel(id) == FINGERPRINT_OK) {
      Serial.println("✔ Finger stored successfully!");
    }
  } else {
    Serial.println("❌ Failed. Try again.");
  }
}
