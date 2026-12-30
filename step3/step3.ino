#include <Servo.h> // this installs (or just includes/enables?) the Servo library within the simulator

const int TRIG = 7; // this creates a variable called TRIG, which is 7
const int ECHO = 6; // this creates a variable called ECHO, which is 6
const int NEAR_CM = 40; // this creates a variable called NEAR_CM, which is 40. Note that all three variables are integer (or int) type, so it stores an integer (at least, I think that's what that means)

Servo neck; // this is creating a function called neck within the Servo library? I don't 100% remember this, but essentially this allows for motor to begin being manipulated

int readCm() { // this is creating a new function called readCm()
  digitalWrite(TRIG, LOW); // this turns off TRIG
  delayMicroseconds(3); // this creates a delay (essentially the function waits) for three microseconds
  digitalWrite(TRIG, HIGH); // this turns TRIG on. So a sound is emitted from the sensor because TRIG is the sending line of the sensor. digitalWrite is the already-existing function within Servo (maybe?) that sends pings
  delayMicroseconds(10); // this delays the function by 10 microseconds
  digitalWrite(TRIG, LOW); // this turns off TRIG, meaning the ping stops
  long us = pulseIn(ECHO, HIGH, 25000); // us is a function that we are creating. It holds long (aka large) numbers. This is the line that is receiving the ping. ECHO is getting switched on, I think for 25000 microseconds? I'm not 100% sure how to completely decompose the pulseIn(ECHO, HIGH, 25000) but I think in essence it turns on the receiving part of the sensor for 25000 microseconds
  if (us == 0) return 400; // this is saying if us receives a ping after 0 microseconds, the function should return 400. This is a logical requirement to make sure the system doesn't get messed up by something immediately on it
  return us / 58; // this is saying for all other values of us that are not 0, the function should return us / 58. us / 58 is the conversion of the receiving of the ping from a time bound to a distance bound
} // this closes the function

void setup() { // this is the function that runs once when the simulation begins. All of these things need to be in place before the loop runs
  Serial.begin(9600); // I don't remember what exactly this does, something about time?
  pinMode(TRIG, OUTPUT); // pinMode is a built-in function that aligns the pins on the Arduino to something else? This is essentially setting TRIG (7 on the Arduino) to be the part of the sensor sending the sound
  pinMode(ECHO, INPUT); // this is setting ECHO to be the part of the sensor that receives the sound
  neck.attach(9); // this connects the motor to the Arduino through the 9 port?
  neck.write(90); // this sets the motor's position to 90 degrees
} // this closes the setup

void loop() { // this is the loop that will run throughout the simulation
  int cm = readCm(); // this creates a variable called cm that is the readCm() function
  Serial.println(cm); // this prints on the bottom output line the result of cm (which is the readCm() function
  if (cm < NEAR_CM) { // this is opening an if statement - if cm is less than NEAR_CM, which is 40, the following should happen
    neck.write(150); // the motor turns to the 150 degree position
  } // this closes the if statement
else { // if cm is greater than or equal to 40
    neck.write(90); // the motor should return to the 90 degree position
  } // this closes the else statement
  delay(200); // this delays the loop by 200 microseconds
} // this closes the loop
