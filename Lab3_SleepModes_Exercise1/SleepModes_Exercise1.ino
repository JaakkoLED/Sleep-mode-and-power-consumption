#include <avr/io.h>
//For registers and I/O control

#include <avr/interrupt.h>
//For interrupt handling

#include <avr/sleep.h>
//// For sleep modes

#include <util/delay.h>
//For software delays

ISR(TIMER1_COMPA_vect)
{
    // Wake-up event: Timer1 compare match
    // Toggle LED ON for 0.1s, then OFF
    // Turn LED ON
     // Wait 0.1s (Blocks the ISR for 100 ms (0.1 s))
     // Turn LED OFF
    PORTB |= (1 << PORTB0);    
    _delay_ms(100);           
    PORTB &= ~(1 << PORTB0);   
}

void timer1_init()
{
    // Set CTC mode (Clear Timer on Compare Match)
    TCCR1B |= (1 << WGM12);

    // Set compare value for 1 second interval
    // Assuming 16 MHz clock, prescaler 1024:
    // 16,000,000 / 1024 = 15625 counts per second
    OCR1A = 15624;

    // Enable interrupt on compare match A
    TIMSK1 |= (1 << OCIE1A);

    // Start Timer1 with prescaler 1024
    TCCR1B |= (1 << CS12) | (1 << CS10);
}

int main(void)
{
  // Set PB0 as output (LED) (0 -> 1) Pin 8
  // Initialize Timer1
  // Enable global interrupts
    DDRB |= (1 << DDB0);  
    timer1_init();
    sei();                 

    // You can try other modes like PWR_DOWN
    //
    set_sleep_mode(SLEEP_MODE_IDLE); 

    while (1)
    {
        sleep_enable();
        sleep_cpu();   // MCU sleeps until ISR wakes it up
        sleep_disable();
        // After ISR, MCU returns here and goes back to sleep again
    }
}