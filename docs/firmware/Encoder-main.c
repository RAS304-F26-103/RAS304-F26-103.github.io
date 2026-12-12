#include <xc.h>
#include <stdint.h>

#pragma config WDTE = OFF
#pragma config LVP = ON

volatile int32_t encoder1_count = 0;
volatile int32_t encoder2_count = 0;

/* Index is previous A/B state followed by current A/B state. */
static const int8_t quadrature_delta[16] = {
     0,  1, -1,  0,
    -1,  0,  0,  1,
     1,  0,  0, -1,
     0, -1,  1,  0
};

static void update_encoder(volatile int32_t *count, uint8_t *previous,
                           uint8_t current)
{
    int8_t delta = quadrature_delta[(*previous << 2) | current];
    *previous = current;

    if ((delta > 0 && *count < INT32_MAX) ||
        (delta < 0 && *count > INT32_MIN)) {
        *count += delta;
    }
}

void main(void)
{
    LATAbits.LATA3 = 0;
    ANSELA &= (uint8_t)~0x18u;
    TRISAbits.TRISA3 = 0;
    TRISAbits.TRISA4 = 1;

    ANSELB &= (uint8_t)~0x0Fu;
    TRISB |= 0x0Fu;

    uint8_t pins = PORTB;
    uint8_t previous1 = pins & 0x03u;
    uint8_t previous2 = (pins >> 2) & 0x03u;

    for (;;) {
        pins = PORTB;
        update_encoder(&encoder1_count, &previous1, pins & 0x03u);
        update_encoder(&encoder2_count, &previous2, (pins >> 2) & 0x03u);
        LATAbits.LATA3 = (PORTAbits.RA4 == 0);
    }
}
