int analogPin = A1; // potentiometer wiper (middle terminal) connected to analog pin 3
                    // outside leads to ground and VCC
int ledPin = 0; //On Board LED

int micVal = 0;  // variable to store the value read
int amplitude = 0; // calculate amplitude from mic signal
const int MAX_AMPLITUDE = 150; // for managing LED brightness
const int BASELINE = 512; //Power Voltage (5v instead of 3.3 for some reason?)

float smoothedAmplitude = 0.0;
const float SMOOTHING = 0.05;

void setup() {
  Serial.begin(9600);           //  setup serial
  Serial.println(200);

  pinMode(analogPin, INPUT);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  micVal = analogRead(analogPin);  // read the input pin

  amplitude = constrain(abs(micVal - BASELINE), 0, 500);

  // Smooth using exponential moving average
  smoothedAmplitude = (SMOOTHING * amplitude) + ((1 - SMOOTHING) * smoothedAmplitude);

  analogWrite(ledPin, (int)smoothedAmplitude);
  Serial.println((int)smoothedAmplitude);
  delay(10); // small delay for stability
} 