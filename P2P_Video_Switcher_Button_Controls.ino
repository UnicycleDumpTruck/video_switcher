#include <SoftwareSerial.h>
// Define SoftwareSerial pins (RX = 5, TX = 4)
SoftwareSerial Switcher(5, 4);

#define Cam1 7
#define Cam2  8
#define CanesVid 9

#define HIGH 1
#define LOW 0

int CamOrNaw = 1;
int Count = 0;

String sendMessage;
String receivedMessage;

void setup() {                                                           
  // put your setup code here, to run once:
  pinMode(Cam1, INPUT);
  pinMode(Cam2, INPUT);
  pinMode(CanesVid, INPUT);


    // Initialize hardware serial for USB debugging
  Serial.begin(115200);
                   
  // Initialize RS232 port. 
  // NOTE: SoftwareSerial is highly unreliable above 38400 baud.
  //named Switcher for easy remember
Switcher.begin(115200);
  
  Serial.println("RS232 Bridge Initialized.");

      delay(2000);
      Serial.println("Howdy World!");
      Switcher.print("power 1!");
      Switcher.write("s in source 1!");
      delay(2000);
      Switcher.print("s window source osd 0!");
      delay(5000);
      Switcher.write("s in source 2!");
      delay(5000);
      Switcher.write("s in source 1!");

  
}



void loop() {
  // put your main code here, to run repeatedly:

  // Forward data from RS232 device to PC Serial Monitor
  ReadSwitcher();

  if (digitalRead(Cam1)==LOW){
    //HDMI1
    Switcher.write("s in source 1!");
    Serial.println("Switch to HDMI 1");
    ReadSwitcher();
    delay(250);
    Count = 0;
    CamOrNaw=1;
  }else if(digitalRead(Cam2)==LOW){
    //HDMI2
    Switcher.write("s in source 2!");
    Serial.println("Switch to HDMI 2");
    ReadSwitcher();
    delay(250);
    Count = 0;
    CamOrNaw=1;
  }else if(digitalRead(CanesVid)==LOW){
    //HDMI3
    Switcher.write("s in source 3!");
    Serial.println("Switch to HDMI 3");
    ReadSwitcher();
    delay(250);
    CamOrNaw=0;
  }
   
   if (Count>30000){
    if(CamOrNaw==1){
      Serial.println("Time Out, Switch to Canes Video");
      Switcher.write("s in source 3!");
      Serial.println("Switch to HDMI 3");
      
      CamOrNaw=0;
      ReadSwitcher();
    }

   }else{
    Count= Count + 1;
    delay(2);
   }
  
  
}

void ReadSwitcher(){
    if (Switcher.available()) {
    Serial.write(Switcher.read());
  }
  
  // Forward commands from PC Serial Monitor to RS232 device
  if (Serial.available()) {
    Switcher.write(Serial.read());
  }
}
