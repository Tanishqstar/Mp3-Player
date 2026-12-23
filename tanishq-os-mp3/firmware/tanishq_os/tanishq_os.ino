/*
 * Tanishq OS MP3 Player
 * Target: ESP32 WROOM-32 DevKit V1 (30-pin, USB Type-C)
 * Wokwi Simulation: https://wokwi.com/projects/458733317848013825
 */

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SD.h>
#include <SPI.h>
#include <Wire.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// --- PIN DEFINITIONS ---
#define CLK 32
#define DT 33
#define SW 25
#define VOL_UP 26
#define VOL_DN 27
#define POWER_BTN 14
#define MOTOR_PIN 4
#define SD_CS 5

// --- SYSTEM VARIABLES ---
int currentScreen =
    0; // 0=Menu, 1=Now Playing, 2=Settings, 3=Telemetry, 4=Library
int systemState = 1;

const int numMainItems = 4;
String mainItems[numMainItems] = {"Now Playing", "Playlists", "All Songs",
                                  "Settings"};
int mainIndex = 0;

const int numSettingsItems = 6;
String settingsItems[numSettingsItems] = {
    "Dark Mode", "Flip Screen", "Sys Stats", "Brightness", "Haptics", "Back"};
int settingsIndex = 0;

// --- SD CARD LIBRARY VARIABLES ---
const int MAX_SONGS = 30;
String songList[MAX_SONGS];
int totalSongs = 0;
int libraryIndex = 0;
bool sdCardReady = false;

int volume = 50;
int batteryPercentage = 87;
bool isDarkMode = false;
bool isFlipped = false;

// --- AUDIO PLAYBACK ENGINE ---
bool isPlaying = true;
int songCurrentSec = 45;
int songTotalSec = 215;
unsigned long lastSecondTick = 0;

// --- STATE & TIMER VARIABLES ---
int lastStateCLK;
unsigned long pwrPressStartTime = 0;
bool pwrHeld = false;
unsigned long buttonPressStartTime = 0;
bool buttonHeld = false;
unsigned long volumeDisplayTimer = 0;
bool showingVolumeBar = false;

unsigned long lastActivityTime = 0;
unsigned long lastSsTick = 0;
int ssX = 64, ssY = 32;
int ssDx = 2, ssDy = 2;

void setup() {
  Serial.begin(115200);

  pinMode(CLK, INPUT_PULLUP);
  pinMode(DT, INPUT_PULLUP);
  pinMode(SW, INPUT_PULLUP);
  pinMode(VOL_UP, INPUT_PULLUP);
  pinMode(VOL_DN, INPUT_PULLUP);
  pinMode(POWER_BTN, INPUT_PULLUP);
  pinMode(MOTOR_PIN, OUTPUT);

  lastStateCLK = digitalRead(CLK);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;)
      ;
  }

  // Try to initialize SD Card, but don't freeze if it fails!
  if (SD.begin(SD_CS)) {
    sdCardReady = true;
  } else {
    sdCardReady = false;
  }

  loadSongs(); // Call our new smart loading function

  playBootAnimation();
  lastActivityTime = millis();
  updateScreen();
}

// --- SMART FILE SYSTEM LOGIC (MOCKING ENABLED) ---
void loadSongs() {
  totalSongs = 0;

  if (sdCardReady) {
    File root = SD.open("/");
    if (root) {
      File file = root.openNextFile();
      while (file && totalSongs < MAX_SONGS) {
        if (!file.isDirectory()) {
          String fileName = String(file.name());
          if (fileName.indexOf(".system") == -1 &&
              fileName.indexOf("boot.py") == -1) {
            songList[totalSongs] = fileName;
            totalSongs++;
          }
        }
        file = root.openNextFile();
      }
    }
  }

  // THE WOKWI PAYWALL HACK:
  // If the physical card failed or is empty, instantly generate fake files to
  // test the UI!
  if (totalSongs == 0) {
    String fakeArtists[] = {"Daft Punk", "The Weeknd", "Linkin Park",
                            "Coldplay", "Eminem"};
    for (int i = 0; i < 25; i++) {
      songList[i] = fakeArtists[i % 5] + " - Track " + String(i + 1) + ".mp3";
    }
    totalSongs = 25; // We now have 25 fake songs to scroll through!
  }
}

void loop() {
  // 0. LIVE MUSIC TICKER
  if (isPlaying && currentScreen == 1) {
    if (millis() - lastSecondTick >= 1000) {
      lastSecondTick = millis();
      songCurrentSec++;
      if (songCurrentSec > songTotalSec) {
        songCurrentSec = 0;
        isPlaying = false;
      }
      if (systemState == 1)
        updateScreen();
    }
  }

  int currentStateCLK = digitalRead(CLK);
  int currentStateDT = digitalRead(DT);
  bool encoderMoved =
      (currentStateCLK != lastStateCLK && currentStateCLK == LOW);

  // 1. WAKE-UP INTERCEPTOR
  if (digitalRead(POWER_BTN) == LOW || digitalRead(VOL_UP) == LOW ||
      digitalRead(VOL_DN) == LOW || digitalRead(SW) == LOW || encoderMoved) {
    if (systemState == 3 || systemState == 2) {
      systemState = 1;
      lastActivityTime = millis();
      lastStateCLK = currentStateCLK;
      updateScreen();
      delay(250);
      return;
    }
    lastActivityTime = millis();
  }

  if (systemState == 1 && (millis() - lastActivityTime > 15000)) {
    systemState = 3;
    display.clearDisplay();
    display.display();
  }

  if (systemState == 3) {
    if (millis() - lastSsTick > 40) {
      lastSsTick = millis();
      display.clearDisplay();
      ssX += ssDx;
      ssY += ssDy;
      if (ssX <= 0 || ssX >= 118)
        ssDx = -ssDx;
      if (ssY <= 0 || ssY >= 54)
        ssDy = -ssDy;
      display.drawRect(ssX, ssY, 10, 10, WHITE);
      display.fillRect(ssX + 2, ssY + 2, 6, 6, WHITE);
      display.display();
    }
    return;
  }

  int pwrState = digitalRead(POWER_BTN);
  if (pwrState == LOW && pwrPressStartTime == 0) {
    pwrPressStartTime = millis();
    pwrHeld = false;
  }
  if (pwrState == LOW && pwrPressStartTime > 0 &&
      (millis() - pwrPressStartTime > 1000) && !pwrHeld) {
    pwrHeld = true;
    triggerHaptic();
    if (systemState == 1) {
      systemState = 0;
      playShutdownAnimation();
    } else if (systemState == 0) {
      systemState = 1;
      playBootAnimation();
      updateScreen();
    }
  }
  if (pwrState == HIGH && pwrPressStartTime > 0) {
    if (!pwrHeld && (millis() - pwrPressStartTime > 50)) {
      triggerHaptic();
      if (systemState == 1) {
        systemState = 2;
        display.clearDisplay();
        display.display();
      }
    }
    pwrPressStartTime = 0;
  }

  if (systemState != 1)
    return;

  if (showingVolumeBar && millis() - volumeDisplayTimer > 2000) {
    showingVolumeBar = false;
    updateScreen();
  }

  if (digitalRead(VOL_UP) == LOW && millis() - buttonPressStartTime > 150) {
    if (volume < 100)
      volume += 5;
    triggerHaptic();
    buttonPressStartTime = millis();
    volumeDisplayTimer = millis();
    showingVolumeBar = true;
    updateScreen();
  }
  if (digitalRead(VOL_DN) == LOW && millis() - buttonPressStartTime > 150) {
    if (volume > 0)
      volume -= 5;
    triggerHaptic();
    buttonPressStartTime = millis();
    volumeDisplayTimer = millis();
    showingVolumeBar = true;
    updateScreen();
  }

  // ROTARY SCROLLING
  if (encoderMoved && !showingVolumeBar) {
    if (currentStateDT == HIGH) {
      if (currentScreen == 0) {
        mainIndex = (mainIndex + 1) % numMainItems;
      } else if (currentScreen == 2) {
        settingsIndex = (settingsIndex + 1) % numSettingsItems;
      } else if (currentScreen == 4) {
        libraryIndex = (libraryIndex + 1) % totalSongs;
      }
    } else {
      if (currentScreen == 0) {
        mainIndex--;
        if (mainIndex < 0)
          mainIndex = numMainItems - 1;
      } else if (currentScreen == 2) {
        settingsIndex--;
        if (settingsIndex < 0)
          settingsIndex = numSettingsItems - 1;
      } else if (currentScreen == 4) {
        libraryIndex--;
        if (libraryIndex < 0)
          libraryIndex = totalSongs - 1;
      }
    }
    triggerHaptic();
    updateScreen();
  }
  lastStateCLK = currentStateCLK;

  // ENCODER CLICK
  int swState = digitalRead(SW);
  if (swState == LOW && buttonPressStartTime == 0) {
    buttonPressStartTime = millis();
    buttonHeld = false;
  }

  if (swState == LOW && buttonPressStartTime > 0 &&
      (millis() - buttonPressStartTime > 1000) && !buttonHeld) {
    buttonHeld = true;
    triggerHaptic();
    if (currentScreen != 0) {
      currentScreen = 0;
      updateScreen();
    }
  }

  if (swState == HIGH && buttonPressStartTime > 0) {
    if (!buttonHeld && (millis() - buttonPressStartTime > 50)) {
      triggerHaptic();

      if (currentScreen == 0) {
        if (mainIndex == 0)
          currentScreen = 1;
        else if (mainIndex == 2)
          currentScreen = 4; // Open Library
        else if (mainIndex == 3)
          currentScreen = 2;
        else
          showSelection(mainItems[mainIndex]);
      } else if (currentScreen == 1) {
        isPlaying = !isPlaying;
        lastSecondTick = millis();
      } else if (currentScreen == 2) {
        if (settingsIndex == 0) {
          isDarkMode = !isDarkMode;
          display.invertDisplay(isDarkMode);
        } else if (settingsIndex == 1) {
          isFlipped = !isFlipped;
          display.setRotation(isFlipped ? 2 : 0);
        } else if (settingsIndex == 2)
          currentScreen = 3;
        else if (settingsIndex == 5)
          currentScreen = 0;
        else
          showSelection(settingsItems[settingsIndex]);
      } else if (currentScreen == 3) {
        currentScreen = 2;
      } else if (currentScreen == 4) {
        // Clicking a song in the library changes the Now Playing screen!
        currentScreen = 1;
        songCurrentSec = 0; // Reset timer for new song
        isPlaying = true;
      }
      updateScreen();
    }
    buttonPressStartTime = 0;
  }
}

// --- HAPTIC FEEDBACK ENGINE ---
void triggerHaptic() {
  digitalWrite(MOTOR_PIN, HIGH);
  delay(25);
  digitalWrite(MOTOR_PIN, LOW);
}

// --- CRT ANIMATIONS ---
void playBootAnimation() {
  display.clearDisplay();
  display.drawPixel(64, 32, WHITE);
  display.display();
  delay(200);
  for (int i = 0; i <= 64; i += 8) {
    display.drawLine(64 - i, 32, 64 + i, 32, WHITE);
    display.display();
    delay(10);
  }
  for (int i = 0; i <= 32; i += 4) {
    display.clearDisplay();
    display.fillRect(0, 32 - i, 128, i * 2, WHITE);
    display.display();
    delay(10);
  }
  display.clearDisplay();
  display.fillRect(10, 22, 108, 20, WHITE);
  display.setTextSize(1);
  display.setTextColor(BLACK);
  display.setCursor(18, 28);
  display.print("TANISHQ OS v2.6.1");
  display.display();
  delay(1200);
  display.setTextColor(WHITE);
}

void playShutdownAnimation() {
  for (int i = 32; i > 0; i -= 4) {
    display.clearDisplay();
    display.fillRect(0, 32 - i, 128, i * 2, WHITE);
    display.display();
    delay(15);
  }
  for (int i = 64; i > 0; i -= 8) {
    display.clearDisplay();
    display.drawLine(64 - i, 32, 64 + i, 32, WHITE);
    display.display();
    delay(15);
  }
  display.clearDisplay();
  display.drawPixel(64, 32, WHITE);
  display.display();
  delay(300);
  display.clearDisplay();
  display.display();
}

// --- SCREEN ROUTING ---
void updateScreen() {
  if (currentScreen == 0)
    drawGenericMenu(mainItems, numMainItems, mainIndex);
  else if (currentScreen == 1)
    drawNowPlaying();
  else if (currentScreen == 2)
    drawGenericMenu(settingsItems, numSettingsItems, settingsIndex);
  else if (currentScreen == 3)
    drawTelemetry();
  else if (currentScreen == 4)
    drawGenericMenu(songList, totalSongs, libraryIndex);
}

// --- DISPLAY FUNCTIONS ---
void drawHeader() {
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.print("Tanishq");

  display.setCursor(105, 0);
  display.print(batteryPercentage);
  display.print("%");
  display.drawLine(0, 10, 128, 10, WHITE);
}

void drawGenericMenu(String items[], int numItems, int currIndex) {
  display.clearDisplay();
  drawHeader();

  int visibleItems = 4;
  int viewPortStart = max(0, currIndex - 1);
  if (viewPortStart + visibleItems > numItems) {
    viewPortStart = max(0, numItems - visibleItems);
  }

  for (int i = 0; i < visibleItems; i++) {
    int actualIdx = viewPortStart + i;
    if (actualIdx >= numItems)
      break;

    int yPos = 14 + (i * 12);

    String displayText = items[actualIdx];
    if (displayText.length() > 18) {
      displayText = displayText.substring(0, 16) + "..";
    }

    if (actualIdx == currIndex) {
      display.fillRect(0, yPos - 1, 120, 11, WHITE);
      display.setTextColor(BLACK, WHITE);
      display.setCursor(4, yPos);
      display.print(displayText);
      display.setTextColor(WHITE, BLACK);
    } else {
      display.setCursor(4, yPos);
      display.print(displayText);
    }
  }

  if (numItems > visibleItems) {
    display.drawFastVLine(126, 14, 48, WHITE);
    int barHeight = max(48 / numItems, 6);
    int barY = 14 + map(currIndex, 0, numItems - 1, 0, 48 - barHeight);
    display.fillRect(124, barY, 4, barHeight, WHITE);
  }

  drawVolumeOverlay();
  display.display();
}

void drawNowPlaying() {
  display.clearDisplay();
  drawHeader();

  // Dynamically grab the title of the song we selected in the Library!
  String song = songList[libraryIndex];
  if (song == "")
    song = "Demo Song.mp3"; // Fallback

  // Clean up the fake string just for display
  int dashIndex = song.indexOf("- ");
  String artist = "Unknown Artist";
  if (dashIndex > 0) {
    artist = song.substring(0, dashIndex);
    song = song.substring(dashIndex + 2);
  }

  // Truncate long song names on the Now Playing screen
  if (song.length() > 20)
    song = song.substring(0, 18) + "..";

  int songX = (128 - (song.length() * 6)) / 2;
  int artistX = (128 - ((artist.length() + 4) * 6)) / 2;

  display.setCursor(songX, 16);
  display.println(song);
  display.setCursor(artistX, 28);
  display.print("By: ");
  display.println(artist);

  if (isPlaying) {
    display.fillTriangle(58, 41, 58, 51, 68, 46, WHITE);
  } else {
    display.fillRect(58, 41, 3, 10, WHITE);
    display.fillRect(65, 41, 3, 10, WHITE);
  }

  display.drawRoundRect(28, 56, 72, 6, 3, WHITE);
  int fillWidth = map(songCurrentSec, 0, songTotalSec, 0, 68);
  display.fillRoundRect(30, 58, fillWidth, 2, 1, WHITE);

  int curMin = songCurrentSec / 60;
  int curSec = songCurrentSec % 60;
  display.setCursor(0, 56);
  display.print(curMin);
  display.print(":");
  if (curSec < 10)
    display.print("0");
  display.print(curSec);

  int totMin = songTotalSec / 60;
  int totSec = songTotalSec % 60;
  display.setCursor(104, 56);
  display.print(totMin);
  display.print(":");
  if (totSec < 10)
    display.print("0");
  display.print(totSec);

  drawVolumeOverlay();
  display.display();
}

void drawTelemetry() {
  display.clearDisplay();
  drawHeader();
  display.setCursor(20, 16);
  display.print("--- TELEMETRY ---");
  display.setCursor(0, 28);
  display.print("Uptime: ");
  display.print(millis() / 60000);
  display.print("m ");
  display.print((millis() / 1000) % 60);
  display.print("s");
  display.setCursor(0, 40);
  display.print("Free RAM: ");
  display.print(ESP.getFreeHeap() / 1024);
  display.print(" KB");
  display.setCursor(0, 52);
  display.print("Bat Volts: 3.7 V");
  display.display();
}

void drawVolumeOverlay() {
  if (showingVolumeBar) {
    display.fillRoundRect(14, 16, 100, 32, 4, BLACK);
    display.drawRoundRect(14, 16, 100, 32, 4, WHITE);
    display.fillRect(26, 26, 4, 6, WHITE);
    display.fillTriangle(30, 29, 34, 23, 34, 35, WHITE);
    display.drawLine(37, 25, 37, 33, WHITE);
    display.drawLine(40, 27, 40, 31, WHITE);
    display.setCursor(48, 25);
    display.print("Volume");
    display.drawRoundRect(19, 40, 90, 6, 2, WHITE);
    int fillWidth = map(volume, 0, 100, 0, 86);
    display.fillRoundRect(21, 42, fillWidth, 2, 1, WHITE);
  }
}

void showSelection(String itemName) {
  display.clearDisplay();
  display.setCursor(10, 25);
  display.setTextSize(1);
  display.print("Action:");
  display.setCursor(10, 40);
  display.print(itemName);
  display.display();
  delay(800);
  updateScreen();
}