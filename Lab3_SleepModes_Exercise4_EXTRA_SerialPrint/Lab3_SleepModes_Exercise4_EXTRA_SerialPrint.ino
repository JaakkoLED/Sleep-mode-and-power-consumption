#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/sleep.h>
#include <avr/power.h>

volatile uint8_t wake_flag = 0;
uint16_t adc_value = 0;

void adc_init(void)
{
  //Only REFS0 set, MUX-bits = 0000
  //Channel ADC0 (Pin A0)
  //ADEN = ADC enable
  //ADPSx = Determines the division factor between the system clock freq. and the input clock to the ADC
  //128 is good prescale (Slower but more accurate)
  // Smaller prescale = faster but less accurate
  ADMUX = (1 << REFS0);              
  ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1); 
}

uint16_t adc_read(void)
{
  ADCSRA |= (1 << ADSC);
  while (ADCSRA & (1 << ADSC));
  return ADC;
}

void int0_init(void)
{
  // Falling edge
  // Enable INT0 (D2)
  EICRA |= (1 << ISC01);  
  EIMSK |= (1 << INT0);  
}

ISR(INT0_vect)
{
  // Set flag when button pressed
  wake_flag = 1;  
}

void setup()
{
  Serial.begin(9600);

  // Enable pull-up on INT0
  PORTD |= (1 << PORTD2); 

  adc_init();
  int0_init();
  sei();
  set_sleep_mode(SLEEP_MODE_PWR_DOWN);
}

void loop()
{
    
    if (wake_flag == 0)
    {
      sleep_enable();
      sleep_cpu();      
      sleep_disable();
    }

    
    if (wake_flag == 1)
    {
      power_adc_enable();
      adc_value = adc_read();
      power_adc_disable();

      Serial.print("A0 value: ");
      Serial.println(adc_value);

      wake_flag = 0;
    }
}