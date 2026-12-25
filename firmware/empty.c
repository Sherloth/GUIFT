#include "ti_msp_dl_config.h"
#include "key.h"

extern volatile unsigned char k1_tapped;
bool gyro_init(void);
void gyro_read(void);

#define STEP_MS 2000u

static const char *const motion[] = {
    "$spd:200,200,200,200#",
    "$spd:-200,-200,200,200#",
    "$spd:200,200,200,200#",
    "$spd:200,200,-200,-200#"
};
static const char stop[] = "$spd:0,0,0,0#";

static void send_motor(const char *s)
{
    while (*s) {
        DL_UART_Main_transmitDataBlocking(MOTOR_LINK_INST,
                                          (uint8_t)*s++);
    }
}

int main(void)
{
    SYSCFG_DL_init();
    NVIC_ClearPendingIRQ(TIMER_0_INST_INT_IRQN);
    NVIC_EnableIRQ(TIMER_0_INST_INT_IRQN);
    DL_TimerA_startCounter(TIMER_0_INST);

    unsigned running = 0;
    unsigned step = 0;
    uint32_t started = Get_Time();
    send_motor(stop);

    delay_cycles(3200000); // allow sensor to power up
    bool gyro_ok = gyro_init();
    uint32_t last_gyro = Get_Time();

    while (1) {
        uint32_t now = Get_Time();

        if (k1_tapped) {
            k1_tapped = 0;
            running = !running;
            step = 0;
            started = now;
            send_motor(running ? motion[0] : stop);
        }

        if (running && now - started >= STEP_MS) {
            step = (step + 1u) % 4u;
            started = now;
            send_motor(motion[step]);
        }

        if (now - last_gyro >= (gyro_ok ? 100u : 1000u)) {
            last_gyro = now;
            if (gyro_ok)
                gyro_read();
            else
                gyro_ok = gyro_init();
        }
    }
}
