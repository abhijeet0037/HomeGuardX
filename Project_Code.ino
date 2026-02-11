// c/c++ 
//
#include<Servo.h>
#include<LiquidCrystal.h>
bool securityMode = false;
bool buzzerTriggered;
Servo myServo;
LiquidCrystal lcd(7,6,5,4,3,2);
int red_pin = 13;
int buzzer_pin = 12;
int servo_pin = 11;
int green_pin = 10;
int yellow_pin = 9;
int white_pin = 8;
int thermistor = A3;
int PIR_pin = A4;
int ldr = A0;
int push_1 = A1;
int push_2 = A2;
int temperature,light,object,bellpressed,nonledstate;
int lastbuttonstate = 1023;
int ledstate = 0;
int buttonstate;
int n;
void intruder(int n){
  object = analogRead(PIR_pin);
Serial.println(object);
  if(object>1000){
  digitalWrite(red_pin,HIGH);
  digitalWrite(buzzer_pin,HIGH);
   delay(n);
 digitalWrite(red_pin,LOW);
  digitalWrite(buzzer_pin,LOW);
delay(n);    
  }
  else{
    digitalWrite(red_pin,LOW);
  }
return;
}
  
void setup()
{
  Serial.begin(9600);
  pinMode(red_pin,OUTPUT);
  pinMode(buzzer_pin,OUTPUT);
  pinMode(white_pin,OUTPUT);
  myServo.attach(servo_pin);
  pinMode(green_pin,OUTPUT);
  pinMode(yellow_pin,OUTPUT);
  pinMode(PIR_pin,INPUT);
  pinMode(ldr,INPUT);
  pinMode(push_1,INPUT);
  pinMode(push_2,INPUT_PULLUP);
  pinMode(thermistor,INPUT);
}

void loop()
{
  
//temperature driven appliance control
    bool buzzertiggered = false;
    temperature = analogRead(thermistor);
  Serial.println(temperature);
     if(temperature>=184 && !buzzerTriggered){
    digitalWrite(yellow_pin,HIGH);
    digitalWrite(buzzer_pin,HIGH);
    digitalWrite(red_pin,HIGH);
    delay(2000);
    digitalWrite(buzzer_pin,LOW);
    digitalWrite(red_pin,LOW);
    buzzerTriggered = true;
  }
  if(temperature<184){
    digitalWrite(yellow_pin,LOW);
    buzzerTriggered = false;
  }
    
  
  
  //automatic lighting
  light = analogRead(ldr);
  Serial.println(light);
  if(light<500){
    
    digitalWrite(white_pin,HIGH);
   
  }
  else{
    digitalWrite(white_pin,LOW);
  }
  
  
  
//intruder detection

  if(securityMode == false){
    digitalWrite(green_pin,HIGH);
  intruder(600);
  }
    
  //security mode switch
  buttonstate = analogRead(push_2);
  Serial.println(buttonstate);
 
  if(buttonstate>1000 && lastbuttonstate<=20){
    ledstate = !ledstate;
    nonledstate = !ledstate;
    digitalWrite(red_pin,ledstate);
    digitalWrite(green_pin,nonledstate);
    securityMode = !securityMode;
  }
   if(securityMode == true){
     digitalWrite(red_pin,HIGH);
     intruder(200);
   }
  
  lastbuttonstate = buttonstate;
 
  //smart door
  bellpressed = analogRead(push_1);
  Serial.println(bellpressed);
  if(bellpressed>1000){
    digitalWrite(buzzer_pin,HIGH);
     lcd.begin(16,2);
     lcd.print("WELCOME");
     delay(500);
     digitalWrite(buzzer_pin,LOW);

   for(int i=0;i<=90;i++){
      delay(20);
    myServo.write(i);
    }
   
 delay(3000);
    for(int i=90;i>=0;i--){
       myServo.write(i);
       lcd.clear();
    }  
  }
  else {
    myServo.write(0);
  }
}
 

 
