// ===================================
// I. PIN & CONFIGURATION
// ===================================
// L298N Motor Control Pins (Wired as: ENA=Right, ENB=Left)
const int ENA = 9;  const int IN1 = 10; const int IN2 = 11; // Right Motors
const int ENB = 6;  const int IN3 = 4;  const int IN4 = 5;  // Left Motors

// Sensor Array Pins (Connecting DO1-DO8 to available Arduino Pins)
// S8 (Far Left) ---> D12 | S1 (Far Right) ---> A0
const int SENSOR_PINS[] = {13, 12, A1, 8, 7, A0, 3, 2}; // D12, D13, A5-A0
const int BASE_SPEED = 140; 


// ===================================
// II. MOTOR FUNCTION
// ===================================
void moveMotors(int leftSpeed, int rightSpeed) {
  
  // --- RIGHT Motor Control (IN1, IN2, ENA) ---
  if (rightSpeed > 0) { 
    digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  } else if (rightSpeed < 0) { 
    digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  } else { 
    digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  }
  analogWrite(ENA, abs(rightSpeed));
  
  // --- LEFT Motor Control (IN3, IN4, ENB) ---
  if (leftSpeed > 0) { 
    digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  } else if (leftSpeed < 0) { 
    digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  } else { 
    digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  }
  analogWrite(ENB, abs(leftSpeed));
}


// ===================================
// III. SETUP FUNCTION
// ===================================
void setup() {
  // Motor Pins (OUTPUT)
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  
  // Sensor Pins (INPUT) - Configure all 8 pins as digital inputs
  for (int pin : SENSOR_PINS) {
      pinMode(pin, INPUT);
  }
  
  moveMotors(0, 0); 
  // Serial.begin(9600); // Optional: Use for debugging sensor values
}


// ===================================
// IV. MAIN LOOP (Digital Control Logic)
// ===================================
void loop() {
  
    // ----------------------------------------------------
    // READ SENSOR INPUTS (Only one block needed)
    // ----------------------------------------------------
    // SENSOR_PINS[] = {13, 12, 8, 7, 3, 2, 1, 0}
    int s8 = digitalRead(13); // Extreme Left (DO8)
    int s7 = digitalRead(12); 
    int s6 = digitalRead(A1); 
    int s5 = digitalRead(8); 
    int s4 = digitalRead(7); // Center-Left
    int s3 = digitalRead(A0); // Center-Right
    int s2 = digitalRead(3); 
    int s1 = digitalRead(2); // Extreme Right (DO1)

    // Define temporary speed variables for clarity
    const int S_BASE = 140; // Changed from 140 to 170 in your last check
    const int S_MOD = 105;
    const int S_SLOW = 70;
    const int S_STOP = 0; 
    
    int leftMotor = S_BASE; 
    int rightMotor = S_BASE; 
    
    
    // ----------------------------------------------------
    // PRIORITY 1: SHARP TURN / COMMITMENT (Far Edges)
    // ----------------------------------------------------
    // NOTE: This must be the FIRST check in the loop!
    
    
    // ----------------------------------------------------
    // PRIORITY 2: CRUISE STRAIGHT (Center Check)
    // ----------------------------------------------------
    // Check if the robot is perfectly centered (S4 and S5 are the center pair)
    if (s4 == HIGH && s5 == HIGH) { 
        leftMotor = S_BASE;
        rightMotor = S_BASE;
    }

    // ----------------------------------------------------
    // PRIORITY 3: MODERATE CORRECTION (Steering)
    // ----------------------------------------------------
    // Line slightly to the LEFT (s6 or s5 active, needs LEFT turn)
    else if (s5 == HIGH || s6 == HIGH) { 
        // Action: Left Slower (105), Right Faster (170) = MODERATE LEFT Turn
        leftMotor = S_MOD; 
        rightMotor = S_BASE;
    }
    // Line slightly to the RIGHT (s3 or s4 active, needs RIGHT turn)
    else if (s3 == HIGH || s4 == HIGH) { 
        // Action: Left Faster (170), Right Slower (105) = MODERATE RIGHT Turn
        leftMotor = S_BASE;
        rightMotor = S_MOD;
    }

    // If Far LEFT sensors are active -> TURN SHARP LEFT
    else if (s8 == HIGH || s7 == HIGH) {
        // Action: Left Motor Stop, Right Motor Full Speed = Sharp LEFT Turn
        leftMotor = -140; 
        rightMotor = S_BASE;
        moveMotors(leftMotor, rightMotor);
        delay(200); 
        return; 
    }
    // If Far RIGHT sensors are active -> TURN SHARP RIGHT
    else if (s1 == HIGH || s2 == HIGH) {
        // Action: Left Motor Full Speed, Right Motor Stop = Sharp RIGHT Turn
        leftMotor = S_BASE;
        rightMotor = -140;
        moveMotors(leftMotor, rightMotor);
        delay(200); 
        return;
    }
    
    // ----------------------------------------------------
    // PRIORITY 4: LINE LOST (Keep searching slowly)
    // ----------------------------------------------------
    else {
        // If all sensors are LOW, continue moving slowly forward to search.
        leftMotor = S_SLOW;
        rightMotor = S_SLOW;
    }
    
    // Execute the final motor command (for all non-committed actions)
    moveMotors(leftMotor, rightMotor);
}
 