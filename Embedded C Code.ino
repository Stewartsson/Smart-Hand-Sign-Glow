#include <WiFi.h>
#include <WebServer.h>

// Touch Sensor Pins (ESP32 Dev Kit V1)
const int PIN_PINKY  = 13; // Bit 0
const int PIN_RING   = 14; // Bit 1
const int PIN_MIDDLE = 25; // Bit 2
const int PIN_INDEX  = 26; // Bit 3
const int PIN_THUMB  = 27; // Bit 4

// Network Credentials
const char* ssid = "SmartGlove_3D";
const char* password = "Sine#5567";

WebServer server(80);
String latestGesture = "";

// The BOOT button on standard ESP32 Dev Kit V1 is hardwired to GPIO 0
const int BOOT_BUTTON = 0; 
bool lastBootState = HIGH;

// Logic and Debouncing variables
uint8_t currentTouchState = 0;
uint8_t lastTouchState = 0;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 150; 
bool gestureTriggered = false;

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
    <title>Smart Sign Debug Dashboard</title>
    <style>
        body { font-family: 'Segoe UI', sans-serif; background: #0f172a; color: white; margin: 0; padding: 20px; display: flex; flex-direction: column; height: 100vh; box-sizing: border-box; }
        h1 { color: #38bdf8; font-size: 32px; text-align: center; margin-top: 0; }
        .status { padding: 10px 20px; border-radius: 8px; background: rgba(16, 185, 129, 0.2); color: #10b981; border: 1px solid #10b981; font-weight: bold; text-align: center; margin-bottom: 20px; }
        
        #current-word { font-size: 100px; font-weight: 800; color: #38bdf8; text-align: center; margin: auto 0; text-shadow: 0 0 20px rgba(56, 189, 248, 0.4); }
        #sentence-builder { font-size: 32px; color: #e2e8f0; min-height: 100px; border-top: 2px dashed #475569; padding-top: 20px; text-align: center; }
        
        /* The Overlay that was freezing */
        #unlock-overlay { position: fixed; top: 0; left: 0; width: 100vw; height: 100vh; background: rgba(15,23,42,0.98); display: flex; flex-direction: column; justify-content: center; align-items: center; z-index: 100; }
        #unlock-overlay h2 { font-size: 32px; text-align: center; margin-bottom: 30px; }
        #unlock-overlay button { padding: 20px 40px; font-size: 24px; background: #10b981; color: white; border: none; border-radius: 10px; cursor: pointer; box-shadow: 0 4px 15px rgba(16, 185, 129, 0.4); }
        #unlock-overlay button:active { background: #059669; transform: scale(0.95); }
    </style>
</head>
<body>
    <div id="unlock-overlay">
        <h2>Smart Glove Ready</h2>
        <!-- Added ontouchstart for guaranteed mobile clicking -->
        <button onclick="startApp()" ontouchstart="startApp()">Start Presentation</button>
    </div>

    <h1>🎙️ Smart Sign Glove</h1>
    <div id="connection-status" class="status">● System Active</div>
    
    <div id="current-word">...</div>
    <div id="sentence-builder"></div>

    <script>
        const dict = { 1:"A", 2:"B", 3:"C", 4:"D", 5:"E", 6:"F", 7:"G", 8:"H", 9:"I", 10:"J", 11:"K", 12:"L", 13:"M", 14:"N", 15:"O", 16:"P", 17:"Q", 18:"R", 19:"S", 20:"T", 21:"U", 22:"V", 23:"W", 24:"X", 25:"Y", 26:"Z", 27:"[SPACE]" };
        let sentence = "";
        let isPolling = false;

        function startApp() {
            // Instantly hide the overlay
            document.getElementById('unlock-overlay').style.display = 'none';
            
            // Unlock the voice
            if ('speechSynthesis' in window) {
                window.speechSynthesis.speak(new SpeechSynthesisUtterance("System Connected")); 
            }
            
            // Start listening to the ESP32
            if(!isPolling) {
                isPolling = true;
                setInterval(fetchData, 200); 
            }
        }

        async function fetchData() {
            try {
                const response = await fetch('/data');
                const data = await response.text();
                if (data && data !== "") processGesture(data);
            } catch (error) { 
                // Ignore network drops silently
            }
        }

        function processGesture(gestureId) {
            let comboId = parseInt(gestureId);
            let word = dict[comboId];
            
            if (word) {
                document.getElementById("current-word").innerText = word;
                
                if(word === "[SPACE]") {
                    sentence += " ";
                } else {
                    sentence += word;
                    if ('speechSynthesis' in window) {
                        window.speechSynthesis.speak(new SpeechSynthesisUtterance(word));
                    }
                }
                document.getElementById("sentence-builder").innerText = sentence;
            }
        }
    </script>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);
  
  pinMode(PIN_PINKY, INPUT); 
  pinMode(PIN_RING, INPUT); 
  pinMode(PIN_MIDDLE, INPUT); 
  pinMode(PIN_INDEX, INPUT); 
  pinMode(PIN_THUMB, INPUT); 
  pinMode(BOOT_BUTTON, INPUT_PULLUP);

  WiFi.softAP(ssid, password);
  
  delay(100); 
  Serial.println("\n=======================================");
  Serial.println("🚀 SMART GLOVE SYSTEM ONLINE");
  Serial.print("📶 WiFi: "); Serial.println(ssid);
  Serial.print("🔑 Pass: "); Serial.println(password);
  Serial.print("🌐 IP:   "); Serial.println(WiFi.softAPIP());
  Serial.println("=======================================\n");
  
  server.on("/", []() { 
      server.send(200, "text/html", index_html); 
  });

  server.on("/data", []() {
      server.send(200, "text/plain", latestGesture);
      latestGesture = ""; 
  });
  
  server.begin();
}

void loop() {
  server.handleClient();
  
  // --- BOOT BUTTON LOGIC ---
  bool currentBootState = digitalRead(BOOT_BUTTON);
  if (currentBootState == LOW && lastBootState == HIGH) {
      Serial.println();
      Serial.print("Dashboard IP: ");
      Serial.println(WiFi.softAPIP());
      delay(200); 
  }
  lastBootState = currentBootState;
  
  // --- READ SENSORS ---
  uint8_t reading = (digitalRead(PIN_THUMB) << 4) | 
                    (digitalRead(PIN_INDEX) << 3) | 
                    (digitalRead(PIN_MIDDLE) << 2) | 
                    (digitalRead(PIN_RING) << 1) | 
                    digitalRead(PIN_PINKY);

  if (reading != lastTouchState) { 
      lastDebounceTime = millis(); 
      gestureTriggered = false; 
  }
  
  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading > 0 && !gestureTriggered) {
        latestGesture = String(reading);
        gestureTriggered = true; 
        
        // --- PRINT DIRECTLY TO SERIAL MONITOR ---
        if (reading >= 1 && reading <= 26) {
            char letter = 'A' + (reading - 1);
            Serial.print("Alphabet Detected: ");
            Serial.println(letter);
        } else {
            Serial.print("Command ID: ");
            Serial.println(reading);
        }
    }
  }
  
  lastTouchState = reading;
  delay(10); 
}
