#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/sleep.h>

volatile uint8_t led_on = 0;

void timer1_init(void)
{
    // Timer1: wake every 1s
    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS12) | (1 << CS10); // CTC, prescaler 1024
    OCR1A = 15624;       // 1s interval (16MHz / 1024)
    TIMSK1 |= (1 << OCIE1A); // Enable compare A interrupt
}

void timer0_init(void)
{
    // Timer0: 0.1s interval
    // CTC mode
    // prescaler 1024
     // ~0.1s (16MHz / 1024 = 15625 Hz → 1562 counts = 0.1s)
     // Enable compare A interrupt
    TCCR0A = (1 << WGM01);  
    TCCR0B = (1 << CS02) | (1 << CS00); 
    OCR0A = 156;            
    TIMSK0 |= (1 << OCIE0A); 
}

ISR(TIMER1_COMPA_vect)
{
    // Wake-up event every 1s
    // Turn LED ON
    // Start Timer0 for 0.1s LED ON duration
    PORTB |= (1 << PORTB0);   
    led_on = 1;
    timer0_init();            
}

ISR(TIMER0_COMPA_vect)
{
    // Timer0 triggers after 0.1s
    // Turn LED OFF
    if (led_on)
    {
        PORTB &= ~(1 << PORTB0);  
        led_on = 0;

        //No clock source (Timer/Counter stopped)
        // Stop Timer0 to save power
        TCCR0B = 0;
    }
}

int main(void)
{
    // PB0 as output (LED)
    // Initialize Timer1
    // Enable global interrupts
    DDRB |= (1 << DDB0);    
    timer1_init();        
    sei();                  
    set_sleep_mode(SLEEP_MODE_IDLE);

    while (1) {
        sleep_enable();
        sleep_cpu();
        // Sleep until Timer1 or Timer0 interrupt      
        sleep_disable();
        // Continue after ISR
    }
}
