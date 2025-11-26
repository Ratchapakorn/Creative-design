// --- PIN DEFINITIONS ---
const int buttonAPin = 2; // Button A
const int buttonBPin = 3; // Button B
const int buttonCPin = 4; // Button C
const int buttonDPin = 5; // Button D (Not used in this logic)

const int redPin = 11;   // The Red LED component is physically connected to Pin 11
const int greenPin = 10; // Green is correct
const int bluePin = 9;   // The Blue LED component is physically connected to Pin 9

// --- GLOBAL STATE TRACKER ---
// Variable to track the currently displayed color name
const char* current_color_name = "";

// --- Data Structure for Colors (Digital ON/OFF) ---
struct DigitalColor {
  const char* name;
  int R; // Red state (HIGH or LOW)
  int G; // Green state (HIGH or LOW)
  int B; // Blue state (HIGH or LOW)
};

// Define the array of the four specific colors requested
DigitalColor availableColors[] = {
  // Color Name | R State | G State | B State
  {"Red",    HIGH, HIGH,  LOW},   // Pure Red
  {"Blue",   LOW,  LOW,  HIGH},  // Pure Blue
  {"Green",  HIGH,  LOW, HIGH},   // Pure Green
  //{"Yellow", HIGH, LOW, LOW}    // Red + Green = Yellow
};

// Define the color for the special case (White: All ON)
DigitalColor whiteColor = {"White", LOW, LOW, LOW};
DigitalColor black = {"Black", LOW, LOW, LOW};

const int numColors = sizeof(availableColors) / sizeof(availableColors[0]);

// --- Setup Function ---
void setup() {
  Serial.begin(9600);
  Serial.println("System Initialized with Dual Button Logic.");

  randomSeed(analogRead(A0));

  // Set LED pins as OUTPUT
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  
  // Set Button pins as INPUT with internal PULL-UP resistors
  pinMode(buttonAPin, INPUT_PULLUP);
  pinMode(buttonBPin, INPUT_PULLUP);
  pinMode(buttonCPin, INPUT_PULLUP);
  pinMode(buttonDPin, INPUT_PULLUP);
  
  // Start with the LED off
  setLEDColor(LOW, LOW, LOW);
  current_color_name = "Off"; // Initialize the state tracker
}

// --- Main Loop ---
void loop() {
  // Read button states
  int buttonAState = digitalRead(buttonAPin);
  int buttonBState = digitalRead(buttonBPin);
  int buttonCState = digitalRead(buttonCPin);
  
  bool buttonsPressed = false; // Flag to track if any buttons were pressed

  // === 1. SPECIAL BUTTON CONDITION: A AND B Pressed ===
  // Condition: Current color is "Red" AND Buttons A & B are pressed
  if (buttonAState == LOW && buttonBState == LOW) {
    buttonsPressed = true;
    
    if (strcmp(current_color_name, "Red") == 0) {
      // Override: Change LED to White
      setLEDColor(whiteColor.R, whiteColor.G, whiteColor.B);
      current_color_name = whiteColor.name;
      Serial.println("White");
    } else if (strcmp(current_color_name, "White") != 0) {
      // Message if A+B pressed but the LED isn't Red
      Serial.println("Off");
      //Serial.println(current_color_name);
    }
  }

  // === 2. SPECIAL BUTTON CONDITION: A AND C Pressed ===
  // Condition: Current color is "Green" AND Buttons A & C are pressed
  if (buttonAState == LOW && buttonCState == LOW) {
    buttonsPressed = true;

    if (strcmp(current_color_name, "Green") == 0) {
      // Override: Change LED to White
      setLEDColor(whiteColor.R, whiteColor.G, whiteColor.B);
      current_color_name = whiteColor.name;
      Serial.println("White");
    } else if (strcmp(current_color_name, "White") != 0) {
      // Message if A+C pressed but the LED isn't Green
      Serial.println("Off");
      //Serial.println(current_color_name);
    }
  }
  
  // Add a debounce delay if any buttons were pressed to prevent rapid firing
  if (buttonsPressed) {
    delay(1000);
  }

  // === 3. REGULAR RANDOM COLOR CHANGE (Time-based cycle) ===
  // This logic runs only if no button conditions were just met (or after a delay).
  // Use a simple timer check (millis()) instead of delay(2000) for better responsiveness.
  if (millis() % 2000 < 50 && !buttonsPressed) {
    
    // 1. Generate a random index number (0 to 3 for the 4 colors)
    int randomIndex = random(numColors);

    // 2. Select the color structure at the random index
    DigitalColor selectedColor = availableColors[randomIndex];

    // 3. Set the LED color using the digitalWrite() function
    setLEDColor(selectedColor.R, selectedColor.G, selectedColor.B);

    // 4. Update the global state tracker and print
    current_color_name = selectedColor.name;
    Serial.println(current_color_name);

    // Delay to stabilize the change
    delay(50);
  }

}


// --- Custom Function to Apply Color ---
void setLEDColor(int R, int G, int B) {
  digitalWrite(redPin, R);
  digitalWrite(greenPin, G);
  digitalWrite(bluePin, B);
}