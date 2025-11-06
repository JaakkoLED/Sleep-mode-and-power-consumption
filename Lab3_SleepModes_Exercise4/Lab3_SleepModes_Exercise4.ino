#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/sleep.h>
#include <avr/power.h>

volatile uint8_t wake_flag = 0;
uint16_t adc_value = 0;

void adc_init(void)
{
  // AVcc reference, ADC0 input
  // Enable ADC, prescaler 64
    ADMUX = (1 << REFS0);              
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1); 
}

uint16_t adc_read(void)
{
  // Start conversion
  // Wait until done
    ADCSRA |= (1 << ADSC);             
    while (ADCSRA & (1 << ADSC));      
    return ADC;
}

void int0_init(void)
{
  // INT0: falling edge
  // Enable INT0
    EICRA |= (1 << ISC01);            
    EIMSK |= (1 << INT0);              
}

ISR(INT0_vect)
{
  // Set flag when button pressed
    wake_flag = 1;                     
}

int main(void)
{
  // PB0 as LED output (optional)
  // Enable pull-up on INT0 (button input)
    DDRB |= (1 << DDB0);               
    PORTD |= (1 << PORTD2);            
    
    adc_init();
    int0_init();
    sei();                            

    set_sleep_mode(SLEEP_MODE_PWR_DOWN);

    while (1)
    {
        if (!wake_flag)
        {
            // Go to deep sleep
            sleep_enable();
            sleep_cpu();               // CPU sleeps until INT0 interrupt
            sleep_disable();
        }

        // MCU wakes here
        wake_flag = 0;
        power_adc_enable();            // Turn ADC on for measurement
        adc_value = adc_read();        // Read potentiometer
        power_adc_disable();           // Save power again

        // Optional LED blink to show activity
        PORTB |= (1 << PORTB0);
        for (volatile uint32_t i=0; i<20000; i++); // short visible blink
        PORTB &= ~(1 << PORTB0);
    }
}
