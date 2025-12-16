#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>
#include <ESPmDNS.h>

Servo servo;

//credentials
const char* ssid = "WIFINAME";
const char* password = "WIFIPASSWORD";

WebServer server(80);

// servo positions
int homePos = 110;
int onPos   = 90;
int offPos  = 70;

void moveServo(int angle) {
  servo.write(angle);
  delay(2000);
  servo.write(homePos);
}

// simple UI
void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>ESP32 Servo</title>
</head>

<body style="margin:0; height:100vh; display:flex; justify-content:center; align-items:center;
             font-family:sans-serif; text-align:center;">

<div>

<h2>Servo Control</h2>

<div style="display:flex; flex-direction:column; gap:40px; margin-top:40px;">

<button onclick="sendCmd('on')"
        style="width:300px; height:100px; font-size:40px; border-radius:20px;">
  ON
</button>

<button onclick="sendCmd('off')"
        style="width:300px; height:100px; font-size:40px; border-radius:20px;">
  OFF
</button>

<p id="status" style="font-size:24px; color:green;"></p>

</div>
</div>

<script>
function sendCmd(cmd) {
  const status = document.getElementById("status");
  status.style.color = "orange";
  status.innerHTML = "Processing.";

  fetch("/" + cmd)
    .then(res => res.text())
    .then(txt => {
      status.style.color = "green";
      status.innerHTML = txt;
    })
    .catch(() => {
      status.style.color = "red";
      status.innerHTML = "Greška!";
    });
}
</script>

</body>
</html>
)rawliteral";

  server.send(200, "text/html", html);
}

// servo actions
void handleOn() {
  moveServo(onPos);
  server.send(200, "text/plain", "TURNED ON");
}

void handleOff() {
  moveServo(offPos);
  server.send(200, "text/plain", "TURNED OFF");
}

void setup() {
  Serial.begin(115200);

  servo.attach(14);
  servo.write(homePos);
  delay(500);

  WiFi.begin(ssid, password);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  // configure mDNS
  if (MDNS.begin("esp-servo")) {
    Serial.println("Open: http://esp-servo.local");
  }

  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);

  server.begin();
}

void loop() {
  server.handleClient();
}
