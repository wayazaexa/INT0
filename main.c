#include <avr/io.h>
#include <avr/interrupt.h>

#define LED_PIN PD1

int main(void) {
    DDRD |= _BV(LED_PIN); // Sätt PD1 till output
    DDRD &= ~_BV(PD2); // Sätt PD2 (INT0 pinnen) till input

    /* Som en variant triggar vi nu på VARJE edge, vilket betyder att vi vill sätta ISC01 till 0 och ISC00 till 1
        i EICRA-registret (enligt sida 54).
        ISC01 bör redan vara 0, men för säkerhets skull sätter vi den också.
    */
    EICRA |= _BV(ISC00);
    EICRA &= ~_BV(ISC01);

    // Nästa steg för att slå igång INT0 är att sätta rätt bit i EIMSK (enligt sida 55)
    EIMSK |= _BV(INT0);

    sei(); // Tredje steget: Slå igång interrupts globalt

    while(1) {} // Tom loop
}

ISR (INT0_vect) {
    PORTD ^= _BV(LED_PIN); // Flippa utsignalen till LEDn när INT0 triggar
}