#include <Arduino.h>
#define IR_Receiver 15
#define Read_pin 2
#define Write_pin 4
#define IR_Transmitter 5
constexpr uint16_t Max_Pulse=1000;
volatile bool Read_Flag=false;
volatile bool Write_Flag=false;
volatile uint32_t Events[Max_Pulse]={0};
volatile uint16_t Event_Counter=0;
volatile uint32_t Last_Edge=0;

void IRAM_ATTR Edge_Detect()
{
  uint32_t Current = micros();
  if(Read_Flag)
    Events[Event_Counter++]=Current;
}
void IRAM_ATTR Read_IR()
{
  Last_Edge=micros();
  Read_Flag=true;
  Event_Counter=0;
}
void IRAM_ATTR Write_IR()
{
  if(Event_Counter>0&&(!Read_Flag))
  Write_Flag=true;
}
void Transmitt_IR()
{
  bool state=HIGH;
  uint16_t i=0;
  Last_Edge=micros();
  while(i<Event_Counter)
  {
    if(i==0)
    {
      digitalWrite(IR_Transmitter,state);
      Last_Edge=micros();
      state=~state;
      i++;
    }
    if(micros()-Last_Edge >= Events[i]-Events[0])
    {
      digitalWrite(IR_Transmitter,state);
      state=~state;
      i++;
    }
  }
}
void setup() 
{
  Serial.begin(115200);
  pinMode(IR_Receiver, INPUT_PULLDOWN);
  pinMode(Read_pin, INPUT_PULLDOWN);
  pinMode(Write_pin, INPUT_PULLDOWN);
  attachInterrupt(digitalPinToInterrupt(IR_Receiver), Edge_Detect, CHANGE);
  attachInterrupt(digitalPinToInterrupt(Read_pin),Read_IR , HIGH);
  attachInterrupt(digitalPinToInterrupt(Write_pin),Write_IR , HIGH);
}

void loop() 
{
  if(Read_Flag==true&&Event_Counter>0&&micros()-Events[Event_Counter-1]>10000)
  {
    Read_Flag=false;
    Serial.println("Read Complete");
    for(uint16_t i=0;i<Event_Counter;i++)
    {
      if(i%2==0)
      Serial.print("High Pulse Started At : ");
      else
      Serial.print("Low PulseStarted At : ");
      Serial.println(Events[i]);
    }
  }
  if(Write_Flag==true)
  {
    Write_Flag=false;
    Transmitt_IR();
  }
}

