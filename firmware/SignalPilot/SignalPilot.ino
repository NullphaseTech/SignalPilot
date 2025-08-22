#define DA 11
#define CL 13
#define CS 10 
#define CLOCK digitalWrite(CL,1); digitalWrite(CL,0);

const byte BUFFER_SIZE = 32;
char inputBuffer[BUFFER_SIZE];
byte inputPos = 0;

int midiNote = 0;
int noteState = 0;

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

void loop() {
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

void sendValue(int value) {
  
  digitalWrite(CS,0);
  sendHeader();
  for(int i=11;i>=0;i--){
    digitalWrite(DA,((value&(1<<i)))>>i);
    CLOCK
  }
  digitalWrite(CS,1);
}

void parseMessage(char* msg) {
  char* token = strtok(msg, " ");
  if (token != NULL) {
    midiNote = atoi(token);

    token = strtok(NULL, " ");
    if (token != NULL) {
      noteState = atoi(token);

      if (midiNote == 0) {

        digitalWrite(2, noteState == 1);
      } 

      if (midiNote == 1)  {
        digitalWrite(3, noteState == 1);
      }

      if (midiNote == 2) {

        digitalWrite(4, noteState == 1);
      } 

      if (midiNote == 3)  {
        digitalWrite(5, noteState == 1);
      }

      if(midiNote == 4) {
        int dacValue = map(noteState, 0, 127, 0, 4095);
        sendValue(dacValue);
      }
    }
  }
}