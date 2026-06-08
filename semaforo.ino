const int out_verde = 8;
const int out_naranja = 9;
const int out_rojo = 10;
const int in_boton = 2;

#define DelayLow    2000
#define DelayHigh   5000

int intervalTime;
int nextState = 0;
int currentState = 0;
int lastButtonPress = 0;

void setup() 
{
  Serial.begin(9600);

  pinMode(out_verde, OUTPUT);
  pinMode(out_naranja, OUTPUT);
  pinMode(out_rojo, OUTPUT);
  pinMode(in_boton, INPUT_PULLUP);
}

void loop() 
{
  int buttonState = digitalRead(in_boton);
  unsigned long currentTime = millis();

  if (buttonState == LOW && currentTime >= lastButtonPress) 
  {
    Serial.println("button pressed");
    lastButtonPress = currentTime + 500;
    
    if (currentState != 2 && currentState != 1) 
    {
      nextState = 1;
      intervalTime = currentTime; 
    }
  }

  if (currentTime >= intervalTime)
  {
    Serial.println("Cycle state");
    currentState = nextState;

    switch(currentState)
    {
      case 0:
      {
        VerdeState_Label:
        digitalWrite(out_rojo, LOW);
        digitalWrite(out_verde, HIGH);
        digitalWrite(out_naranja, LOW);

        intervalTime = currentTime + DelayHigh;
        nextState = 1;

        Serial.println("Verde");
        break;
      }
      case 1: 
      {
        digitalWrite(out_verde, LOW);
        digitalWrite(out_naranja, HIGH);
        digitalWrite(out_rojo, LOW);

        intervalTime = currentTime + DelayLow;
        nextState = 2;

        Serial.println("Naranja");
        break;
      }
      case 2:  // Rojo
      {
        digitalWrite(out_naranja, LOW);
        digitalWrite(out_rojo, HIGH);
        digitalWrite(out_verde, LOW);

        intervalTime = currentTime + DelayHigh;
        nextState = 0;

        Serial.println("Rojo");
        break;
      }
      default:
      {
        Serial.println("Noseqpaso");
        nextState = 0;
      }
    }
  }
}
