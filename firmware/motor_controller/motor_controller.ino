#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// Example GPIO assignments: verify against your ESP32 board.
const int ENA=25, IN1=26, IN2=27, ENB=14, IN3=12, IN4=13;
const int MOTOR_SPEED = 180;
const unsigned long COMMAND_TIMEOUT = 1500;
WebServer server(80);
unsigned long lastCommandMs = 0;

void setMotor(int pwmPin,int pinA,int pinB,int direction,int speedValue) {
  speedValue=constrain(speedValue,0,255);
  if(direction>0){digitalWrite(pinA,HIGH);digitalWrite(pinB,LOW);}
  else if(direction<0){digitalWrite(pinA,LOW);digitalWrite(pinB,HIGH);}
  else {digitalWrite(pinA,LOW);digitalWrite(pinB,LOW);speedValue=0;}
  analogWrite(pwmPin,speedValue);
}
void stopMotors(){
  setMotor(ENA,IN1,IN2,0,0); setMotor(ENB,IN3,IN4,0,0);
}
void moveRover(const String& cmd){
  if(cmd=="forward"){setMotor(ENA,IN1,IN2,1,MOTOR_SPEED);setMotor(ENB,IN3,IN4,1,MOTOR_SPEED);}
  else if(cmd=="backward"){setMotor(ENA,IN1,IN2,-1,MOTOR_SPEED);setMotor(ENB,IN3,IN4,-1,MOTOR_SPEED);}
  else if(cmd=="left"){setMotor(ENA,IN1,IN2,-1,MOTOR_SPEED);setMotor(ENB,IN3,IN4,1,MOTOR_SPEED);}
  else if(cmd=="right"){setMotor(ENA,IN1,IN2,1,MOTOR_SPEED);setMotor(ENB,IN3,IN4,-1,MOTOR_SPEED);}
  else stopMotors();
  lastCommandMs=millis();
}
void handleMove(){
  if(!server.hasArg("cmd")){server.send(400,"text/plain","Missing cmd");return;}
  String cmd=server.arg("cmd"); cmd.toLowerCase();
  if(cmd!="forward"&&cmd!="backward"&&cmd!="left"&&cmd!="right"&&cmd!="stop"){
    server.send(400,"text/plain","Invalid command");return;
  }
  moveRover(cmd); server.send(200,"text/plain","OK: "+cmd);
}
void setup(){
  Serial.begin(115200);
  pinMode(ENA,OUTPUT);pinMode(IN1,OUTPUT);pinMode(IN2,OUTPUT);
  pinMode(ENB,OUTPUT);pinMode(IN3,OUTPUT);pinMode(IN4,OUTPUT);stopMotors();
  WiFi.mode(WIFI_STA);WiFi.begin(WIFI_SSID,WIFI_PASSWORD);
  Serial.print("Connecting");
  while(WiFi.status()!=WL_CONNECTED){delay(500);Serial.print(".");}
  Serial.println();Serial.print("Motor controller IP: ");Serial.println(WiFi.localIP());
  server.on("/",HTTP_GET,[]{server.send(200,"text/plain","Use /move?cmd=forward|backward|left|right|stop");});
  server.on("/move",HTTP_GET,handleMove);server.begin();lastCommandMs=millis();
}
void loop(){
  server.handleClient();
  if(millis()-lastCommandMs>COMMAND_TIMEOUT) stopMotors();
}