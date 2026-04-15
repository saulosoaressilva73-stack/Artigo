/Program for plasma torch control, part of Saulo’s master's research.
 * Adding control via buttons.                                                                                                                                                                                              * Adding display /
 //############################################################################/
/* Library inclusion /
 //############################################################################
 /#include <LiquidCrystal_I2C.h> /############################################################################
 ///Creating the lcd object/ //############################################################################
 /LiquidCrystal_I2C lcd(0x27, 16, 2); // Endereço I2C do LCD /############################################################################/                                                     / defines  /                                             /########################################################################### /                                       #define pwm1 (1 << PB0) //turn on/off PB0 -> digital port 8 (D8) on Arduino                                                                        #define btset   PD2    //Defining digital port PD2 (or D2) as btset                                                                                          #define btmais  PD3     //Defining digital port PD3 (or D3) as btmais                                                                                           #define btmenos PD4     //Defining digital port PD4 (or D4) as  btmenos
/ ############################################################################
 /// global variables: /
 //############################################################################
 unsigned long timeup = 10;       //Plasma duration time                                                                                                           unsigned long dtpc = 50;          //Duty cycle in % (percentage)                                                                                                         float Fcalc = 0;                 //Calculated frequency                                                                                                             unsigned int dtmax = 120;        //total number of time bases per cycle                                                                                            unsigned int dt = dtmaxdtpc/100; //number of time bases for high level port
 unsigned long of = 100;           //overflow for selected frequency
 unsigned int ct = 0;             //Time base count for 1 PWM cycle
 float freq = 550;                 //Frequency variable set by the user
 unsigned long Fclock = 16e6;     //External crystal clock for Arduino Nano
 uint8_t seta[8] = {0x08,0x04,0x02,0x7F,0x02,0x04,0x08}; //arrow character matrix for lcd
 /############################################################################/
 /Function prototypes:/
 /############################################################################/
 void startTimer2();
 void stopTimer2();
 void startPWM();
 void plasma();
 void setfreq();
 void setduty();
 void settime();
 /############################################################################/
/* Function and interrupt vector setup /
 //############################################################################
 /ISR(TIMER2_OVF_vect)  //overflow interrupt vector for Timer2                                                                                              {                                                                                                                                                                                                 TCNT2 = of;         //initialize timer2 at of                                                                                                                                                        ct += 1;           //increment time base count during the cycle                                                                                                           if (ct == 1) {                                                                                                                                                                           PORTB ^= pwm1;    //toggle port state, turns on at this point                                                                                                                   }                                                                                                                                                                                                          if (ct == dt) {                                                                                                                                                                           PORTB ^= pwm1;    //toggle port state, turns off at this point                                                                                              }                                                                                                                                                                                                        if (ct >= dtmax) {                                                                                                                                                                           ct = 0;            //reset count for new cycle                                                                                                                                      }                                                                                                                                                                                              }  //end ISR                                                   /############################################################################
 // Setup
 //############################################################################
 /void setup() {                                                                                                                                                              pinMode(btset   , INPUT_PULLUP);  //D2 as input with internal pullup                                                          pinMode(btmais  , INPUT_PULLUP);  //D3 as input with internal pullup                                                                            pinMode(btmenos , INPUT_PULLUP);   //D4 as input with internal pullup                                                                               pinMode(8, OUTPUT);               //sets digital port 8 as output                                                                                                            / Interrupt vector from timer 2 to generate plasma torch pwm*/
   cli();          //disable global interrupt
   TCCR2A = 0x00;  //timer2 in normal mode
   TCCR2B = 0x01;  //timer2 normal and prescaler 1:1
   TCNT2 = 0;     //initialize timer2, overflow (of)
   sei();          //enable global interrupt*/
     // Initializing the LCD
   lcd.init();
   lcd.backlight();
   lcd.clear();
   lcd.createChar(0, seta);
 }/end setup()/
 /############################################################################/
/* Infinite loop*/
 /############################################################################/
 void loop() {
   lcd.setCursor(1, 0);
   lcd.print("F");
   lcd.setCursor(11, 0);
   lcd.print("D");
   lcd.setCursor(15, 0);
   lcd.print("%");
   lcd.setCursor(1,1);
   lcd.print("T");
   lcd.setCursor(8,1);
   lcd.print("s");
   lcd.setCursor(10,1);
   lcd.print("startPWM");
   if (freq >= 100){
     lcd.setCursor(3,0);
     float Faux = freq/1000;
     lcd.print(Faux,2);
     lcd.setCursor(7, 0);
     lcd.print("kHz");
   }
   else {
     lcd.setCursor(2,0);
     lcd.print("   ");
     lcd.setCursor(5,0);
     lcd.print(freq,0);
     lcd.setCursor(8, 0);
     lcd.print("Hz");
   }
   lcd.setCursor(13,0);
   lcd.print(dtpc);
   lcd.setCursor(3,1);
   lcd.print(timeup);
   if (!digitalRead(btset)){
     delay(500);
     setfreq();
   }
 } /end loop()/
 /############################################################################/
/Function development:/
 /############################################################################/
/* Function called to turn on the plasma torch*/
 /############################################################################/
 void plasma(){
   int temporestante = timeup;
   lcd.setCursor(0,0);
   lcd.print(" ");
   lcd.setCursor(2, 1);
   lcd.print("                ");
   delay(200);
   startTimer2();
   unsigned long anteriormillis = millis();
   unsigned long atualmillis = millis();
   while (temporestante > 0) {
     atualmillis = millis();
     if (atualmillis - anteriormillis >= 1000){
       temporestante -= 1;
       lcd.setCursor(3, 1);
       if (temporestante > 9) lcd.print("   ");
       else lcd.print("     ");
       lcd.print(temporestante);
       anteriormillis = millis();
     }
   }
   stopTimer2();
   lcd.clear();
   delay(100);
 }/end plasma()/
 /############################################################################/
/* Function to set plasma torch pwm frequency*/
 /############################################################################/
 void setfreq(){
   lcd.clear();
   lcd.setCursor(0,0);
   lcd.write((byte)0);
   lcd.setCursor(1, 0);
   lcd.print("F");
   if (freq >= 100){
     lcd.setCursor(7, 0);
     lcd.print("kHz");
   }
   else {
     lcd.setCursor(7, 0);
     lcd.print(" Hz");
   }
   lcd.setCursor(11, 0);
   lcd.print("D");
   lcd.setCursor(15, 0);
   lcd.print("%");
   lcd.setCursor(1,1);
   lcd.print("T");
   lcd.setCursor(8,1);
   lcd.print("s");
   lcd.setCursor(10,1);
   lcd.print("startPWM");
   if (freq >= 100){
     lcd.setCursor(3,0);
     float(freq);
     float Faux = freq/1000;
     lcd.print(Faux,2);
     lcd.setCursor(7, 0);
     lcd.print("kHz");
   }
   else {
     lcd.setCursor(2,0);
     lcd.print("   ");
     lcd.setCursor(5,0);
     lcd.print(freq,0);
     lcd.setCursor(8, 0);
     lcd.print("Hz");
   }
   lcd.setCursor(13,0);
   lcd.print(dtpc);
   lcd.setCursor(3,1);
   lcd.print(timeup);
   while(digitalRead(btset)){
     if (!digitalRead(btmais) & freq < 100 & freq >= 50){
       freq += 10;
       delay(200);
     }
     if (!digitalRead(btmenos) & freq > 50 & freq <= 100){
       freq -= 10;
       delay(200);
     }
     if (!digitalRead(btmais) & freq >= 100 & freq < 1600){
       freq += 50;
       delay(200);
     }
     if (!digitalRead(btmenos) & freq > 100){
       freq -= 50;
       delay(200);
     }
     if (freq >= 100){
       lcd.setCursor(3,0);
       float Faux = freq/1000;
       lcd.print(Faux,2);
       lcd.setCursor(7, 0);
       lcd.print("kHz");
     }
     else {
       lcd.setCursor(2,0);
       lcd.print("   ");
       lcd.setCursor(7, 0);
       lcd.print(" Hz");
       lcd.setCursor(5,0);
       lcd.print(freq,0);
     }
     float aux = Fclock/((286 - of)  freq);                                                                                                                                       dtmax = round(aux);                                                                                                                                                                   (int)dtmax;                                                                                                                                                                                       Fcalc = Fclock/((286-of) dtmax);                                                                                                                                                      }  if (!digitalRead(btset)){                                                                                                                                                                  delay(500);                                                                                                                                                                                     lcd.setCursor(0,0);                                                                                                                                                             lcd.print(" ");                                                                                                                                                                    delay(50);                                                                                                                                                                                setduty();                                                                                                                                                                                                      }                                                                                                                                                                                                                               }/ end setfreq()/                              /############################################################################/
/* Function to set torch pwm duty cycle*/
 /############################################################################/
 void setduty(){
   lcd.setCursor(10,0);
   lcd.write((byte)0);
   while(digitalRead(btset)){
     if (!digitalRead(btmais) & dtpc < 90){
       dtpc += 10;
       delay(200);
     }
     if (!digitalRead(btmenos) & dtpc > 10){
       dtpc -= 10;
       delay(200);
     }
     lcd.setCursor(13, 0);
     lcd.print(dtpc);
   }
   if (!digitalRead(btset)){
     int auxdt = dtmaxdtpc1.05/100; //1.05 --> corrects duty cycle value
     dt = round(auxdt);
     delay(500);
     lcd.setCursor(9,0);
     lcd.print(" ");
     delay(50);
     settime();
   }
 }/end setduty()/
 /############################################################################/
/* Function to set the amount of time, in seconds, the torch stays on*/
 /############################################################################/
 void settime(){
   lcd.setCursor(0,1);
   lcd.write((byte)0);
   while(digitalRead(btset)){
     if (!digitalRead(btmais)){
       timeup += 10;
       delay(150);
     }
     if (!digitalRead(btmenos) & timeup > 0){
       timeup -= 10;
       delay(150);
     }
     lcd.setCursor(3, 1);
     lcd.print(timeup);
   }
   if (!digitalRead(btset)){
       delay(500);
       lcd.setCursor(0,1);
       lcd.print(" ");
       delay(50);
       startPWM();
   }
 }/end settime()/
 /############################################################################/
 /* Function for PWM start screen /
 //############################################################################
 /void startPWM(){                                                                                                                                                         lcd.clear();                                                                                                                                                                       delay(500);                                                                                                                                                                                 while (digitalRead(btset)) {                                                                                                                                     lcd.setCursor(0, 0);                                                                                                                                                           lcd.print("Turn on Plasma?");                                                                                                                                  lcd.setCursor(0, 1);                                                                                                                                                        lcd.print("+ ligar - voltar");                                                                                                                                                                 if (!digitalRead(btmais)) {                                                                                                                                                  delay(50);                                                                                                                                                                         lcd.clear();                                                                                                                                                           lcd.setCursor(0,0);                                                                                                                                                               lcd.print(" ");                                                                                                                                                             lcd.setCursor(1, 0);                                                                                                                                                           lcd.print("F");                                                                                                                                                               lcd.setCursor(8, 0);                                                                                                                                                                      lcd.print("Hz");                                                                                                                                                         lcd.setCursor(11, 0);                                                                                                                                                              lcd.print("D");                                                                                                                                                           lcd.setCursor(15, 0);                                                                                                                                                       lcd.print("%");                                                                                                                                                     lcd.setCursor(1,1);                                                                                                                                                          lcd.print("T");                                                                                                                                                       lcd.setCursor(8,1);                                                                                                                                                       lcd.print("s");                                                                                                                                                      lcd.setCursor(10,1);                                                                                                                                      lcd.print("startPWM");                                                                                                                                                                     if (freq >= 100){                                                                                                                                                    lcd.setCursor(3,0);                                                                                                                                                                      float Faux = freq/1000;                                                                                                                                                  lcd.print(Faux,2);                                                                                                                                                                      lcd.setCursor(7, 0);                                                                                                                                                   lcd.print("kHz");                                                                                                                                                                            }                                                                                                                                                                                                  else {                                                                                                                                                                     lcd.setCursor(2,0);                                                                                                                                                               lcd.print("   ");                                                                                                                                                      lcd.setCursor(5,0);                                                                                                                                                      lcd.print(freq,0);                                                                                                                                                                            }                                                                                                                                                                         lcd.setCursor(13,0);                                                                                                                                                  lcd.print(dtpc);                                                                                                                                                     lcd.setCursor(3,1);                                                                                                                                                lcd.print(timeup);                                                                                                                                                             delay(50);                                                                                                                                                                            plasma();                                                                                                                                                                                             }    if (!digitalRead(btmenos)) {                                                                                                                                        lcd.clear();                                                                                                                                                                             break;                                                                                                                                                                                                   }                                                                                                                                                                                                     }                                                                                                                                                                                                        }/ end startPWM()/                       /############################################################################
// Function to enable Timer2 lnterrupt /############################################################################
 /void startTimer2() {  cli();          // Disables global interrupts                                                                                           TIMSK2 |= (1 << TOIE2);  // Disables Timer2 overflow interrupt                                                                                                sei();        // Re-enables global interrupts
 end startTimer2()
