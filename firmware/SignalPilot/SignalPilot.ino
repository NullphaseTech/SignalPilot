#define DA 11
#define CL 13
#define CS 10 
#define CLOCK digitalWrite(CL,1); digitalWrite(CL,0);

const byte BUFFER_SIZE = 32;
char inputBuffer[BUFFER_SIZE];
byte inputPos = 0;

const int BASE_NOTE = 36;
int gateId = 0;
int value = 0;

void setup() {
  Serial.begin(115200);

  pinMode(DA,OUTPUT);
  pinMode(CL,OUTPUT);
  pinMode(CS,OUTPUT);

  pinMode(2, OUTPUT);
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
}

/* void loop() {
  while (Serial.available() > 0) {
    char inChar = Serial.read();
    if (inChar == 'n') {
      inputBuffer[inputPos] = '0';
      parseMessage(inputBuffer);
      inputPos = 0;               
    } else {
      if (inputPos < BUFFER_SIZE - 1) {
        inputBuffer[inputPos++] = inChar;
      }
    }
  }
} */

void loop() {
  while (Serial.available() >= 2) {
    byte gateId = Serial.read();   // 0–127
    byte value = Serial.read();  // 0/1 oder auch 0–127 wenn CV
    if (gateId == 0) digitalWrite(2, value);
    if (gateId == 1) digitalWrite(3, value);
    if (gateId == 2) digitalWrite(4, value);
    if (gateId == 3) digitalWrite(5, value);

    if (gateId == 4) {
      /*int dacValue = map(noteState, 0, 127, 0, 4095);
      sendValue(dacValue);*/
      sendCV(value);
    }
  }
}

void sendCV(int midiNote) {
  // Schrittgröße pro Halbton (für 1 V/Oct)
  const float stepsPerSemitone = 4096.0f / 60.0f; // 4096 steps für 5V = 60 Halbtöne max
  // Alternative exakter: 819.2 / 12 ≈ 68.27 steps
  // aber oben ist einfacher
  
  int semitone = midiNote - BASE_NOTE;   // Abstand zur Basisnote
  if (semitone < 0) semitone = 0;

  // CV-Berechnung
  int dacValue = (int)(semitone * stepsPerSemitone);

  // Clamp, damit nicht über 5 V rausgeht
  if (dacValue > 4095) dacValue = 4095;
  if (dacValue < 0) dacValue = 0;

  sendValue(dacValue);
}

void sendHeader() {

  digitalWrite(DA,0);
  CLOCK
  digitalWrite(DA,0);
  CLOCK
  digitalWrite(DA,1);
  CLOCK
  digitalWrite(DA,1);
  CLOCK
}

void sendValue(int dacValue) {
  
  digitalWrite(CS,0);
  sendHeader();
  for(int i=11;i>=0;i--){
    digitalWrite(DA,((dacValue&(1<<i)))>>i);
    CLOCK
  }
  digitalWrite(CS,1);
}

void parseMessage(char* msg) {
  char* token = strtok(msg, " ");
  if (token != NULL) {
    gateId = atoi(token);

    token = strtok(NULL, " ");
    if (token != NULL) {
      value = atoi(token);

      if (gateId == 0) {

        digitalWrite(2, value == 1);
      } 

      if (gateId == 1)  {
        digitalWrite(3, value == 1);
      }

      if (gateId == 2) {

        digitalWrite(4, value == 1);
      } 

      if (gateId == 3)  {
        digitalWrite(5, value == 1);
      }

      if(gateId == 4) {
        int dacValue = map(value, 0, 127, 0, 4095);
        sendValue(dacValue);
      }
    }
  }
}