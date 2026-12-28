#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
// Set to 1 for a BME280 breakout (including in simulators that offer it).
#define USE_BME280 1
#if USE_BME280
#include <Adafruit_BME280.h>
#else
#include <Adafruit_SHT4x.h>
#endif
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <time.h>

static const char ROOT_CA[] = R"PEM(-----BEGIN CERTIFICATE-----
MIIFazCCA1OgAwIBAgIRAIIQz7DSQONZRGPgu2OCiwAwDQYJKoZIhvcNAQELBQAwTzELMAkGA1UE
BhMCVVMxKTAnBgNVBAoTIEludGVybmV0IFNlY3VyaXR5IFJlc2VhcmNoIEdyb3VwMRUwEwYDVQQD
EwxJU1JHIFJvb3QgWDEwHhcNMTUwNjA0MTEwNDM4WhcNMzUwNjA0MTEwNDM4WjBPMQswCQYDVQQG
EwJVUzEpMCcGA1UEChMgSW50ZXJuZXQgU2VjdXJpdHkgUmVzZWFyY2ggR3JvdXAxFTATBgNVBAMT
DElTUkcgUm9vdCBYMTCCAiIwDQYJKoZIhvcNAQEBBQADggIPADCCAgoCggIBAK3oJHP0FDfzm54r
Vygch77ct984kIxuPOZXoHj3dcKi/vVqbvYATyjb3miGbESTtrFj/RQSa78f0uoxmyF+0TM8ukj1
3Xnfs7j/EvEhmkvBioZxaUpmZmyPfjxwv60pIgbz5MDmgK7iS4+3mX6UA5/TR5d8mUgjU+g4rk8K
b4Mu0UlXjIB0ttov0DiNewNwIRt18jA8+o+u3dpjq+sWT8KOEUt+zwvo/7V3LvSye0rgTBIlDHCN
Aymg4VMk7BPZ7hm/ELNKjD+Jo2FR3qyHB5T0Y3HsLuJvW5iB4YlcNHlsdu87kGJ55tukmi8mxdAQ
4Q7e2RCOFvu396j3x+UCB5iPNgiV5+I3lg02dZ77DnKxHZu8A/lJBdiB3QW0KtZB6awBdpUKD9jf
1b0SHzUvKBds0pjBqAlkd25HN7rOrFleaJ1/ctaJxQZBKT5ZPt0m9STJEadao0xAH0ahmbWnOlFu
hjuefXKnEgV4We0+UXgVCwOPjdAvBbI+e0ocS3MFEvzG6uBQE3xDk3SzynTnjh8BCNAw1FtxNrQH
usEwMFxIt4I7mKZ9YIqioymCzLq9gwQbooMDQaHWBfEbwrbwqHyGO0aoSCqI3Haadr8faqU9GY/r
OPNk3sgrDQoo//fb4hVC1CLQJ13hef4Y53CIrU7m2Ys6xt0nUW7/vGT1M0NPAgMBAAGjQjBAMA4G
A1UdDwEB/wQEAwIBBjAPBgNVHRMBAf8EBTADAQH/MB0GA1UdDgQWBBR5tFnme7bl5AFzgAiIyBpY
9umbbjANBgkqhkiG9w0BAQsFAAOCAgEAVR9YqbyyqFDQDLHYGmkgJykIrGF1XIpu+ILlaS/V9lZL
ubhzEFnTIZd+50xx+7LSYK05qAvqFyFWhfFQDlnrzuBZ6brJFe+GnY+EgPbk6ZGQ3BebYhtF8GaV
0nxvwuo77x/Py9auJ/GpsMiu/X1+mvoiBOv/2X/qkSsisRcOj/KKNFtY2PwByVS5uCbMiogziUwt
hDyC3+6WVwW6LLv3xLfHTjuCvjHIInNzktHCgKQ5ORAzI4JMPJ+GslWYHb4phowim57iaztXOoJw
TdwJx4nLCgdNbOhdjsnvzqvHu7UrTkXWStAmzOVyyghqpZXjFaH3pO3JLF+l+/+sKAIuvtd7u+Nx
e5AW0wdeRlN8NwdCjNPElpzVmbUq4JUagEiuTDkHzsxHpFKVK7q4+63SM1N95R1NbdWhscdCb+ZA
JzVcoyi3B43njTOQ5yOf+1CceWxG1bQVs5ZufpsMljq4Ui0/1lvh+wjChP4kqKOJ2qxq4RgqsahD
YVvTH9w7jXbyLeiNdd8XM2w9U/t7y0Ff/9yi0GE44Za4rF2LN9d11TPAmRGunUHBcnWEvgJBQl9n
JEiU0Zsnvgc/ubhPgXRR4Xq37Z0j4r7g1SgEEzwxA57demyPxgcYxn/eR44/KJ4EBs+lVDR3veyJ
m+kXQ99b21/+jh5Xos1AnX5iItreGCc=
-----END CERTIFICATE-----
)PEM";


// Set to 1..7 to enable features progressively.
#define STAGE 7
// Set to 1 for an active-low push button standing in for TTP223.
#define TOUCH_STANDIN 1
constexpr int TOUCH_PIN=4, PAGE_PIN=5, BUZZ_PIN=6;
constexpr int SDA_PIN=1, SCL_PIN=2;
constexpr uint8_t OLED_ADDR=0x3C;
Adafruit_SSD1306 frame(128,64,&Wire,-1);
#if USE_BME280
Adafruit_BME280 sensor;
#else
Adafruit_SHT4x sensor;
#endif
const char* moods[]={"neutral","happy","sad","sleepy","angry","surprised"};
const char* pages[]={"eyes","clock","weather","indoor","timer"};
int mood=0, page=0;
uint32_t lastFrame=0, blinkAt=0, glanceAt=0, countdownDeadline=0;
bool timerRunning=false, timerFinished=false, nightTest=false;
float gazeX=0,gazeY=0;
struct Button {
  int pin; bool raw=false,stable=false; uint32_t changed=0, pressed=0;
  explicit Button(int p):pin(p){}
  bool update(uint32_t now) {
    bool v=digitalRead(pin)==LOW;
    if(v!=raw){raw=v;changed=now;}
    if(v!=stable && now-changed>=30){stable=v;if(v) pressed=now;else return true;}
    return false;
  }
};
Button pb{PAGE_PIN};
void logState();
bool touchRaw=false,touchStable=false,haveTap=false;
uint32_t touchChanged=0,lastTap=0;
unsigned tapCount=0;
unsigned testRemaining=0;
uint32_t nextTestTap=0;
void registerTap(uint32_t now){
  tapCount=haveTap && now-lastTap<=600 ? min(tapCount+1,3u) : 1;
  lastTap=now;haveTap=true;
  mood=tapCount==1?1:tapCount==2?5:4;
  Serial.printf("Tap count: %u | ",tapCount);logState();
}
void updateTouch(uint32_t now){
  bool active=digitalRead(TOUCH_PIN)==(TOUCH_STANDIN?LOW:HIGH);
  if(active!=touchRaw){touchRaw=active;touchChanged=now;}
  if(active!=touchStable && now-touchChanged>=25){
    touchStable=active;
    if(active) registerTap(now);
  }
  if(testRemaining && (int32_t)(now-nextTestTap)>=0){
    registerTap(now);testRemaining--;nextTestTap=now+180;
  }
  if(haveTap && now-lastTap>=5000){
    haveTap=false;tapCount=0;mood=0;logState();
  }
}
struct Readings {float temp=0,hum=0,out=0; bool indoor=false,weather=false;};
Readings readings;
portMUX_TYPE dataMux=portMUX_INITIALIZER_UNLOCKED;
void publishIndoor(float t,float h,bool ok){
  portENTER_CRITICAL(&dataMux); readings.temp=t;readings.hum=h;readings.indoor=ok;portEXIT_CRITICAL(&dataMux);
}
void networkAndSensor(void*) {
  bool sensorOK=false;
  if(STAGE>=5) {
#if USE_BME280
    sensorOK=sensor.begin(0x76) || sensor.begin(0x77);
#else
    sensorOK=sensor.begin();
#endif
  }
  uint32_t lastSense=0,lastWeather=0,weatherInterval=15000; bool firstSense=true, firstWeather=true;
  for(;;){
    uint32_t now=millis();
    if(STAGE>=5 && (firstSense || now-lastSense>=5000)){
      firstSense=false;lastSense=now;
      if(sensorOK){
#if USE_BME280
        publishIndoor(sensor.readTemperature(),sensor.readHumidity(),true);
#else
        sensors_event_t h,t;bool ok=sensor.getEvent(&h,&t);publishIndoor(t.temperature,h.relative_humidity,ok);
#endif
      }
    }
    if(STAGE>=4 && WiFi.status()==WL_CONNECTED && time(nullptr)>1700000000 && (firstWeather || now-lastWeather>=weatherInterval)){
      firstWeather=false;lastWeather=now;
      WiFiClientSecure client; client.setCACert(ROOT_CA);
      HTTPClient http;
      http.setTimeout(8000);
      const char* url="https://api.open-meteo.com/v1/forecast?latitude=9.9252&longitude=78.1198&current=temperature_2m&timezone=Asia%2FKolkata";
      if(http.begin(client,url)){
        int code=http.GET();
        if(code==200){
          JsonDocument doc;
          if(!deserializeJson(doc,http.getString()) && doc["current"]["temperature_2m"].is<float>()){
            float t=doc["current"]["temperature_2m"];
            portENTER_CRITICAL(&dataMux);readings.out=t;readings.weather=true;portEXIT_CRITICAL(&dataMux);
            weatherInterval=600000;
          }
        }
        http.end();
      }
    }
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}
// Passive buzzer uses Arduino ESP32 tone/noTone, with a timed stop.
uint32_t beepUntil=0;
void beep(){tone(BUZZ_PIN,2000);beepUntil=millis()+350;}
void logState(){Serial.printf("Mood: %s | Page: %s\n",moods[mood],pages[page]);}
void eyes(uint32_t now,int m){
  const uint16_t white=SSD1306_WHITE, black=SSD1306_BLACK;
  if(now-glanceAt>1800){glanceAt=now;gazeX=random(-5,6);gazeY=random(-2,3);}
  if(now-blinkAt>3500) blinkAt=now;
  bool shut=(now-blinkAt)<160;
  for(int i=0;i<2;i++){
    int x=38+i*52,y=32;
    if(shut || m==3){frame.drawLine(x-16,y,x+16,y,white);frame.drawLine(x-13,y+1,x+13,y+1,white);continue;}
    int ry=m==5?17:13;
    frame.fillRoundRect(x-17,y-ry,34,2*ry,13,white);
    int px=x+(int)gazeX,py=y+(int)gazeY;
    frame.fillCircle(px,py,6,black);frame.fillCircle(px+2,py-2,2,white);
    if(m==1) frame.fillTriangle(x-18,y+4,x+18,y+4,x,y+16,black);
    if(m==2) frame.fillTriangle(x-18,y-14,x+18,y-14,x+(i?9:-9),y-6,black);
    if(m==4) frame.fillTriangle(x-18,y-15,x+18,y-15,x+(i?-18:18),y-4,black);
  }
}
void label(const char* s,int y,int size){
  frame.setTextSize(size);frame.setTextColor(SSD1306_WHITE);
  int16_t x1,y1;uint16_t w,h;frame.getTextBounds(s,0,0,&x1,&y1,&w,&h);
  frame.setCursor((128-(int)w)/2,y);frame.print(s);
}
void render(uint32_t now){
  frame.clearDisplay();
  time_t t=time(nullptr);struct tm tmv{};localtime_r(&t,&tmv);
  bool timeOK=t>1700000000;
  if(page==0){
    int effective=mood;
    if(STAGE>=7 && mood==0 && (nightTest || (timeOK && (tmv.tm_hour>=23 || tmv.tm_hour<6)))) effective=3;
    eyes(now,effective);
  } else if(page==1){
    label("CLOCK",3,1);char b[16]="--:--:--";
    if(timeOK) strftime(b,sizeof(b),"%H:%M:%S",&tmv);
    label(b,24,2);label(timeOK?"Madurai IST":"Waiting for NTP",51,1);
  } else if(page==2){
    Readings r;portENTER_CRITICAL(&dataMux);r=readings;portEXIT_CRITICAL(&dataMux);
    label("MADURAI",3,1);char b[24];
    if(r.weather) snprintf(b,sizeof(b),"%.1f C",r.out);else snprintf(b,sizeof(b),"No weather");
    label(b,24,2);label("Open-Meteo",51,1);
  } else if(page==3){
    Readings r;portENTER_CRITICAL(&dataMux);r=readings;portEXIT_CRITICAL(&dataMux);
    label("INDOOR",3,1);char b[24];
    if(r.indoor){snprintf(b,sizeof(b),"%.1f C",r.temp);label(b,17,2);
      snprintf(b,sizeof(b),"%.1f %% RH",r.hum);label(b,40,2);}
    else label("No sensor",26,2);
  } else {
    uint32_t remaining=timerRunning && (int32_t)(countdownDeadline-now)>0 ? (countdownDeadline-now+999)/1000 : 0;
    if(!timerRunning && !timerFinished) remaining=60;
    char b[16];snprintf(b,sizeof(b),"%02lu:%02lu",(unsigned long)(remaining/60),(unsigned long)(remaining%60));
    label("COUNTDOWN",3,1);label(b,23,2);
    label(timerRunning?"Hold PAGE: cancel":timerFinished?"Done - hold PAGE":"Hold PAGE: start",51,1);
  }
  frame.display();
}
String line,ssid; bool awaitingPass=false;
void serialInput(){
  while(Serial.available()){
    char c=Serial.read();
    if(c=='\n'){
      line.trim();
      if(awaitingPass){WiFi.begin(ssid.c_str(),line.c_str());awaitingPass=false;line="";continue;}
      if(line.startsWith("wifi-open ") && STAGE>=3){WiFi.begin(line.substring(10).c_str(),"");}
      else if(line.startsWith("wifi ")){ssid=line.substring(5);awaitingPass=true;Serial.println("Enter password on next line, or blank for open network.");}
      else if(line=="test 1" || line=="test 2" || line=="test 4"){
        haveTap=false;tapCount=0;testRemaining=line.charAt(5)-'0';nextTestTap=millis();
      }
      else if(line=="timer" && STAGE>=6){page=4;countdownDeadline=millis()+60000;timerRunning=true;timerFinished=false;logState();}
      else if(line=="sleep" && STAGE>=2){mood=3;logState();}
      else if(line=="mood sad" && STAGE>=2){mood=2;haveTap=true;lastTap=millis();logState();}
      else if(line=="night" && STAGE>=7){nightTest=!nightTest;Serial.println(nightTest?"Night test on":"Night test off");}
      line="";
    } else if(c!='\r' && line.length()<128) line+=c;
  }
}
void setup(){
  Serial.begin(115200);pinMode(TOUCH_PIN,TOUCH_STANDIN?INPUT_PULLUP:INPUT);pinMode(PAGE_PIN,INPUT_PULLUP);
  pinMode(BUZZ_PIN,OUTPUT);
  Wire.begin(SDA_PIN,SCL_PIN);
  if(!frame.begin(SSD1306_SWITCHCAPVCC,OLED_ADDR,true,false)){Serial.println("OLED init failed");while(true) yield();}
  if(!frame.getBuffer()){Serial.println("Frame buffer allocation failed");while(true) yield();}
  if(STAGE>=3){WiFi.persistent(false);WiFi.mode(WIFI_STA);configTime(19800,0,"pool.ntp.org","time.nist.gov");Serial.println("Use serial: wifi NETWORK then password on next line.");}
  if(STAGE>=4 || STAGE>=5) xTaskCreatePinnedToCore(networkAndSensor,"readings",12288,nullptr,1,nullptr,0);
  randomSeed(micros());blinkAt=millis();glanceAt=millis();logState();
}
void loop(){
  uint32_t now=millis();serialInput();
  if(STAGE>=2) updateTouch(now);
  if(pb.update(now) && STAGE>=3){
    if(now-pb.pressed>=700 && page==4 && STAGE>=6){
      timerRunning=!timerRunning;timerFinished=false;if(timerRunning) countdownDeadline=now+60000;else noTone(BUZZ_PIN);
      Serial.println(timerRunning?"Timer started":"Timer cancelled");
    } else {int count=STAGE>=6?5:STAGE>=5?4:STAGE>=4?3:2;page=(page+1)%count;logState();}
  }
  if(timerRunning && (int32_t)(now-countdownDeadline)>=0){timerRunning=false;timerFinished=true;beep();Serial.println("Timer complete");}
  if(beepUntil && (int32_t)(now-beepUntil)>=0){noTone(BUZZ_PIN);beepUntil=0;}
  // Push a full frame only when its contents change.
  static int drawnPage=-1,drawnMood=-1;
  static bool drawnShut=false;
  bool shut=(now-blinkAt)<160;
  time_t wall=time(nullptr);
  struct tm local{};localtime_r(&wall,&local);
  int effective=mood;
  if(STAGE>=7 && mood==0 && (nightTest || (wall>1700000000 &&
     (local.tm_hour>=23 || local.tm_hour<6)))) effective=3;
  bool dirty=page!=drawnPage || effective!=drawnMood;
  if(page==0) dirty=dirty || shut!=drawnShut ||
      now-glanceAt>1800 || now-blinkAt>3500;
  else dirty=dirty || now-lastFrame>=1000;
  if(dirty && now-lastFrame>=80){
    lastFrame=now;render(now);
    drawnPage=page;drawnMood=effective;drawnShut=(now-blinkAt)<160;
  }
  yield();
}
