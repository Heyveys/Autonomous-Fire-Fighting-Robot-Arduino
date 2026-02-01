#include <Wire.h>                
#include <Servo.h>               
#include <Adafruit_MLX90614.h>  

Adafruit_MLX90614 mlx = Adafruit_MLX90614();
Servo myservo;

int pos = 0;    
boolean fire = false;
double temp;

#define Left 8         
#define Right 9       
#define Forward 10   

#define LM1 2        
#define LM2 3       
#define RM1 4    
#define RM2 5     
#define pump 6     

void setup() {
  pinMode(Left, INPUT);
  pinMode(Right, INPUT);
  pinMode(Forward, INPUT);
  pinMode(LM1, OUTPUT);
  pinMode(LM2, OUTPUT);
  pinMode(RM1, OUTPUT);
  pinMode(RM2, OUTPUT);
  pinMode(pump, OUTPUT);

  mlx.begin();
  myservo.attach(11);
  myservo.write(90); 
  

}

void put_off_fire() {
    delay(500);

    digitalWrite(LM1, HIGH);
    digitalWrite(LM2, HIGH);
    digitalWrite(RM1, HIGH);
    digitalWrite(RM2, HIGH);

    digitalWrite(pump, HIGH);
    delay(500);

    for (pos = 50; pos <= 130; pos += 1) { 
        myservo.write(pos);
        delay(10);
    }
    for (pos = 130; pos >= 50; pos -= 1) { 
        myservo.write(pos);
        delay(10);
    }

    digitalWrite(pump, LOW);
    myservo.write(90);

    fire = false;
}
void loop() {
   temp = mlx.readObjectTempC();
   myservo.write(90);
   digitalWrite(pump, LOW);

    if (digitalRead(Left) == 1 && digitalRead(Right) == 1 && digitalRead(Forward) == 1) {
        digitalWrite(LM1, HIGH);
        digitalWrite(LM2, HIGH);
        digitalWrite(RM1, HIGH);
        digitalWrite(RM2, HIGH);
    }
    else if (digitalRead(Forward) == 0) {
        digitalWrite(LM1, HIGH);
        digitalWrite(LM2, LOW);
        digitalWrite(RM1, HIGH);
        digitalWrite(RM2, LOW);
        fire = true;
    }
    else if (digitalRead(Left) == 0) {
        digitalWrite(LM1, HIGH);
        digitalWrite(LM2, LOW);
        digitalWrite(RM1, HIGH);
        digitalWrite(RM2, HIGH);
        
    }
    else if (digitalRead(Right) == 0) {
        digitalWrite(LM1, HIGH);
        digitalWrite(LM2, HIGH);
        digitalWrite(RM1, HIGH);
        digitalWrite(RM2, LOW);
    }
while (fire == true) {
  if (temp > 27) {
    put_off_fire();
  } else {
    fire = false;
  }
}
}