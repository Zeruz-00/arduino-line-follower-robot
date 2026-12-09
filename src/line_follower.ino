
// speed
int maxspeed = 255;
int basespeed = 120;
int turnspeed = 90;


// variables 
float error = 0;
float lasterror = 0;
float P, D, correction;
float lastvailderror = 0;
int linelost = 0;

// kp & kd values
float kp = 15.0;
float kd = 3.0;

//Sensor pins
#define S1 6
#define S2 5
#define S3 4
#define S4 3
#define S5 2

//Motor pins
#define Stby A3
#define Ain1 A4
#define Ain2 A5
#define Bin1 A2
#define Bin2 A1
#define Pwma 10
#define Pwmb 11

void setup() {
  pinMode(S5, INPUT);
  pinMode(S4, INPUT);
  pinMode(S3, INPUT);
  pinMode(S2, INPUT);
  pinMode(S1, INPUT);

  pinMode(Stby, OUTPUT);
  pinMode(Pwma, OUTPUT);
  pinMode(Ain1, OUTPUT);
  pinMode(Ain2, OUTPUT);
  pinMode(Pwmb, OUTPUT);
  pinMode(Bin1, OUTPUT);
  pinMode(Bin2, OUTPUT);

  digitalWrite(Stby, HIGH);
}

void motorleft(int speed){
  speed = constrain(speed, -maxspeed, maxspeed);

  if(speed >= 0){
    digitalWrite(Ain1, HIGH);
    digitalWrite(Ain2, LOW);
  } else {
    digitalWrite(Ain1, LOW);
    digitalWrite(Ain2, HIGH);
    speed = -speed;
  }
  analogWrite(Pwma, speed);
}

void motorright(int speed){
  speed = constrain(speed, -maxspeed, maxspeed);

  if(speed >= 0){
    digitalWrite(Bin1, HIGH);
    digitalWrite(Bin2, LOW);
  } else {
    digitalWrite(Bin1, LOW);
    digitalWrite(Bin2, HIGH);
    speed = -speed;
  }
  analogWrite(Pwmb, speed);
}

float apos(){
  int sum = 0;
  int count = 0;

  
  if(!digitalRead(S1)) { sum += -4; count++;}
  if(!digitalRead(S2)) { sum += -2; count++;}
  if(!digitalRead(S3)) { sum += 0; count++;}
  if(!digitalRead(S4)) { sum += 2; count++;}
  if(!digitalRead(S5)) { sum += 4; count++;}

  if (count == 0 ) return 100;
  
  return (float)sum / count;
}


void loop() {

  float pos = apos();

  if(pos != 100){
    linelost =0;
    lastvailderror = pos;
  }

  if(pos == 100){
    linelost++;
    if(linelost <= 8){
      int forward = basespeed*0.6;
      int turn = turnspeed * 0.4;

      if(lastvailderror < 0){
        motorleft(basespeed - turnspeed);
        motorright(basespeed + turnspeed);
      } else {
        motorleft(basespeed + turnspeed);
        motorright(basespeed - turnspeed);
      }
    } else {
      int Uturnspeed = turnspeed * 0.6;
      if(lastvailderror < 0){
        motorleft(-Uturnspeed);
        motorright(Uturnspeed);
        } else {
          motorleft(Uturnspeed);
          motorright(-Uturnspeed);
          }
       } 
          return;
  }

  error = pos;

  P = kp * error;
  D = kd * (error - lasterror);
  correction = P + D;

  correction = constrain(correction, -basespeed, basespeed);

  int leftspeed = basespeed + correction;
  int rightspeed = basespeed - correction;

  leftspeed = constrain(leftspeed, 0, maxspeed);
  rightspeed = constrain(rightspeed, 0, maxspeed);

  motorleft(leftspeed);
  motorright(rightspeed);

  lasterror = error;
}
