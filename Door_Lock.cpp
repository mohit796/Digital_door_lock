/*

Background of the Problem:
In today’s modern world where security has become a major concern, the traditional lock
and key system is gradually being considered unsafe. It is often seen that incidents like
loss of keys, theft or duplicate keys become a major security lapse. Moreover, when the
home owner is out and a guest or emergency person needs entry, the process of opening
the locks becomes more complicated.
Keeping this problem in mind, it has become necessary to design a digital door lock
system that provides real-time OTP based security. This system will allow entry only to
the authorized person and reject all other attempts. Along with this, this technology also
provides real-time updates to the home owner, allowing him to monitor the security of
his home even while being away.
Therefore, there is a need for a system that not only provides high security but can also
be controlled via a smartphone, ensuring security and convenience – both at the same
time.


*/

// Coding

#include <Keypad.h>
#include <LiquidCrystal.h>
#include <SoftwareSerial.h>
#define RELAY_PIN 8
#define BUZZER_PIN 9
#define MASTER_PASSWORD "1111"
LiquidCrystal lcd(13, 12, 7, 5, 4, 6);
SoftwareSerial gsm(10, 11);
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}};
byte rowPins[ROWS] = {A0, A1, A2, A3};
byte colPins[COLS] = {2, 3, A4, A5};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);
String inputCode = "";
String generatedOTP = "";
String receivedSMS = "";
void generateOTP();
void sendSMS(String message);
void receiveSMS();
void openlock();
void beepBuzzer(int times, int duration);
void flushGSMBuffer();
void deleteAllSMS();
void setup()
{
    Serial.begin(9600);
    gsm.begin(9600);
    delay(2000);
    lcd.begin(16, 2);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Enter OTP:");
    pinMode(RELAY_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(RELAY_PIN, LOW);
    randomSeed(analogRead(0));
    deleteAllSMS(); // ✅ Pehle se saved SMS clear karein
}
void loop()
{
    char key = keypad.getKey();
    if (key)
    {
        Serial.print(key);

        if (key == 'D')
        {
            if (inputCode == MASTER_PASSWORD)
            {
                inputCode = "";
                generatedOTP = "";
                lcd.clear();
                lcd.print("Master Password OK!");
                lcd.setCursor(0, 1);
                lcd.print("Unlocking Door...");
                openlock();
            }
            else if (generatedOTP.length() > 0 && inputCode == generatedOTP)
            {
                inputCode = "";
                generatedOTP = "";
                lcd.clear();
                lcd.print("OTP OK!");
                lcd.setCursor(0, 1);
                lcd.print("Unlocking Door...");
                openlock();
            }
            else
            {
                lcd.clear();
                lcd.print("Wrong Password!");
                beepBuzzer(2, 1000);
                delay(2000);
            }
            inputCode = "";
            lcd.clear();
            lcd.print("Enter OTP:");
        }
        else if (key == '*')
        {
            inputCode = "";
            lcd.clear();
            lcd.setCursor(1, 0);
            lcd.print("Enter OTP:");
        }
        else if (key == 'A')
        {
            lcd.clear();
            lcd.print("Generating OTP...");
            generateOTP();
            delay(2000);
            lcd.clear();
            lcd.print("Sending OTP...");
            sendSMS(generatedOTP);
            delay(5000);
            receiveSMS();
            lcd.clear();
            lcd.print("Enter OTP:");
        }
        else
        {
            if (inputCode.length() < 4)
            {
                inputCode += key;
                lcd.setCursor(inputCode.length(), 1);
                lcd.print("*");
            }
        }
    }
}
// **Function to Generate Random 4-Digit OTP**
// **Function to Generate Random 4-Digit OTP (Excluding Column-2 Keys)**
void generateOTP()
{
    generatedOTP = "";

    // ✅ Valid keys (excluding 2, 5, 8, 0)
    char validKeys[] = {'1', '3', '4', '6', '7', '9', 'B', 'C', '#'};
    int validSize = sizeof(validKeys) / sizeof(validKeys[0]);
    for (int i = 0; i < 4; i++)
    {
        generatedOTP += validKeys[random(0, validSize)]; // ✅Random valid key select
        karein
    }
    Serial.println("Generated OTP: " + generatedOTP);
}
// **Function to Send SMS**
void sendSMS(String message)
{
    Serial.println("Sending SMS...");
    gsm.println("AT");
    delay(1000);
    gsm.println("AT+CMGF=1");
    delay(1000);
    gsm.print("AT+CMGS=\"+917765954194\"\r\n");
    delay(1000);

    gsm.print("OTP: " + message + "\r\n");
    delay(1000);

    gsm.write(26);
    Serial.println("SMS Sent!");
}
// **Function to Receive SMS**
void receiveSMS()
{
    receivedSMS = "";
    flushGSMBuffer();
    gsm.println("AT+CMGF=1");
    delay(1000);
    gsm.println("AT+CMGL=\"REC UNREAD\"");
    delay(5000);
    while (gsm.available())
    {
        receivedSMS += (char)gsm.read();
    }
    receivedSMS.trim();
    Serial.println("Full SMS Received: " + receivedSMS);
    int otpIndex = receivedSMS.indexOf("OTP: ");
    if (otpIndex != -1)
    {
        String extractedOTP = receivedSMS.substring(otpIndex + 5, otpIndex + 9);
        Serial.println("Extracted OTP: " + extractedOTP);
        if (extractedOTP.length() == 4 && extractedOTP == generatedOTP)
        {
            lcd.clear();
            lcd.print("OTP Verified!");
            lcd.setCursor(0, 1)
                lcd.print("Unlocking Door...");
            openlock();
        }
        else
        {
            lcd.clear();
            lcd.print("Wrong OTP!");
            beepBuzzer(2, 3000);
            delay(2000);
        }
    }
    else
    {
        lcd.clear();
        lcd.print("Invalid SMS!");
        delay(2000);
    }
}
// **Function to Clear GSM Buffer**
void flushGSMBuffer()
{
    while (gsm.available())
    {
        gsm.read();
    }
}
// 🗑 **Function to Delete All Stored SMS**
void deleteAllSMS()
{
    gsm.println("AT+CMGD=1,4"); // ✅ Purane messages delete karne ke liye
    delay(3000);
}
// **Function to Open Lock**
void openlock()
{
    digitalWrite(RELAY_PIN, HIGH);
    delay(5000);
    digitalWrite(RELAY_PIN, LOW);
    lcd.clear();
    lcd.print("Door Locked!");
    delay(2000);
    lcd.clear();
    lcd.print("Enter OTP:");
}
// **Buzzer Function**
void beepBuzzer(int times, int duration)
{
    for (int i = 0; i < times; i++)
    {
        digitalWrite(BUZZER_PIN, HIGH);
        delay(duration);
        digitalWrite(BUZZER_PIN, LOW);
        delay(100);
    }
}