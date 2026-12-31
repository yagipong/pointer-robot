#include <Servo.h> // this adds the Servo library to the simulation
const int TRIG = 7; // this creates the variable TRIG and sets it to 7
const int ECHO = 6; // this creates the variable ECHO and sets it to 6
const int NEAR_CM = 40; // this creates the variable NEAR_CM and sets it to 40
const int LEFT = 30; // this creates the variable LEFT and sets it to 30
const int RIGHT = 150; // this creates the variable RIGHT and sets it to 150
const int STEP = 10; // this creates the variable STEP and sets it to 10
Servo neck; // this is creating an object. The object type is Servo and the name of the object is neck. This is essentially introducing the motor to the code
int angle = 90; // this creates a variable called angle that is set to 90
int readCm(){ // this creates a function called readCm. readCm is a function that causes the sensor to emit a sound, then it records the time it took to receive that sound back and translates it into a distance
  digitalWrite(TRIG, LOW); // digital write is a built in function that switches pins on or off. This line is setting TRIG, which is the sending variable, to off (LOW)
  delayMicroseconds(3); // this line delays the function by 3 microseconds. It essentially is a pause in the function
  digitalWrite(TRIG, HIGH); // this line causes TRIG to emit a sound. TRIG turning to HIGH means the TRIG pin is now on. So the TRIG pin should send out the sound
  delayMicroseconds(10); // this delays the function by 10 microseconds, another built in pause
  digitalWrite(TRIG, LOW); // this turns off the sound emission by turning TRIG back to LOW
  long us = pulseIn(ECHO, HIGH, 25000); // this line is the "receiver" of the sound that was emitted. us is a variable that is being set to the function pulseIn. us is long so that it can hold a large number. pulseIn is the function that times how long ECHO stays on. When ECHO is switched to HIGH, then the function waits for up to 25000 microseconds. the function starts listening to ECHO when ECHO is switched to HIGH and will do so until it receives a response or the timer hits 25000 microseconds
  if (us == 0) return 400; // this is a logical requirement - if us equals 0 then that means that ECHO didnt pick up anything
  return us / 58; // if us does not equal zero, that means the sound bounced off of something that is some reasonable distance away and ECHO picked it up. The us / 58 converts the time gap (because us is in microseconds I think) to a distance gap (centimeters)
} // this closes the function
void turnTo(int target){ // this is creating a function called turnTo, which is calling a parameter (dummy) variable called target. turnTo looks up the number in its parameter. At a high level, turnTO moves from one angle to another 
  while (angle != target) { // this is a while loop, so I think this means that the below commands should happen so long as the variable angle does not equal the variable target (aka repeat the while loop until the motor’s position matches the target)
    if (angle < target) angle++; // this is saying that if angle, which starts at 90, is less than target, then angle should increase by 1 degree
    else angle--; // this else statement is the converse of the if statement - essentially if angle is greater than target then angle should decrease by 1 degree
    neck.write(angle); // this shifts the position of the motor to the degree that is now being held in angle
    delay(6); // this delays the function by 6 milliseconds. This will happen per degree, which is why the scanning goes smoothly
  } // this closes the while statement
} // this closes the turnTo function
void setup(){ // this is the setup function, which is setting requisite things to their starting points
  Serial.begin(9600); // this begins the printing of the text link at the speed of 9600 bits per second
  pinMode(TRIG, OUTPUT); // pinMode sets the pin's direction. TRIG is being set to OUTPUT, which makes TRIG the pin that sends the sound
  pinMode(ECHO, INPUT); // ECHO is being set to INPUT so that the Arduino board listens to ECHO, as opposed to sending from TRIG
  neck.attach(9); // this tells the simulator that the motor is attached to pin 9 on the Arduino
  neck.write(angle); // this sets the motor to angle, which is 90 degrees
  delay(500); // this delays the function by 500 milliseconds
} // this closes the function
void loop() { // this is the do loop for the simulator. this is what will run after the setup
  int closest = 400; // this creates a variable called closest and sets it to 400
  int first = 90; // this creates a variable called first and sets it to 90
  int last = 90; // this creates a variable called last and sets it to 90
  for(int a = LEFT; a <= RIGHT; a += STEP){ // this creates a for loop using the variable a when a is LEFT (30), when a is less than or equal to RIGHT (150), and when a goes up by STEP (10). This for loop is what allows the motor to sweep. It starts when a is at 30 degrees (LEFT), ends when a is at 150 degrees (RIGHT), and after each lap it adds STEP (10) to a. So a will start at 30 and go up 10 degrees each lap until it hits 150 degrees (so it will hit 13 laps). For each lap, the motor will
    turnTo(a); // this is the first thing the motor will do, which is turn to the degree in a 
    delay(40); // this delays the for loop by 40 milliseconds
    int cm = readCm(); // this creates a new variable called cm, which is the readCm() function. So cm will store the output of readCm()
    if (cm < closest - 2) { // this is an if statement that asks “is this thing clearly closer than my best / closest thing so far”. Closest will change as the robot finds things, which is saved by closest becoming cm, first becoming the a where the thing was first picked up, and last becoming the a where the thing was last picked up
      closest = cm; // closest should turn into cm
      first = a; // this is essentially saving where the thing is first picked up
      last = a; // this is essentially saving where the thing is last picked up
    } // this closes the if statement
    else if (cm <= closest +2){ // this asks “is this about the same distance as my best cm so far”. If that’s true then the robot assumes it is the same object
      last = a; // this sets last to a, which is essentially like stretching the object’s right edge for the robot
    } // this closes the else if
  } // this closes the for loop
  
if (closest < NEAR_CM){ // this if statement has the motor lock onto the closest thing to it and print out that it found something. this only happens if the closest thing it found is less than NEAR_CM (which is 40) away
    turnTo((first + last) / 2); // this turns the motor to the middle of the spotted thing
    Serial.print("Found something at "); // this prints "Found something at "
    Serial.print(closest); // this prints closest, which is the distance of the spotted thing
    Serial.println(" cm"); // this prints "cm"
    while (readCm() < NEAR_CM) delay(100); // this line is saying that while the distance reported by readCm() is less than NEAR_CM, the function should delay by 100 milliseconds and then check again if the thing is close by
  } // this closes the if statement
  else { // this else statement is essentially the command for what the motor should do once it no longer finds something within 40 cm. is the else statement for the if (closest < NEAR_CM) line
    turnTo(90); // the motor returns to 90 degrees
    delay(1000); // the function pauses for 1000 milliseconds
  } // this closes the else
} // this closes the initial loop()
