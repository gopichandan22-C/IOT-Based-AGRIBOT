
/*

blynk id and password
seedsowingproject@gmail.com
1234567890

*/
#define BLYNK_TEMPLATE_ID           "TMPL51PnUdkB"
#define BLYNK_DEVICE_NAME           "Quickstart Device"
#define BLYNK_AUTH_TOKEN            "7XI5kxFuI8J0pxbUYSpyO9RdLykGuQ7G"


#define BLYNK_PRINT Serial


#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
char auth[] = BLYNK_AUTH_TOKEN;


char ssid[] = "admin";
char pass[] = "1234567890";

int x,y,x1,x2,sts,sts1,dir;


#define r1  19
#define r2  21
#define r3   5
#define r4   18
#define pump   15
#define seed   4
#define pir   22
#define buzzer   23

BLYNK_CONNECTED() 
{
  Blynk.syncVirtual(V0);
  Blynk.syncVirtual(V1);
  Blynk.syncVirtual(V2);
  Blynk.syncVirtual(V3);
  }


BLYNK_WRITE(V0) 
{
  x = param[0].asInt();
  if(x>1000){Serial.print("4");dir=3;} // RIGHT
  if(x<15){Serial.print("3");dir=4;}    //LEFT
}
BLYNK_WRITE(V1) 
{
  y = param[0].asInt();
  if(y>1000){Serial.print("1");dir=1;} // FORWARD
  if(y<15){Serial.print("2");dir=2;}   //REVERSE
  
}

BLYNK_WRITE(V2) 
{
x1 = param.asInt();
if(x1==1){sts=1;digitalWrite(pump,HIGH);Serial.println("PUMP ON");} // RIGHT 
if(x1==0){sts=0;digitalWrite(pump,LOW);Serial.println("PUMP OFF");} // RIGHT 
}
BLYNK_WRITE(V3) 
{
x2 = param.asInt();
if(x2==1){sts1=1;digitalWrite(seed,HIGH);Serial.println("SEEDING ON");} // RIGHT 
if(x2==0){sts1=0;digitalWrite(seed,LOW);Serial.println("SEEDING OFF");} // RIGHT 
}




void setup()
{

  Serial.begin(9600);
  Blynk.begin(auth, ssid, pass);
  
pinMode(r1, OUTPUT);
pinMode(r2, OUTPUT);
pinMode(r3, OUTPUT);
pinMode(r4, OUTPUT);
pinMode(pump, OUTPUT);
pinMode(seed, OUTPUT);
pinMode(pir, INPUT);
pinMode(buzzer, OUTPUT);

digitalWrite(r1,LOW);digitalWrite(r2,LOW);digitalWrite(r3,LOW);digitalWrite(r4,LOW);
digitalWrite(pump,LOW);digitalWrite(seed,LOW);
dir=0;
  digitalWrite(2,HIGH);
}


void loop()
{
  Blynk.run();
if(y==512 && x==512){dir=5;} 

if(digitalRead(pir)==LOW)
{
  digitalWrite(buzzer,LOW);
  if(dir==1){digitalWrite(r1,LOW);digitalWrite(r2,HIGH);digitalWrite(r3,LOW);digitalWrite(r4,HIGH);}
  if(dir==2){digitalWrite(r1,HIGH);digitalWrite(r2,LOW);digitalWrite(r3,HIGH);digitalWrite(r4,LOW);}
  if(dir==3){digitalWrite(r1,LOW);digitalWrite(r2,HIGH);digitalWrite(r3,HIGH);digitalWrite(r4,LOW);}
  if(dir==4){digitalWrite(r1,HIGH);digitalWrite(r2,LOW);digitalWrite(r3,LOW);digitalWrite(r4,HIGH);}
}
  if(dir==5){digitalWrite(r1,LOW);digitalWrite(r2,LOW);digitalWrite(r3,LOW);digitalWrite(r4,LOW);}
  if(digitalRead(pir)==HIGH) {digitalWrite(r1,LOW);digitalWrite(r2,LOW);digitalWrite(r3,LOW);digitalWrite(r4,LOW);digitalWrite(buzzer,HIGH);}
}
