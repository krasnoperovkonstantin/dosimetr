#include <avr/io.h>

volatile byte segmentsPortA;
volatile byte segmentsPortB;
volatile byte segmentsPortC;
volatile byte segmentsPortD;

volatile byte segment0Symbol;
volatile byte segment1Symbol;
volatile byte segment2Symbol;
volatile byte segment3Symbol;
volatile byte segment4Symbol;

volatile unsigned long value = 0;   // max 4,294,967,295
volatile unsigned long count = 0; 
volatile unsigned long second = 0; 

volatile byte demoValue = 0; 
volatile byte pipeline = 0; 
volatile byte displayRefreshCount = 0; 

volatile byte secondCount = 0;
volatile byte buttonValue = 0;
volatile byte buttonCount = 0; 
volatile byte showMode = 0; 
volatile byte showModeCount = 0; 

volatile byte displayTogle = 0; 
//volatile byte buttonCheck = 0; 


// 0 - demo test display
// 1 - count per second
// 2 - мкЗв в час нормальный радиационный фон 0,2 мкЗв в час.
// 3 - доза с момента включения мкЗв
// 4 - количство часов подсчета дозы 
// 5 - voltage battery
// 6 - pwm значение резистра паузы накачки высокого напряжения
// 7 - количство секунд подсчета дозы 
volatile byte mode = 0; 

volatile byte inverseSegment = 0; 

byte maskSegmentsPortA = 0b00000000;
byte maskSegmentsPortB = 0b00000000;
byte maskSegmentsPortC = 0b00000000;
byte maskSegmentsPortD = 0b00000000;

//    a
//  f   b 
//    g
//  e   c
//    d  dot

#define SYBMOL_COUNT 13

const byte font[SYBMOL_COUNT] = {
  // gfedcba
  0b00111111, // 0
  0b00000110, // 1
  0b01011011, // 2
  0b01001111, // 3
  0b01100110, // 4
  0b01101101, // 5
  0b01111101, // 6
  0b00000111, // 7
  0b01111111, // 8
  0b01101111, // 9
  0b00000000, // 10 empty
  0b01110011, // 11 P
  0b01000000, // 12 -
};
                            //    a    b    c    d    e    f    g
const char pinsSegment0Port[] = {'A', 'A', 'A', 'A', 'B', 'A', 'A'};
const byte pinsSegment0Bit[] = {  3,   4,   5,   7,   2,   2,   1};

const char pinsSegment1Port[] = {'B', 'B', 'B', 'B', 'B', 'B', 'A'};
const byte pinsSegment1Bit[] = {  5,   0,   6,   1,   3,   7,   6};

const char pinsSegment2Port[] = {'C', 'C', 'C', 'B', 'C', 'C', 'C'};
const byte pinsSegment2Bit[] = {  6,   0,   7,   4,   3,   1,   5};

const char pinsSegment3Port = 'C';
const byte pinsSegment3Bit = 2;

const char pinsDot1Port = 'D';
const byte pinsDot1Bit = 2;

const char pinsDot2Port = 'D';
const byte pinsDot2Bit = 3;

const char pinsMainPort = 'C';
const byte pinsMainBit = 4;

byte symbol0PortA[SYBMOL_COUNT];
byte symbol0PortB[SYBMOL_COUNT];
byte symbol0PortC[SYBMOL_COUNT];
byte symbol0PortD[SYBMOL_COUNT];

byte symbol1PortA[SYBMOL_COUNT];
byte symbol1PortB[SYBMOL_COUNT];
byte symbol1PortC[SYBMOL_COUNT];
byte symbol1PortD[SYBMOL_COUNT];

byte symbol2PortA[SYBMOL_COUNT];
byte symbol2PortB[SYBMOL_COUNT];
byte symbol2PortC[SYBMOL_COUNT];
byte symbol2PortD[SYBMOL_COUNT];

byte symbol3PortA[SYBMOL_COUNT];
byte symbol3PortB[SYBMOL_COUNT];
byte symbol3PortC[SYBMOL_COUNT];
byte symbol3PortD[SYBMOL_COUNT];

byte symbol4PortA[SYBMOL_COUNT];
byte symbol4PortB[SYBMOL_COUNT];
byte symbol4PortC[SYBMOL_COUNT];
byte symbol4PortD[SYBMOL_COUNT];

void display_init (void)
{
  byte pinFontBit;
  byte maskFontBit;

  maskFontBit = 1 << pinsMainBit;
  switch(pinsMainPort) {
  case 'A':
    maskSegmentsPortA |= maskFontBit;
    break;
  case 'B':
    maskSegmentsPortB |= maskFontBit;
    break;
  case 'C':
    maskSegmentsPortC |= maskFontBit;
    break;
  case 'D':
    maskSegmentsPortD |= maskFontBit;
    break;
  }

  for(byte i = 0; i < SYBMOL_COUNT; i++) {
    for(byte bit = 0; bit < 7; bit++) {

      pinFontBit = (1 & (font[i] >> bit)) << pinsSegment0Bit[bit];
      maskFontBit = 1 << pinsSegment0Bit[bit];
      switch(pinsSegment0Port[bit]) {
      case 'A':  
        symbol0PortA[i] |= pinFontBit;
        maskSegmentsPortA |= maskFontBit;
        break;
      case 'B':
        symbol0PortB[i] |= pinFontBit;
        maskSegmentsPortB |= maskFontBit;
        break;
      case 'C':
        symbol0PortC[i] |= pinFontBit;
        maskSegmentsPortC |= maskFontBit;
        break;
      case 'D':
        symbol0PortD[i] |= pinFontBit;
        maskSegmentsPortD |= maskFontBit;
        break;
      }
            
      pinFontBit = (1 & (font[i] >> bit)) << pinsSegment1Bit[bit];
      maskFontBit = 1 << pinsSegment1Bit[bit];
      switch(pinsSegment1Port[bit]) {
      case 'A':
        symbol1PortA[i] |= pinFontBit;
        maskSegmentsPortA |= maskFontBit;
        break;
      case 'B':
        symbol1PortB[i] |= pinFontBit;
        maskSegmentsPortB |= maskFontBit;
        break;
      case 'C':
        symbol1PortC[i] |= pinFontBit;
        maskSegmentsPortC |= maskFontBit;
        break;
      case 'D':
        symbol1PortD[i] |= pinFontBit;
        maskSegmentsPortD |= maskFontBit;
        break;
      }

      pinFontBit = (1 & (font[i] >> bit)) << pinsSegment2Bit[bit];
      maskFontBit = 1 << pinsSegment2Bit[bit];
      switch(pinsSegment2Port[bit]) {
      case 'A':
        symbol2PortA[i] |= pinFontBit;
        maskSegmentsPortA |= maskFontBit;
        break;
      case 'B':
        symbol2PortB[i] |= pinFontBit;
        maskSegmentsPortB |= maskFontBit;
        break;
      case 'C':
        symbol2PortC[i] |= pinFontBit;
        maskSegmentsPortC |= maskFontBit;
        break;
      case 'D':
        symbol2PortD[i] |= pinFontBit;
        maskSegmentsPortD |= maskFontBit;
        break;
      }
    }
  }
   
  maskFontBit = 1 << pinsSegment3Bit;
  switch(pinsSegment3Port) {
  case 'A':
    symbol3PortA[1] |= maskFontBit;
    maskSegmentsPortA |= maskFontBit;
    break;
  case 'B':
    symbol3PortB[1] |= maskFontBit;
    maskSegmentsPortB |= maskFontBit;
    break;
  case 'C':
    symbol3PortC[1] |= maskFontBit;
    maskSegmentsPortC |= maskFontBit;
    break;
  case 'D':
    symbol3PortD[1] |= maskFontBit;
    maskSegmentsPortD |= maskFontBit;
    break;
  }

  maskFontBit = 1 << pinsDot1Bit;
  switch(pinsDot1Port) {
  case 'A':
    symbol4PortA[1] |= maskFontBit;
    symbol4PortA[3] |= maskFontBit;
    maskSegmentsPortA |= maskFontBit;
    break;
  case 'B':
    symbol4PortB[1] |= maskFontBit;
    symbol4PortB[3] |= maskFontBit;
    maskSegmentsPortB |= maskFontBit;
    break;
  case 'C':
    symbol4PortC[1] |= maskFontBit;
    symbol4PortC[3] |= maskFontBit;
    maskSegmentsPortC |= maskFontBit;
    break;
  case 'D':
    symbol4PortD[1] |= maskFontBit;
    symbol4PortD[3] |= maskFontBit;
    maskSegmentsPortD |= maskFontBit;
    break;
  }

  maskFontBit = 1 << pinsDot2Bit;
  switch(pinsDot2Port) {
  case 'A':
    symbol4PortA[2] |= maskFontBit;
    symbol4PortA[3] |= maskFontBit;
    maskSegmentsPortA |= maskFontBit;
    break;
  case 'B':
    symbol4PortB[2] |= maskFontBit;
    symbol4PortB[3] |= maskFontBit;
    maskSegmentsPortB |= maskFontBit;
    break;
  case 'C':
    symbol4PortC[2] |= maskFontBit;
    symbol4PortC[3] |= maskFontBit;
    maskSegmentsPortC |= maskFontBit;
    break;
  case 'D':
    symbol4PortD[2] |= maskFontBit;
    symbol4PortD[3] |= maskFontBit;
    maskSegmentsPortD |= maskFontBit;
    break;
  }
  
  DDRA |= maskSegmentsPortA;
  DDRB |= maskSegmentsPortB;
  DDRC |= maskSegmentsPortC;
  DDRD |= maskSegmentsPortD;
  
  segment0Symbol = 10;
  segment1Symbol = 10;
  segment2Symbol = 10;
  segment3Symbol = 0;
  segment4Symbol = 0;
  
  decodeSegments();
}

void calcSymbols (void)
{
  switch (mode) {
  case 0:      // импульсов в секунду
    calcSymbolsValue(value);
    break;
  case 1:
    //выполняется когда  var равно 2
    break;
  default: 
    // выполняется, если не выбрана ни одна альтернатива 
    // default необязателен 
    calcSymbolsValue(value);
  }
}

void calcSymbolsValue (byte value)
{
  calcNumber(value);
}

void calcNumber (unsigned long numberValue)
{
  // 4,294,967,295 min 0.00 = 0 max 1999.00 = 199900
  byte r6 = numberValue / 100000;
  numberValue -= r6 * 100000;
  byte r5 = numberValue / 10000;
  numberValue -= r5 * 10000;
  byte r4 = numberValue / 1000;
  numberValue -= r4 * 1000;
  byte r3 = numberValue / 100;
  numberValue -= r3 * 100;
  byte r2 = numberValue / 10;
  byte r1 = numberValue - r2 * 10;
  if(r6 < 10) {
    if (r6 != 0) {
      if (r6 == 1) {        // 1xxx
        segment0Symbol = r3;
        segment1Symbol = r4;
        segment2Symbol = r5;
        segment3Symbol = 1;
        segment4Symbol = 0;
      } else {
        segment0Symbol = 10;
        segment1Symbol = 10;
        segment2Symbol = 10;
        segment3Symbol = 1;
        segment4Symbol = 0;
      }
    } else if (r5 != 0) {
      if (r5 == 1) {      // 1xx.x
        segment0Symbol = r2;
        segment1Symbol = r3;
        segment2Symbol = r4;
        segment3Symbol = 1;
        segment4Symbol = 1;
      } else {              // xxx
        segment0Symbol = r3;
        segment1Symbol = r4;
        segment2Symbol = r5;
        segment3Symbol = 0;
        segment4Symbol = 0;
      }
    }
    else if (r4 != 0) {      // xx.xx
      if (r4 == 1) {        // 1x.xx
        segment0Symbol = r1;
        segment1Symbol = r2;
        segment2Symbol = r3;
        segment3Symbol = 1;
        segment4Symbol = 2;
      } else {              // xx.x
        segment0Symbol = r2;
        segment1Symbol = r3;
        segment2Symbol = r4;
        segment3Symbol = 0;
        segment4Symbol = 1;
      }
    }
    else {                  // x.xx
      segment0Symbol = r1;
      segment1Symbol = r2;
      segment2Symbol = r3;
      segment3Symbol = 0;
      segment4Symbol = 2;
    }
  } else {                  // переполнен
      segment0Symbol = 10;
      segment1Symbol = 10;
      segment2Symbol = 10;
      segment3Symbol = 1;
      segment4Symbol = 0;
    }
}

void decodeSegments (void)
{

  segmentsPortA = symbol0PortA[segment0Symbol] | symbol1PortA[segment1Symbol] | symbol2PortA[segment2Symbol] | symbol3PortA[segment3Symbol] | symbol4PortA[segment4Symbol];
  segmentsPortB = symbol0PortB[segment0Symbol] | symbol1PortB[segment1Symbol] | symbol2PortB[segment2Symbol] | symbol3PortB[segment3Symbol] | symbol4PortB[segment4Symbol];
  segmentsPortC = symbol0PortC[segment0Symbol] | symbol1PortC[segment1Symbol] | symbol2PortC[segment2Symbol] | symbol3PortC[segment3Symbol] | symbol4PortC[segment4Symbol];
  segmentsPortD = symbol0PortD[segment0Symbol] | symbol1PortD[segment1Symbol] | symbol2PortD[segment2Symbol] | symbol3PortD[segment3Symbol] | symbol4PortD[segment4Symbol];
}

void writeSegments (void)
{
  PORTA = (PORTA & (~ maskSegmentsPortA)) | ((inverseSegment ^ segmentsPortA) & maskSegmentsPortA);
  PORTB = (PORTB & (~ maskSegmentsPortB)) | ((inverseSegment ^ segmentsPortB) & maskSegmentsPortB);
  PORTC = (PORTC & (~ maskSegmentsPortC)) | ((inverseSegment ^ segmentsPortC) & maskSegmentsPortC);
  PORTD = (PORTD & (~ maskSegmentsPortD)) | ((inverseSegment ^ segmentsPortD) & maskSegmentsPortD);
}

void timer0_init() {

          //FOC0 WGM00 COM01 COM00 WGM01 CS02 CS01 CS00
          //Using CTC MODE
          //WGM01 = 1
          //WGM00 = 0
  TCCR0 = 0b00001011;
  OCR0 = 155; // Output compare
  TCNT0 = 0;  // Start to count from zero
              // Enable overflow interrupt OCIE0

  // OCR1A = 1250;
  // OCR1B = 1250;
  // //      COM1A1 COM1A0 COM1B1 COM1B0 FOC1A FOC1B WGM11 WGM10
  // TCCR1A = (1 << COM1A1) | (1 << COM1B1) | (1 << WGM11);
  // //      ICNC1 ICES1    –      WGM13 WGM12 CS12 CS11 CS10
  // TCCR1B = (1 << WGM13) | (1 << WGM12);
  
  // ICR1 = 2499;

  TIMSK = 0b00000010; // Enable overflow interrupt OCIE0
}

void timer1_init() {
    // 1. Set OC1A (PD5) and OC1B (PD4) as output pins
    DDRD |= (1 << PD5);

    // 2. Configure Timer1 for Fast PWM mode (Mode 14)
    // WGM13:10 = 1110 -> (WGM13 in TCCR1B, WGM12 in TCCR1B, WGM11 in TCCR1A, WGM10 in TCCR1A)
    TCCR1A |= (1 << WGM11);
    TCCR1B |= (1 << WGM12) | (1 << WGM13);

    // 3. Set non-inverting PWM mode for OC1A and OC1B
    // COM1A1 = 1, COM1B1 = 1
    TCCR1A |= (1 << COM1A1);

    // 4. Set the PWM frequency by defining the TOP value in ICR1
    // For a 16MHz clock, setting ICR1 = 19999 gives a 400Hz frequency with a /64 prescaler.
    // Frequency = F_CPU / (prescaler * (1 + ICR1))
    // 400Hz = 16MHz / (64 * (1 + 19999))
    ICR1 = 1990;

    // 5. Set the prescaler and start the timer
    // CS12:10 = 011 -> /64 prescaler
    TCCR1B |= (1 << CS10);

     OCR1A = 2;
}

void timer2_init() {
  
}

int main (void)
{
  timer0_init(); 
  timer1_init(); 
  timer2_init(); 
  display_init();

 // DDRB |= (1 << PB5) | (1 << PB6); //pwm 400v


  sei(); //Enable global interrupts



  while(1){


    if(displayTogle) {
      if(PIND & 0b00000001) {    // кнопка отпущена
        if(buttonValue) {
          buttonValue = 0;
          showMode = 1;
        }
        if(showMode) {
          if(showModeCount == 0) {
            displayRefreshMode();
          }
          showModeCount ++;
          if (showModeCount > 50) {
            showMode = 0;
            showModeCount = 0;
          }
        } else {
          displayRefreshValue();
        }
      } else {                   // кнопка нажата
        if(buttonValue == 0) {
          displayRefreshMode();
          buttonValue = 1;
        }
        buttonCount ++;
        if (buttonCount > 200) {
          mode ++;
          buttonCount = 0;
          if(mode > 5) {
            mode = 1;
          }
          displayRefreshMode();
        }
      }    

      inverseSegment = ~ inverseSegment;
      writeSegments();
      displayTogle = 0;      
    }
  }; // Infinite loop  
}

ISR(INT0_vect) {

}

void displayDemoHandler(void) 
{
  switch(demoValue) {
    case 0:
      segment0Symbol = 8;
      segment1Symbol = 8;
      segment2Symbol = 8;
      segment3Symbol = 1;
      segment4Symbol = 3;
      break;
    case 1:
      segment0Symbol = 10;
      segment1Symbol = 10;
      segment2Symbol = 10;
      segment3Symbol = 0;
      segment4Symbol = 0;
      break;
    case 2:
      demoValue = 0;
      mode = 1;
      showMode = 1;
      break;
  }
  demoValue ++;
}

void displayCPSHandler(void)
{
  calcNumber(second);
}

void displayMZHHandler(void)
{
  calcNumber(second);
}

void displayDMZHandler(void)
{
  calcNumber(second);
}

void displayHourHandler(void)
{
  calcNumber(second / 3600);
}

void displayVoltageHandler(void)
{
  calcNumber(second);
}

void displayPwmHandler(void)
{
  calcNumber(ICR1);
}

void displaySecondHandler(void)
{
  calcNumber(second);
}

void displayMode(void)
{
  calcNumber(second);
}

void displayRefreshValue(void)
{
  displayRefreshCount++;
  if(displayRefreshCount > 10) {
    switch(mode) {
      case 0: // demo  
        displayDemoHandler();
        break;
      case 1:  // cps
        displayCPSHandler();
        break;
      case 2:  // мкЗв в час
        displayMZHHandler();
        break;
      case 3:  // доза мкЗв
        displayDMZHandler();
        break;
      case 4: // количество часов подсчета дозы
        displayHourHandler();
        break;
      case 5: // voltage
        displayVoltageHandler();
        break;
      case 6: // pwm
        displayPwmHandler();
        break;
      case 7: // second
        displaySecondHandler();
        break;
    }
    decodeSegments();
    displayRefreshCount = 0;
  }
}

void displayRefreshMode(void)
{
  segment0Symbol = mode;
  segment1Symbol = 12;
  segment2Symbol = 11;
  segment3Symbol = 0;
  segment4Symbol = 0;
  decodeSegments();
}

ISR(TIMER0_COMP_vect)
{
  secondCount ++;
  if(secondCount > 100) {
    second ++;
    secondCount = 0;
  }

  //buttonCheck = 1;

  // if(PIND & 0b00000001) {    // кнопка отпущена
  //   if(buttonValue) {
  //     buttonValue = 0;
  //     showMode = 1;
  //   }
  //   if(showMode) {
  //     if(showModeCount == 0) {
  //       displayRefreshMode();
  //     }
  //     showModeCount ++;
  //     if (showModeCount > 50) {
  //       showMode = 0;
  //       showModeCount = 0;
  //     }
  //   } else {
  //     displayRefreshValue();
  //   }
  // } else {                   // кнопка нажата
  //   if(buttonValue == 0) {
  //     displayRefreshMode();
  //     buttonValue = 1;
  //   }
  //   buttonCount ++;
  //   if (buttonCount > 200) {
  //     mode ++;
  //     buttonCount = 0;
  //     if(mode > 5) {
  //       mode = 1;
  //     }
  //     displayRefreshMode();
  //   }
  // }


  // inverseSegment = ~ inverseSegment;
  // writeSegments();
  displayTogle = 1;
}