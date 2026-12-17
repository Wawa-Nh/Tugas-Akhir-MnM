#include <AccelStepper.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>

// Essentials
volatile int currentMode = 1; // Maintain / Cooling / Disabled
volatile int previousMode = 0; // Fallback after interrupt
AccelStepper stepperMotor(1, 25, 26); // Motor controller
LiquidCrystal_I2C displayLCD(0x27, 16, 2); // LCD controller (16x2 at address 0x27)
volatile bool interruptTriggered = false; // Flags pushbutton press
volatile bool disableInt = false; // Keeps Interrupt disabled until disable period is over

// Temperature threshold constant (switch modes at 28.0°C)
const int tempThreshold = 1913; // 28.0°C in NTC Sensor
const float BETA = 3950.0; // Constant for Steinhart-hart formula (Analog > Celcius)

// ADC and Motor adjustment variables based off temperature
int motorStep = 0; // Step size of Motor (Turnspeed)
float tempCelcius = 0; // Temperature in Celcius for serial monitor
int tempValue = 0; // Analog Output of NTC temp sensor

// Timer Counters
unsigned long globalMillis; // Global Counter for Timing
volatile unsigned long lastInterrupt; // Time since last Interrupt - Debouncing
volatile unsigned long disableTimer; // Timer for motor lock when interrupt is triggered
unsigned long lastUpdate; // Time since last Serial Monitor Update

void IRAM_ATTR pauseCooling(){

  if (millis() - lastInterrupt > 200){ // 200ms Debouncing (call millis directly to prevent error)
    
    if(disableInt){
      return;
    }

    if (currentMode != 3){ // Prevent double override through race condition
      previousMode = currentMode; // Save last mode
    }

    lastInterrupt = millis();
    disableTimer = millis();
    
    disableInt = true; // Disables interrupt until LED disable ends.
    interruptTriggered = true;
    currentMode = 3;

  }

}

void setup() {
  
  Serial.begin(115200); // Serial communication - UART
  
  pinMode(34, INPUT); // Temperature Sensor OUT

  pinMode(26, OUTPUT); // Motor Driver Dir - PWM
  pinMode(25, OUTPUT); // Motor Driver Step - PWM

  pinMode(19, OUTPUT); // Green LED - Maintain Temperature
  pinMode(18, OUTPUT); // Yellow LED - Active Cooling
  pinMode(17, OUTPUT); // Red LED - Interrupt active, stop Cooling

  pinMode(4, INPUT_PULLUP); // Pushbutton - Interrupt falling edge

  attachInterrupt(digitalPinToInterrupt(4), pauseCooling, FALLING); // Trigger interrupt on falling edge

  stepperMotor.setMaxSpeed(800); // 4 Revolutons/s

  // Initialize LCD and turn on backlight to make text visible
  delay(100);
  Wire.begin(21, 22);
  Wire.setTimeOut(50); // Recover if I2c hangs after 50 ms
  displayLCD.init();
  displayLCD.backlight();

  // Initial condition text
  displayLCD.clear();
  displayLCD.home();
  displayLCD.print("Temp:");
  displayLCD.setCursor(15,0);
  displayLCD.print("C");
  displayLCD.setCursor(0,1);
  displayLCD.print("Torque:");
  displayLCD.setCursor(13,1);
  displayLCD.print("rps");
}

void loop() {
  
  globalMillis = millis();
  stepperMotor.runSpeed(); // Run Motor constantly

  if (interruptTriggered && disableInt){
    interruptTriggered = false;
    stepperMotor.setSpeed(0); // Stop motor
    Serial.println("Disable triggered, cooling temporarily stopped for 5 Seconds");

    // Change LED status to disabled state.
    displayLCD.clear();
    displayLCD.home();
    displayLCD.print("000 Disabled 000");
  }

  if (globalMillis - lastUpdate >= 500){ // 0.5 seconds between updates
    lastUpdate = globalMillis;

    digitalWrite(19, (currentMode == 1)? HIGH : LOW);
    digitalWrite(18, (currentMode == 2)? HIGH : LOW);
    digitalWrite(17, (currentMode == 3)? HIGH : LOW);

    Serial.print("Cooling Status: ");

    if (currentMode == 3){
      Serial.println("Disabled, Elapsed time: ");
      Serial.println(globalMillis-disableTimer);
      

      if (globalMillis - disableTimer >= 5000){
        currentMode = previousMode;
        disableInt = false;

        // Reset LED to active condition
        displayLCD.clear();
        displayLCD.print("Temp:");
        displayLCD.setCursor(15,0);
        displayLCD.print("C");
        displayLCD.setCursor(0,1);
        displayLCD.print("Torque:");
        displayLCD.setCursor(13,1);
        displayLCD.print("rps");
      }
    
    }else{
      
      Serial.println("Active");

      tempValue = analogRead(34);
      if (tempValue > 0 && tempValue < 4095){ // Safety check to prevent log(0) and crashing the LCD when used with real NTC sensor
       tempCelcius = 1.0 / (log(1.0 / (4095.0 / tempValue - 1.0)) / BETA + 1.0 / 298.15) - 273.15; // Steinhart-hart formula to get °C 
      }
      
      Serial.print("Current Temp (°C): ");
      Serial.println(tempCelcius);
      Serial.print("Current Action: ");

      if (tempValue > tempThreshold){ // Temp higher than room temperature
        
        motorStep = 200;
        stepperMotor.setSpeed(motorStep); // Static speed for Treshold
        currentMode = 1;
        
        Serial.println("Maintaining Temperature");
      
      }else{ // Temp within or lower than room temperature
      
        motorStep = map(tempValue, tempThreshold, 462, 200, 800); // Map Analog value to duty cycle (for motor speed)
        motorStep = constrain(motorStep, 200, 800); // Prevents lower values of NTC overflowing map function result and bypassing max speed
        stepperMotor.setSpeed(motorStep);
        currentMode = 2;

        Serial.println("Active cooling");
      
      }

      // Update LED
      displayLCD.setCursor(11,0);
      displayLCD.print("   ");
      displayLCD.setCursor(8,0);
      displayLCD.print(tempCelcius, 1);
      displayLCD.setCursor(8,1);
      displayLCD.print(static_cast<float>(motorStep)/200.0);

      // Motor Step Info
      Serial.print("Motor Step Duty Cycle: ");
      Serial.println(motorStep);
      Serial.print("Fan Speed: ");
      Serial.print(static_cast<float>(motorStep)/200.0);
      Serial.println(" Revs/sec");
    }
  }
}