#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad_I2C.h>
#include <Adafruit_Fingerprint.h>
#include <SoftwareSerial.h>

// Initialize LCD with address 0x27
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Initialize PCF8574T for Keypad
#define I2CADDR 0x20
const byte ROWS = 4;
const byte COLS = 4;
const String PASSWORD = "1234";  // Define your password here
int buzzer = 13;
char hexaKeys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};
byte rowPins[ROWS] = {7, 6, 5, 4}; // Connect to the row pinouts of the keypad
byte colPins[COLS] = {3, 2, 1, 0};  // Connect to the column pinouts of the keypad

// Initialize Keypad_I2C
Keypad_I2C customKeypad(makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS, I2CADDR);

// Initialize Fingerprint Sensor
SoftwareSerial mySerial(14, 12); // RX = D7, TX = D6
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

void setup() {
  Serial.begin(115200);
  Serial.println("System Initializing...");

  // Initialize I2C for Keypad (PCF8574T)
  Wire.begin(4 ,5); // SDA = D2, SCL = D1
  customKeypad.begin(makeKeymap(hexaKeys));

  // Initialize I2C for LCD with separate pins
  lcd.init();
  lcd.backlight();

  pinMode(buzzer,OUTPUT);

  // Test LCD
  lcd.setCursor(4, 0);
  lcd.print("Welcome");
  delay(2000); // Allow time for the user to read the message

  // Initialize Fingerprint Sensor
  finger.begin(57600);
  if (finger.verifyPassword()) {
    Serial.println("Fingerprint Sensor found!");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Fingerprint Ready");
    delay(2000);
  } else {
    Serial.println("Fingerprint Sensor not found");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Sensor not found");
    while (true); // Stop here if the sensor is not found
  }
}

void loop() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("1:Enroll ");
  lcd.setCursor(0, 1);
  lcd.print("2:Verify ");
  delay(500);
  
  Serial.println("Waiting for user input on keypad...");
  char key = customKeypad.getKey();
  delay(200);  // Small delay to give the user time


    if (key == '1') {
      Serial.println("User selected Enroll");
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Enroll Finger");
      delay(1500); // Give time to display message
      enrollFingerprint();
    } else if (key == '2') {
      Serial.println("User selected Verify");
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Verify Finger");
      delay(1500); // Give time to display message
      verifyFingerprint();
    } else if (key == '*'){
      Serial.println("clear fingerprint");
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Empty Database");
      finger.emptyDatabase();
      delay(200);

    }

  delay(100); // Small delay to avoid flooding the serial output
}

void enrollFingerprint() {
  int id = getFingerprintID();

  if (id == -1) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Invalid ID");
    Serial.println("Invalid ID entered for enrollment.");
    delay(2000);
    return;
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enrolling ID: ");
  // lcd.setCursor(12, 0);
  lcd.print(id);
  Serial.print("Enrolling Fingerprint with ID: ");
  Serial.println(id);
  delay(2000); // Show the enrolling message

  int p = -1;
  lcd.setCursor(0, 1);
  lcd.print("Place Finger");
  Serial.println("Waiting for finger...");
  delay(2000); // Allow time for user to place finger

  while (p != FINGERPRINT_OK) {
    p = finger.getImage();
    switch (p) {
      case FINGERPRINT_OK:
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Image taken");
        Serial.println("Fingerprint image taken successfully.");
        delay(1500); // Let the user see the message
        break;
      case FINGERPRINT_NOFINGER:
        Serial.println("No finger detected.");
        break;
      case FINGERPRINT_PACKETRECIEVEERR:
        lcd.setCursor(0, 1);
        lcd.print("Comm Error");
        Serial.println("Communication error with fingerprint sensor.");
        delay(1500);
        break;
      case FINGERPRINT_IMAGEFAIL:
        lcd.setCursor(0, 1);
        lcd.print("Imaging fail");
        Serial.println("Failed to capture fingerprint image.");
        delay(1500);
        break;
      default:
        lcd.setCursor(0, 1);
        lcd.print("Unknown err");
        Serial.println("Unknown error occurred.");
        delay(1500);
        break;
    }
  }

  p = finger.image2Tz(1);
  if (p != FINGERPRINT_OK) {
    lcd.setCursor(0, 1);
    lcd.print("Error in Temp");
    Serial.println("Error converting image to template.");
    delay(2000);
    return;
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Place again");
  Serial.println("Place finger again for second capture.");
  delay(2000); // Allow time for user to place the finger again

  p = -1;
  while (p != FINGERPRINT_OK) {
    p = finger.getImage();
    switch (p) {
      case FINGERPRINT_OK:
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Image taken");
        Serial.println("Second fingerprint image taken successfully.");
        delay(1500); // Let the user see the message
        break;
      case FINGERPRINT_NOFINGER:
        Serial.println("No finger detected.");
        break;
      case FINGERPRINT_PACKETRECIEVEERR:
        lcd.setCursor(0, 1);
        lcd.print("Comm Error");
        Serial.println("Communication error with fingerprint sensor.");
        delay(1500);
        break;
      case FINGERPRINT_IMAGEFAIL:
        lcd.setCursor(0, 1);
        lcd.print("Imaging fail");
        Serial.println("Failed to capture fingerprint image.");
        delay(1500);
        break;
      default:
        lcd.setCursor(0, 1);
        lcd.print("Unknown err");
        Serial.println("Unknown error occurred.");
        delay(1500);
        break;
    }
  }

  p = finger.image2Tz(2);
  if (p != FINGERPRINT_OK) {
    lcd.setCursor(0, 1);
    lcd.print("Error in Temp2");
    Serial.println("Error converting second image to template.");
    delay(2000);
    return;
  }

  p = finger.createModel();
  if (p == FINGERPRINT_OK) {
    lcd.setCursor(0, 1);
    lcd.print("Prints matched");
    Serial.println("Fingerprints matched successfully.");
    delay(1500);
  } else {
    lcd.setCursor(0, 1);
    lcd.print("Failed");
    Serial.println("Fingerprint matching failed.");
    delay(1500);
    return;
  }

  p = finger.storeModel(id);
  if (p == FINGERPRINT_OK) {
    lcd.setCursor(0, 1);
    lcd.print("Stored!");
    Serial.println("Fingerprint stored successfully.");
    delay(2000); // Allow the user to see the success message
  } else {
    lcd.setCursor(0, 1);
    lcd.print("Store failed");
    Serial.println("Failed to store fingerprint.");
    delay(2000);
  }
}

void verifyFingerprint() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Place Finger");
  Serial.println("Waiting for finger for verification...");
  delay(2000); // Allow time for user to place the finger

  int p = finger.getImage();
  if (p != FINGERPRINT_OK) {
    lcd.setCursor(0, 1);
    lcd.print("Try again");
    Serial.println("Failed to detect fingerprint image.");
    delay(5000);
    return;
  }

  p = finger.image2Tz();
  if (p != FINGERPRINT_OK) {
    lcd.setCursor(0, 1);
    lcd.print("Error in Temp");
    Serial.println("Error converting image to template.");
    delay(2000);
    return;
  }

  p = finger.fingerSearch();
  if (p == FINGERPRINT_OK) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("VERIFIED!");
    lcd.setCursor(0, 1);
    lcd.print("U19EE10");
    lcd.print(finger.fingerID);
    delay(5000);
    digitalWrite(buzzer,HIGH);
    delay(1000);
    Serial.print("Fingerprint found! ID: ");
    Serial.println(finger.fingerID);
     // Display success message
  } else {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Not Found");
    Serial.println("No matching fingerprint found.");
    delay(2000);
  }
}



bool checkPassword() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter Password:");
  Serial.println("Please enter the password:");

  String enteredPassword = "";  // Store the entered password as a string

  while (true) {
    char key = customKeypad.getKey();

    
      Serial.print("Key pressed: ");
      Serial.println(key);

      switch (key) {
        case '#': {
          // Confirm the password if '#' is pressed
          if (enteredPassword.length() > 0) {
            if (enteredPassword == PASSWORD) {
              lcd.clear();
              lcd.setCursor(0, 0);
              lcd.print("Password Correct");
              Serial.println("Password entered correctly.");
              delay(2000);  // Display the confirmation message for 2 seconds
              return true;
            } else {
              lcd.clear();
              lcd.setCursor(0, 0);
              lcd.print("Wrong Password!");
              Serial.println("Incorrect password entered.");
              delay(2000);  // Display the error message for 2 seconds
              lcd.clear();
              lcd.setCursor(0, 0);
              lcd.print("Enter Password:");
              enteredPassword = "";  // Reset the entered password
            }
          } else {
            // Handle the case where no password was entered but '#' was pressed
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("No Password!");
            Serial.println("No password entered.");
            delay(2000);  // Display the error message for 2 seconds
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("Enter Password:");
          }
          break;
        }
        case '*': {
          // Clear the entered password if '*' is pressed
          enteredPassword = "";
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Enter Password:");
          Serial.println("Password entry cleared.");
          delay(200); // Debounce delay to avoid multiple reads
          break;
        }
        default: {
          // Append numeric keys to the entered password string
          if (key >= '0' && key <= '9') {
            enteredPassword += key;
            lcd.setCursor(0, 1);
            lcd.print("Password: ");
            lcd.print(enteredPassword);
            delay(200); // Debounce delay to avoid multiple reads
          }
          break;
        }
      }
    
  }
}

int getFingerprintID() {
  if (!checkPassword()) {
    return -1; // Password check failed
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter ID (0-255):");
  Serial.println("Please enter a valid ID between 0 and 255:");

  String enteredID = "";  // Store the entered ID as a string

  while (true) {
    char key = customKeypad.getKey();

    
      Serial.print("Key pressed: ");
      Serial.println(key);

      switch (key) {
        case '#': {
          // Confirm the ID if '#' is pressed
          if (enteredID.length() > 0) {
            int id = enteredID.toInt();  // Convert the string to an integer
            if (id >= 0 && id <= 255) {
              lcd.clear();
              lcd.setCursor(0, 0);
              lcd.print("ID Confirmed: ");
              lcd.setCursor(13, 0);
              lcd.print(id);
              delay(2000);  // Display the confirmed ID for 2 seconds
              return id;
            } else {
              lcd.clear();
              lcd.setCursor(0, 0);
              lcd.print("Invalid ID!");
              Serial.println("Invalid ID entered.");
              delay(2000);  // Display the error for 2 seconds
              lcd.clear();
              lcd.setCursor(0, 0);
              lcd.print("Enter ID (0-255):");
              enteredID = "";  // Reset the entered ID
            }
          } else {
            // Handle the case where no ID was entered but '#' was pressed
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("No ID Entered!");
            Serial.println("No ID entered.");
            delay(2000);  // Display the error for 2 seconds
            lcd.clear();
            lcd.setCursor(0, 0);
            lcd.print("Enter ID (0-255):");
          }
          break;
        }
        case '*': {
          // Clear the entered ID if '*' is pressed
          enteredID = "";
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Enter ID (0-255):");
          Serial.println("ID entry cleared.");
          delay(200); // Debounce delay to avoid multiple reads
          break;
        }
        default: {
          // Append numeric keys to the entered ID string
          if (key >= '0' && key <= '9') {
            enteredID += key;
            lcd.setCursor(0, 1);
            lcd.print("ID: ");
            lcd.print(enteredID);
            delay(200); // Debounce delay to avoid multiple reads
          }
          break;
        }
      }
    
  }
}

