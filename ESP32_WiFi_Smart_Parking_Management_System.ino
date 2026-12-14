
#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>

// ---------------- Wi-Fi Settings ----------------
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// ---------------- Pin Definitions ----------------
#define ENTRY_IR_PIN 32
#define SLOT1_IR_PIN 34
#define SLOT2_IR_PIN 35

#define SERVO_PIN 18
#define RED_LED_PIN 25
#define GREEN_LED_PIN 26
#define BUZZER_PIN 27

// ---------------- Sensor Logic ----------------
// Most IR obstacle modules output LOW when an
// object is detected. Change to HIGH if required.
#define OBJECT_DETECTED LOW

// ---------------- Servo Settings ----------------
#define BARRIER_CLOSED 0
#define BARRIER_OPEN 90

const unsigned long BARRIER_OPEN_TIME = 2500;

// ---------------- Buzzer Settings ----------------
const unsigned long BUZZER_TIME = 600;

// ---------------- Wi-Fi Server ----------------
WebServer server(80);

// ---------------- Servo ----------------
Servo barrierServo;

// ---------------- Parking Variables ----------------
bool slot1Occupied = false;
bool slot2Occupied = false;

bool entryTriggered = false;
bool barrierIsOpen = false;
bool buzzerActive = false;

unsigned long barrierOpenTime = 0;
unsigned long buzzerStartTime = 0;

int occupiedSlots = 0;
int availableSlots = 2;

// ---------------- Sensor Reading ----------------

bool isObjectDetected(int pin) {
  return digitalRead(pin) == OBJECT_DETECTED;
}

void updateParkingStatus() {

  slot1Occupied = isObjectDetected(SLOT1_IR_PIN);
  slot2Occupied = isObjectDetected(SLOT2_IR_PIN);

  occupiedSlots = 0;

  if (slot1Occupied) {
    occupiedSlots++;
  }

  if (slot2Occupied) {
    occupiedSlots++;
  }

  availableSlots = 2 - occupiedSlots;

  // Parking availability indicators
  if (availableSlots > 0) {
    digitalWrite(GREEN_LED_PIN, HIGH);
    digitalWrite(RED_LED_PIN, LOW);
  }
  else {
    digitalWrite(GREEN_LED_PIN, LOW);
    digitalWrite(RED_LED_PIN, HIGH);
  }
}

// ---------------- Buzzer Control ----------------

void startBuzzer() {
  digitalWrite(BUZZER_PIN, HIGH);
  buzzerActive = true;
  buzzerStartTime = millis();
}

void updateBuzzer() {

  if (buzzerActive &&
      millis() - buzzerStartTime >= BUZZER_TIME) {

    digitalWrite(BUZZER_PIN, LOW);
    buzzerActive = false;
  }
}

// ---------------- Barrier Control ----------------

void openBarrier() {

  barrierServo.write(BARRIER_OPEN);

  barrierIsOpen = true;
  barrierOpenTime = millis();

  Serial.println("Barrier OPENED");
}

void closeBarrier() {

  barrierServo.write(BARRIER_CLOSED);

  barrierIsOpen = false;

  Serial.println("Barrier CLOSED");
}

void handleEntry() {

  bool vehicleAtEntry = isObjectDetected(ENTRY_IR_PIN);

  // Trigger only once while the vehicle remains
  // in front of the entry sensor.
  if (vehicleAtEntry && !entryTriggered) {

    entryTriggered = true;

    updateParkingStatus();

    if (availableSlots > 0) {
      Serial.println("Parking available");
      openBarrier();
    }
    else {
      Serial.println("Parking FULL");
      startBuzzer();
    }
  }

  // Rearm after the entry sensor becomes clear.
  if (!vehicleAtEntry) {
    entryTriggered = false;
  }
}

// ---------------- Automatic Updates ----------------

void updateBarrier() {

  if (barrierIsOpen &&
      millis() - barrierOpenTime >= BARRIER_OPEN_TIME) {

    closeBarrier();
  }
}

// ---------------- Web Dashboard ----------------

const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">

<title>Rajan Robotics Smart Parking</title>

<style>
body {
  font-family: Arial, sans-serif;
  background: #101820;
  color: white;
  text-align: center;
  padding: 15px;
  margin: 0;
}

.container {
  max-width: 450px;
  margin: auto;
  background: #1e2b38;
  padding: 20px;
  border-radius: 16px;
}

h2 {
  color: #ff4545;
}

.grid {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 12px;
  margin-top: 20px;
}

.card {
  background: #263c50;
  padding: 20px 8px;
  border-radius: 12px;
}

.value {
  font-size: 28px;
  font-weight: bold;
  margin-top: 10px;
}

.free {
  color: #39df83;
}

.occupied {
  color: #ff5555;
}

.status {
  background: #263c50;
  padding: 15px;
  margin-top: 15px;
  border-radius: 10px;
  font-weight: bold;
}

.footer {
  color: #aaaaaa;
  font-size: 13px;
  margin-top: 20px;
}
</style>
</head>

<body>

<div class="container">

<h2>RAJAN ROBOTICS</h2>
<h3>Smart Parking Management System</h3>

<p>Live Parking Status</p>

<div class="grid">

  <div class="card">
    <div>Parking Slot 1</div>
    <div class="value" id="slot1">--</div>
  </div>

  <div class="card">
    <div>Parking Slot 2</div>
    <div class="value" id="slot2">--</div>
  </div>

  <div class="card">
    <div>Occupied Slots</div>
    <div class="value" id="occupied">--</div>
  </div>

  <div class="card">
    <div>Available Slots</div>
    <div class="value free" id="available">--</div>
  </div>

</div>

<div class="status">
  Barrier Status: <span id="barrier">--</span>
</div>

<div class="status">
  Parking Status: <span id="parking">--</span>
</div>

<p id="updated">Connecting...</p>

<div class="footer">
Vision to Reality<br>
Rajan Robotics
</div>

</div>

<script>

async function updateDashboard() {

  try {

    const response = await fetch('/data', {
      cache: 'no-store'
    });

    if (!response.ok) {
      throw new Error('Server error');
    }

    const data = await response.json();

    const slot1 = document.getElementById('slot1');
    const slot2 = document.getElementById('slot2');

    slot1.innerText =
      data.slot1 ? 'OCCUPIED' : 'FREE';

    slot2.innerText =
      data.slot2 ? 'OCCUPIED' : 'FREE';

    slot1.className =
      'value ' + (data.slot1 ? 'occupied' : 'free');

    slot2.className =
      'value ' + (data.slot2 ? 'occupied' : 'free');

    document.getElementById('occupied').innerText =
      data.occupied;

    document.getElementById('available').innerText =
      data.available;

    document.getElementById('barrier').innerText =
      data.barrier ? 'OPEN' : 'CLOSED';

    document.getElementById('parking').innerText =
      data.available > 0 ? 'SPACE AVAILABLE' : 'PARKING FULL';

    document.getElementById('parking').style.color =
      data.available > 0 ? '#39df83' : '#ff5555';

    document.getElementById('updated').innerText =
      'Last updated: ' + new Date().toLocaleTimeString();

  }
  catch(error) {

    document.getElementById('updated').innerText =
      'Connection lost. Reconnecting...';

  }
}

updateDashboard();

setInterval(updateDashboard, 1000);

</script>

</body>
</html>
)rawliteral";

// ---------------- Web Server Handlers ----------------

void handleRoot() {

  server.send_P(200, "text/html", webpage);
}

void handleData() {

  updateParkingStatus();

  String json = "{";

  json += "\"slot1\":";
  json += (slot1Occupied ? "true" : "false");

  json += ",\"slot2\":";
  json += (slot2Occupied ? "true" : "false");

  json += ",\"occupied\":";
  json += String(occupiedSlots);

  json += ",\"available\":";
  json += String(availableSlots);

  json += ",\"barrier\":";
  json += (barrierIsOpen ? "true" : "false");

  json += "}";

  server.send(200, "application/json", json);
}

// ---------------- Setup ----------------

void setup() {

  Serial.begin(115200);

  // Sensor pins
  pinMode(ENTRY_IR_PIN, INPUT);
  pinMode(SLOT1_IR_PIN, INPUT);
  pinMode(SLOT2_IR_PIN, INPUT);

  // Output pins
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  // Servo setup
  barrierServo.setPeriodHertz(50);
  barrierServo.attach(SERVO_PIN, 500, 2400);
  barrierServo.write(BARRIER_CLOSED);

  // Initial parking status
  updateParkingStatus();

  // Start Wi-Fi Access Point
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("RAJAN ROBOTICS");
  Serial.println("Smart Parking Management System");

  Serial.print("Wi-Fi SSID: ");
  Serial.println(ssid);

  Serial.print("Dashboard IP: ");
  Serial.println(WiFi.softAPIP());

  // Web server routes
  server.on("/", handleRoot);
  server.on("/data", handleData);

  server.begin();

  Serial.println("Web server started");
}

// ---------------- Main Loop ----------------

void loop() {

  server.handleClient();

  updateParkingStatus();

  handleEntry();

  updateBarrier();

  updateBuzzer();
}
