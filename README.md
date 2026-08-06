# Smart-Hand-Sign-Glove
The Smart Sign Language Glove V2 translates gestures into spoken audio instantly. It replaces expensive flex sensors with a 5-bit binary touch sensor array, cutting costs by 95%. Powered by an ESP32, it hosts its own offline web server. Listeners connect via WiFi and use their native browser—no apps or internet required for true accessibility.

# ✋ Smart Sign Language Glove (V2)

Coimbatore Innovation Hackathon '26 Submission

👥 Team: IntelliX Titans

Jayachandiran S - Hardware/Firmware Development

John Stewartsson J R - Hardware/Firmware Development

Joshua Miracle J - Sensor Integration and Testing

Mahalakshmi P - HTML,CSS,JAVA Coder

Narmathakavi C S - 3D Integration and Hardware Design

# 🚀 Project Overview

The Smart Sign Language Glove V2 translates gestures into spoken audio instantly. It replaces expensive flex sensors with a 5-bit binary touch sensor array, cutting costs by 95%. Powered by an ESP32, it hosts its own offline web server. Listeners connect via WiFi and use their native browser—no apps or internet required for true accessibility.

# ✨ Key Innovations

Zero-Install (App-Free): The glove acts as an independent localized web server (SoftAP). The listener uses their smartphone's native browser to receive translations. No app downloads required.

Offline Edge Computing: Functions completely without cellular data or internet. Uses the browser's native HTML5 Web Speech API for Text-to-Speech (TTS).

The 5-Bit Binary System: By utilizing 5 capacitive touch sensors, the glove maps $2^5 - 1 = 31$ unique mathematical combinations, perfectly accommodating the English alphabet and typing commands.

Cost-Effective Design: Swapping traditional $15 flex sensors for $0.20 TTP223 capacitive touch sensors brings the total hardware build cost to under ₹1,500.

# 🛠️ Hardware & Components

Microcontroller: ESP32 (WROOM-32 / C3 SuperMini)

Input Sensors: 5x TTP223 Capacitive Touch Sensors

Power: 3.7V LiPo Battery with TP4056 Type-C Charging Module

Base: Standard lightweight nylon/cotton glove

# 💻 Software & Technologies Used

Firmware: C++ (Arduino IDE)

Web Server: ESPAsyncWebServer, AJAX Polling (Fetch API)

Frontend: HTML, CSS, JavaScript (Embedded in ESP32 Flash via PROGMEM)

Audio Synthesis: Native JavaScript speechSynthesis API

# 🔌 Quick Start & How to Use

Power On: Flip the battery switch to turn on the ESP32.

Connect: On any smartphone or laptop, go to WiFi settings and connect to the SmartGlove_3D network (Password: Sine#5567).

Open Dashboard: Open Google Chrome or Safari and navigate to http://192.168.4.1.

Initialize: Click the "Start Presentation" button on the screen to unlock the native audio speakers.

Sign: Touch specific finger combinations together (e.g., Thumb + Index = 24). The system calculates the binary ID, instantly sends it to the web app, and speaks the translated letter or word aloud.

Built with passion for bridging communication barriers through affordable tech.
