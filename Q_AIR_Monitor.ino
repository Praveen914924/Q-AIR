#define BLYNK_TEMPLATE_ID "TMPL3JpQXJnnu"
#define BLYNK_TEMPLATE_NAME "Q AIR"
#define BLYNK_AUTH_TOKEN "OUjvgkhh7_niCpI7Z6cVUFuJe6blr0iQ"

#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// =====================================
// MOBILE HOTSPOT DETAILS
// =====================================

char ssid[] = "your mobile hotspot name";
char pass[] = "your mobile hotspot password";

// =====================================
// OLED
// =====================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1
);

// =====================================
// SENSORS
// =====================================

#define DHTPIN D5
#define DHTTYPE DHT11
#define MQ135_PIN A0

DHT dht(DHTPIN, DHTTYPE);

// =====================================
// OUTPUT PINS
// =====================================

#define RED_LED D7
#define GREEN_LED D0
#define BUZZER D6

// =====================================
// SETTINGS
// =====================================

const int GAS_THRESHOLD = 150;

const unsigned long SENSOR_INTERVAL = 2500;
const unsigned long SCREEN_INTERVAL = 4000;
const unsigned long DISPLAY_INTERVAL = 300;

// =====================================
// VARIABLES
// =====================================

float temperature = NAN;
float humidity = NAN;

int gasValue = 0;

bool dhtValid = false;
bool gasAlert = false;
bool liveBlink = true;

int currentScreen = 0;

unsigned long lastSensorRead = 0;
unsigned long lastScreenChange = 0;
unsigned long lastDisplayUpdate = 0;


// =====================================
// CLOUD LOGO
// =====================================

void drawCloud(int x, int y) {

  display.drawCircle(x + 10, y + 13, 8, WHITE);
  display.drawCircle(x + 22, y + 8, 11, WHITE);
  display.drawCircle(x + 35, y + 14, 8, WHITE);

  display.drawLine(
    x + 3, y + 20,
    x + 42, y + 20, WHITE
  );
}


// =====================================
// THERMOMETER ICON
// =====================================

void drawThermometer(int x, int y) {

  display.drawRoundRect(
    x, y, 6, 14, 3, WHITE
  );

  display.drawLine(
    x + 3, y + 4,
    x + 3, y + 11, WHITE
  );

  display.fillCircle(
    x + 3, y + 14, 3, WHITE
  );
}


// =====================================
// DROPLET ICON
// =====================================

void drawDroplet(int x, int y) {

  display.drawTriangle(
    x + 5, y,
    x, y + 8,
    x + 10, y + 8, WHITE
  );

  display.drawCircle(
    x + 5, y + 8, 5, WHITE
  );
}


// =====================================
// AIRFLOW ICON
// =====================================

void drawAirflow(int x, int y) {

  display.drawLine(
    x, y, x + 25, y, WHITE
  );

  display.drawLine(
    x + 25, y, x + 30, y - 4, WHITE
  );

  display.drawLine(
    x, y + 8, x + 20, y + 8, WHITE
  );

  display.drawLine(
    x + 20, y + 8, x + 25, y + 4, WHITE
  );

  display.drawLine(
    x, y + 16, x + 25, y + 16, WHITE
  );
}


// =====================================
// STARTUP SCREEN
// =====================================

void startupScreen() {

  for (int i = 0; i <= 96; i += 8) {

    display.clearDisplay();
    display.setTextColor(WHITE);

    drawCloud(43, 5);

    display.setTextSize(2);
    display.setCursor(35, 34);
    display.print("Q AIR");

    display.drawRect(16, 57, 96, 5, WHITE);

    if (i > 0) {
      display.fillRect(18, 59, i, 1, WHITE);
    }

    display.display();
    delay(80);
  }

  delay(400);
}


// =====================================
// READ SENSORS + SEND TO BLYNK
// =====================================

void readSensors() {

  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (!isnan(t) && !isnan(h)) {

    temperature = t;
    humidity = h;
    dhtValid = true;

  } else {

    dhtValid = false;
  }

  gasValue = analogRead(MQ135_PIN);

  gasAlert = (gasValue > GAS_THRESHOLD);

  // LOCAL LED AND BUZZER CONTROL

  if (gasAlert) {

    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BUZZER, HIGH);

  } else {

    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER, LOW);
  }

  // SEND DATA TO BLYNK

  if (Blynk.connected()) {

    if (dhtValid) {
      Blynk.virtualWrite(V0, temperature);
      Blynk.virtualWrite(V1, humidity);
    }

    Blynk.virtualWrite(V2, gasValue);
    Blynk.virtualWrite(V3, gasAlert ? 1 : 0);
  }

  // SERIAL MONITOR

  Serial.println("--------------------");

  if (dhtValid) {

    Serial.print("Temperature: ");
    Serial.println(temperature);

    Serial.print("Humidity: ");
    Serial.println(humidity);

  } else {

    Serial.println("DHT11 ERROR");
  }

  Serial.print("MQ135: ");
  Serial.println(gasValue);

  Serial.print("Air Status: ");
  Serial.println(gasAlert ? "ALERT" : "NORMAL");

  Serial.print("Blynk: ");
  Serial.println(Blynk.connected() ? "Connected" : "Disconnected");
}


// =====================================
// COMMON HEADER
// =====================================

void drawHeader() {

  display.setTextColor(WHITE);
  display.setTextSize(1);

  display.setCursor(3, 3);
  display.print("Q AIR");

  display.setCursor(88, 3);
  display.print("LIVE");

  if (liveBlink) {
    display.fillCircle(120, 6, 2, WHITE);
  }

  display.drawLine(0, 13, 127, 13, WHITE);
}


// =====================================
// SCREEN 1: TEMP + HUMIDITY
// =====================================

void screenOne() {

  display.clearDisplay();

  drawHeader();

  display.drawLine(64, 17, 64, 63, WHITE);

  // TEMPERATURE

  drawThermometer(26, 18);

  display.setTextSize(1);
  display.setCursor(8, 38);
  display.print("TEMP");

  display.setTextSize(2);
  display.setCursor(5, 49);

  if (dhtValid) {
    display.print(temperature, 1);
  } else {
    display.print("--.-");
  }

  display.setTextSize(1);
  display.setCursor(48, 53);
  display.print("C");

  // HUMIDITY

  drawDroplet(89, 18);

  display.setTextSize(1);
  display.setCursor(76, 38);
  display.print("HUMIDITY");

  display.setTextSize(2);
  display.setCursor(77, 49);

  if (dhtValid) {
    display.print((int)humidity);
  } else {
    display.print("--");
  }

  display.setTextSize(1);
  display.setCursor(108, 53);
  display.print("%");

  display.display();
}


// =====================================
// SCREEN 2: MQ135
// =====================================

void screenTwo() {

  display.clearDisplay();

  drawHeader();

  display.setTextSize(1);
  display.setCursor(4, 19);
  display.print("MQ-135 AIR SENSOR");

  drawAirflow(5, 34);

  char valueText[6];

  snprintf(
    valueText,
    sizeof(valueText),
    "%d",
    gasValue
  );

  display.setTextSize(2);

  int16_t x1, y1;
  uint16_t w, h;

  display.getTextBounds(
    valueText, 0, 0,
    &x1, &y1, &w, &h
  );

  int valueX = (128 - (int)w) / 2 - x1;

  display.setCursor(valueX, 34);
  display.print(valueText);

  display.setTextSize(1);
  display.setCursor(44, 53);
  display.print("RAW VALUE");

  display.drawLine(0, 61, 127, 61, WHITE);

  display.setCursor(4, 54);

  if (gasAlert) {
    display.print("ALERT");
  } else {
    display.print("NORMAL");
  }

  display.display();
}


// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(9600);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BUZZER, LOW);

  Wire.begin(D2, D1);

  dht.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {

    Serial.println("OLED ERROR");

    while (true) {
      delay(100);
    }
  }

  display.clearDisplay();
  display.display();

  startupScreen();

  Serial.println("Connecting to Blynk...");

  // CONNECT TO HOTSPOT AND BLYNK
  Blynk.begin(
    BLYNK_AUTH_TOKEN,
    ssid,
    pass
  );

  Serial.println("Blynk connected!");

  readSensors();

  lastSensorRead = millis();
  lastScreenChange = millis();
  lastDisplayUpdate = millis();
}


// =====================================
// MAIN LOOP
// =====================================

void loop() {

  Blynk.run();

  unsigned long now = millis();

  // SENSOR UPDATE

  if (now - lastSensorRead >= SENSOR_INTERVAL) {

    lastSensorRead = now;
    readSensors();
  }

  // SCREEN CHANGE

  if (now - lastScreenChange >= SCREEN_INTERVAL) {

    lastScreenChange = now;

    currentScreen = (currentScreen + 1) % 2;
  }

  // DISPLAY UPDATE

  if (now - lastDisplayUpdate >= DISPLAY_INTERVAL) {

    lastDisplayUpdate = now;

    liveBlink = !liveBlink;

    if (currentScreen == 0) {
      screenOne();
    } else {
      screenTwo();
    }
  }

  yield();
}