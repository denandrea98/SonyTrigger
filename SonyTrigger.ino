/*****************************************************
* TRIGGER TIMELAPSE PER SONY WX500 VERSIONE 1.0.0    *     
* Andrea De Nardi 15/06/2021                         * 
*****************************************************/

#include "ESPRotary.h";                 //libreria per la gestione encoder
#include <Wire.h>                       //libreria per comunicazione I2C
#include "SSD1306Wire.h"                //libreria per la gestione del display OLED

String versione = "1.0.0";              // versione SW

//Variabili GLOBALI
#define pnext 12                        // Encoder avanti
#define pprev 13                        // Encoder indietro
#define pok 14                          // Pulsante encoder
#define out 0 
bool s_pok;                             // Stato pulsante encoder
int frame = 1;
int maxframe = 1000;
int actualframe = 0;
int wait = 2;
int maxwait = 600;
int tdelayms = 100;
int actualtime = 0;
bool insert_mode = 0;
int stato = 0;
int bar = 0;
int statoout = 0;
//Encoder
ESPRotary r = ESPRotary(pprev, pnext);
float encoder = 0;
int page = 0;
int ms1_debounce = 0;
unsigned long ms1_debounce_t = 0;

unsigned long timer1 = 0;

//Display OLED
SSD1306Wire  display (0x3c, SDA, SCL);

void setup() {
  //Setup Seriale PC per diagnostica
  Serial.begin(115200);
  delay(2000);
  Serial.println("");

  //Setup display OLED
  display.init();
  display.flipScreenVertically();
  display.setTextAlignment(TEXT_ALIGN_LEFT);
  display.setFont(ArialMT_Plain_10);
  display.clear();
  
  //Setup IO
  pinMode(pok,INPUT);
  pinMode(out,OUTPUT);
  digitalWrite(out,HIGH);
}

void loop() {
  // Leggo lo stato del pulsante
  switch(ms1_debounce){
    case 0: 
      if(digitalRead(pok)==0){ 
        ms1_debounce_t=millis()+10;
        ms1_debounce=1;
      }
    break;
    case 1: 
      if(digitalRead(pok)==0&&millis()>=ms1_debounce_t){
        insert_mode=!insert_mode;
        ms1_debounce=2;
      }
      if(digitalRead(pok)==1){
        ms1_debounce=0;
      }

    break;    
    case 2: 
      if(digitalRead(pok)==1){
        ms1_debounce_t=millis()+100;
        ms1_debounce=3;
      }
    break;
    case 3: 
      if(digitalRead(pok)==1&&millis()>=ms1_debounce_t){
        ms1_debounce=0;
      }
      if(digitalRead(pok)==0){
        ms1_debounce=2;
      }
    break; 
  }
  // Leggo lo stato dell'encoder
  r.loop();
  if(insert_mode==0){                   // Se non sono in insert mode aggiorno lo stato della pagina
    if (r.getPosition()> encoder + 3){
      page++;
      encoder=r.getPosition();
      if (page>=8){
        page=1;
      }
    }
    if(r.getPosition()<encoder-3){
      page--;
      encoder=r.getPosition();
      if (page<=0){
        page=7;
      }
    }
  }
  
  // Calcolo il valore per la barra progressiva
  bar =  map(actualframe, 0, frame, 0, 100);
  // Calcolo il tempo rimanente
  if (stato != 0){
    actualtime = wait * (frame-actualframe) /60;
  }else{
    actualtime = wait * frame /60;
  }
  
  // Gestione Trigger
  if(stato==1&&actualframe<=frame){
    switch(statoout){
      case 0: 
        digitalWrite(out,LOW);
        actualframe=actualframe+1;
        timer1=millis()+tdelayms;
        statoout=1;
      break;
      case 1: 
        if (millis()>=timer1){
          digitalWrite(out,HIGH);
          timer1 = millis()+(wait*1000);
          statoout=2;
        }
      break;
      case 2: 
        if (millis()>=timer1){
          if (actualframe<frame){
            statoout=0;
          }

        }
      break;
    }
  }
  if(stato==2){
    digitalWrite(out,HIGH);
  }
  if(stato==3){
    digitalWrite(out,HIGH);
    actualframe=0;
    stato=0;
  }

  if(millis()>5000&&page==0){
    page=1;
  }
  switch(page){
    case 0:
      display.clear();
      display.setFont(Dialog_plain_12);
      display.setTextAlignment(TEXT_ALIGN_CENTER);
      display.drawString(64,0,"TRIGGER TIMELAPSE");
      display.drawString(64,15,"FOR SONY WX500");
      display.setFont(ArialMT_Plain_10);
      display.drawString(64,35,"By Andrea De Nardi");
      display.drawString(64,50,"Versione " + versione);
      display.display();
    break;
    case 1:
      if(insert_mode==1){
        stato=1;
        insert_mode=0;
      }
      display.displayOn();
      display.clear();
      display.setColor(WHITE);
      display.drawProgressBar(0, 2, 126, 6, bar);
      display.setFont(Dialog_plain_12);
      display.setTextAlignment(TEXT_ALIGN_LEFT);
      display.drawString(17,15,"frame");
      display.drawString(17,31,"wait");
      display.drawString(17,47,"time");
      display.fillRect(0,12,11,11);
      display.setColor(BLACK);
      display.setFont(My_Logo);
      display.setTextAlignment(TEXT_ALIGN_CENTER);
      display.drawString(5,12,"0");
      display.setColor(WHITE);
      display.drawString(5,25,"1");
      display.drawString(5,38,"2");
      display.drawString(5,51,"3");
      display.setFont(Dialog_plain_12);
      display.setTextAlignment(TEXT_ALIGN_LEFT);
      display.drawString(58,15, String(actualframe) + "/" + String(frame));
      display.drawString(58,31, String(wait) + " [s]");
      display.drawString(58,47, String(actualtime) + " [m]");
      display.display();
    break;
    case 2:
      if(insert_mode==1){
        stato=2;
        insert_mode=0;
      }
      display.displayOn();
      display.clear();
      display.setColor(WHITE);
      display.drawProgressBar(0, 2, 126, 6, bar);
      display.setFont(Dialog_plain_12);
      display.setTextAlignment(TEXT_ALIGN_LEFT);
      display.drawString(17,15,"frame");
      display.drawString(17,31,"wait");
      display.drawString(17,47,"time");
      display.fillRect(0,25,11,11);
      display.setColor(BLACK);
      display.setFont(My_Logo);
      display.setTextAlignment(TEXT_ALIGN_CENTER);
      display.drawString(5,25,"1");
      display.setColor(WHITE);
      display.drawString(5,12,"0");
      display.drawString(5,38,"2");
      display.drawString(5,51,"3");
      display.setFont(Dialog_plain_12);
      display.setTextAlignment(TEXT_ALIGN_LEFT);
      display.drawString(58,15, String(actualframe) + "/" + String(frame));
      display.drawString(58,31, String(wait) + " [s]");
      display.drawString(58,47, String(actualtime) + " [m]");
      display.display();
    break;
    case 3:
      if(insert_mode==1){
        stato=3;
        insert_mode=0;
      }
      display.displayOn();
      display.clear();
      display.setColor(WHITE);
      display.drawProgressBar(0, 2, 126, 6, bar);
      display.setFont(Dialog_plain_12);
      display.setTextAlignment(TEXT_ALIGN_LEFT);
      display.drawString(17,15,"frame");
      display.drawString(17,31,"wait");
      display.drawString(17,47,"time");
      display.fillRect(0,38,11,11);
      display.setColor(BLACK);
      display.setFont(My_Logo);
      display.setTextAlignment(TEXT_ALIGN_CENTER);
      display.drawString(5,38,"2");
      display.setColor(WHITE);
      display.drawString(5,12,"0");
      display.drawString(5,25,"1");
      display.drawString(5,51,"3");
      display.setFont(Dialog_plain_12);
      display.setTextAlignment(TEXT_ALIGN_LEFT);
      display.drawString(58,15, String(actualframe) + "/" + String(frame));
      display.drawString(58,31, String(wait) + " [s]");
      display.drawString(58,47, String(actualtime) + " [m]");
      display.display();
    break;
    case 4:
      if(insert_mode==0){
        display.displayOn();
        display.clear();
        display.setColor(WHITE);
        display.drawProgressBar(0, 2, 126, 6, bar);
        display.setFont(Dialog_plain_12);
        display.setTextAlignment(TEXT_ALIGN_LEFT);
        display.drawString(17,15,"frame");
        display.drawString(17,31,"wait");
        display.drawString(17,47,"time");
        display.fillRect(0,51,11,11);
        display.setColor(BLACK);
        display.setFont(My_Logo);
        display.setTextAlignment(TEXT_ALIGN_CENTER);
        display.drawString(5,51,"3");
        display.setColor(WHITE);
        display.drawString(5,12,"0");
        display.drawString(5,25,"1");
        display.drawString(5,38,"2");
        display.setFont(Dialog_plain_12);
        display.setTextAlignment(TEXT_ALIGN_LEFT);
        display.drawString(58,15, String(actualframe) + "/" + String(frame));
        display.drawString(58,31, String(wait) + " [s]");
        display.drawString(58,47, String(actualtime) + " [m]");
        display.display();
      }else{
        display.displayOff();
      }

    break;
    case 5:
      if(insert_mode==1&&stato==0){
        if(r.getPosition()>encoder+3){
          frame=frame+10;
          encoder=r.getPosition();
        }
        if(r.getPosition()<encoder-3){
          frame=frame-10;
          encoder=r.getPosition();
        }
        if(frame==11){
          frame=10;
        }
      }
      frame = constrain(frame, 1, maxframe);
      display.displayOn();
      display.clear();
      display.setColor(WHITE);
      display.drawProgressBar(0, 2, 126, 6, bar);
      display.setFont(Dialog_plain_12);
      display.setTextAlignment(TEXT_ALIGN_LEFT);
      display.drawString(17,15,"frame");
      display.drawString(17,31,"wait");
      display.drawString(17,47,"time");
      display.fillRect(56,16,70,13);
      display.setColor(BLACK);
      display.setFont(Dialog_plain_12);
      display.setTextAlignment(TEXT_ALIGN_LEFT);
      display.drawString(58,15, String(actualframe) + "/" + String(frame));
      display.setColor(WHITE);
      display.drawString(58,31, String(wait) + " [s]");
      display.drawString(58,47, String(actualtime) + " [m]");
      display.setFont(My_Logo);
      display.setTextAlignment(TEXT_ALIGN_CENTER);
      display.drawString(5,12,"0");
      display.drawString(5,25,"1");
      display.drawString(5,38,"2");
      display.drawString(5,51,"3");
      display.display();
    break;
    case 6:
      if(insert_mode==1&&stato==0){
        if(r.getPosition()>encoder+3){
          wait=wait+2;
          encoder=r.getPosition();
        }
        if(r.getPosition()<encoder-3){
          wait=wait-2;
          encoder=r.getPosition();
        }
        if(wait==0){
          wait=2;
        }
      }
      wait = constrain(wait, 2, maxwait);
      display.displayOn();
      display.clear();
      display.setColor(WHITE);
      display.drawProgressBar(0, 2, 126, 6, bar);
      display.setFont(Dialog_plain_12);
      display.setTextAlignment(TEXT_ALIGN_LEFT);
      display.drawString(17,15,"frame");
      display.drawString(17,31,"wait");
      display.drawString(17,47,"time");
      display.fillRect(56,32,70,13);
      display.setColor(BLACK);
      display.setFont(Dialog_plain_12);
      display.setTextAlignment(TEXT_ALIGN_LEFT);
      display.drawString(58,31, String(wait) + " [s]");
      display.setColor(WHITE);
      display.drawString(58,15, String(actualframe) + "/" + String(frame));
      display.drawString(58,47, String(actualtime) + " [m]");
      display.setFont(My_Logo);
      display.setTextAlignment(TEXT_ALIGN_CENTER);
      display.drawString(5,12,"0");
      display.drawString(5,25,"1");
      display.drawString(5,38,"2");
      display.drawString(5,51,"3");
      display.display();
    break;
    case 7:
      if(insert_mode==1){
        insert_mode=0;
      }
      display.displayOn();
      display.clear();
      display.setColor(WHITE);
      display.drawProgressBar(0, 2, 126, 6, bar);
      display.setFont(Dialog_plain_12);
      display.setTextAlignment(TEXT_ALIGN_LEFT);
      display.drawString(17,15,"frame");
      display.drawString(17,31,"wait");
      display.drawString(17,47,"time");
      display.fillRect(56,48,70,13);
      display.setColor(BLACK);
      display.setFont(Dialog_plain_12);
      display.setTextAlignment(TEXT_ALIGN_LEFT);
      display.drawString(58,47, String(actualtime) + " [m]");
      display.setColor(WHITE);
      display.drawString(58,15, String(actualframe) + "/" + String(frame));
      display.drawString(58,31, String(wait) + " [s]");
      display.setFont(My_Logo);
      display.setTextAlignment(TEXT_ALIGN_CENTER);
      display.drawString(5,12,"0");
      display.drawString(5,25,"1");
      display.drawString(5,38,"2");
      display.drawString(5,51,"3");
      display.display();
    break;
  }
  delay(1);
}
