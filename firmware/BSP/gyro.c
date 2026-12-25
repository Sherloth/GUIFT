#include "ti_msp_dl_config.h"
#include <stdio.h>

#define SCL I2C_SCL_PIN
#define SDA I2C_SDA_PIN
#define GYRO_ADDR 0x68

// I2C: drive LOW, release for HIGH (external pull-ups).
static void line(uint32_t pin, bool high)
{
    if (high)
        DL_GPIO_disableOutput(I2C_PORT, pin);
    else {
        DL_GPIO_clearPins(I2C_PORT, pin);
        DL_GPIO_enableOutput(I2C_PORT, pin);
    }
    delay_cycles(160); // about 5 us at 32 MHz
}

static bool clock_high(void)
{
    line(SCL, true);
    for (int i = 0; i < 100; i++) {
        if (DL_GPIO_readPins(I2C_PORT, SCL)) return true;
        delay_cycles(160);
    }
    return false;
}

static bool start(void)
{
    line(SDA, true);
    if (!clock_high() || !DL_GPIO_readPins(I2C_PORT, SDA))
        return false;
    line(SDA, false);
    line(SCL, false);
    return true;
}

static void stop_bus(void)
{
    line(SCL, false);
    line(SDA, false);
    clock_high();
    line(SDA, true);
}

static bool write_byte(uint8_t value)
{
    for (int i = 0; i < 8; i++) {
        line(SDA, (value & 0x80) != 0);
        if (!clock_high()) return false;
        line(SCL, false);
        value <<= 1;
    }
    line(SDA, true);
    if (!clock_high()) return false;
    bool ack = !DL_GPIO_readPins(I2C_PORT, SDA);
    line(SCL, false);
    return ack;
}

static bool read_byte(uint8_t *value, bool ack)
{
    *value = 0;
    line(SDA, true);
    for (int i = 0; i < 8; i++) {
        if (!clock_high()) return false;
        *value = (*value << 1) |
            (DL_GPIO_readPins(I2C_PORT, SDA) != 0);
        line(SCL, false);
    }
    line(SDA, !ack);
    if (!clock_high()) return false;
    line(SCL, false);
    line(SDA, true);
    return true;
}

static bool write_reg(uint8_t reg, uint8_t value)
{
    bool ok = start() && write_byte(GYRO_ADDR << 1)
        && write_byte(reg) && write_byte(value);
    stop_bus();
    return ok;
}

static bool read_regs(uint8_t reg, uint8_t *data, int count)
{
    bool ok = start() && write_byte(GYRO_ADDR << 1)
        && write_byte(reg) && start()
        && write_byte((GYRO_ADDR << 1) | 1);

    for (int i = 0; ok && i < count; i++)
        ok = read_byte(&data[i], i < count - 1);

    stop_bus();
    return ok;
}

static void usb_send(const char *s)
{
    while (*s)
        DL_UART_Main_transmitDataBlocking(USB_LINK_INST,
                                          (uint8_t)*s++);
}

bool gyro_init(void)
{
    uint8_t id = 0;
    int error = 0;
    char out[80];

    DL_GPIO_disableOutput(I2C_PORT, SCL | SDA);

    if (!start()) error = 1;
    else if (!write_byte(GYRO_ADDR << 1)) error = 2;
    else if (!write_byte(0x75)) error = 3;
    else if (!start()) error = 4;
    else if (!write_byte((GYRO_ADDR << 1) | 1)) error = 5;
    else if (!read_byte(&id, false)) error = 6;

    stop_bus();
    snprintf(out, sizeof(out),
             "I2C error=%d ID=%d SCL=%d SDA=%d\r\n",
             error, (int)id,
             DL_GPIO_readPins(I2C_PORT, SCL) != 0,
             DL_GPIO_readPins(I2C_PORT, SDA) != 0);
    usb_send(out);

    if (error || (id != 0x68 && id != 0x70)) return false;
    return write_reg(0x6B, 0x01) && write_reg(0x1B, 0x00);
}

void gyro_read(void)
{
    uint8_t b[6];
    char out[80];

    if (!read_regs(0x43, b, 6)) {
        usb_send("GYRO read failed\r\n");
        return;
    }
    int16_t x = (int16_t)((b[0] << 8) | b[1]);
    int16_t y = (int16_t)((b[2] << 8) | b[3]);
    int16_t z = (int16_t)((b[4] << 8) | b[5]);

    snprintf(out, sizeof(out), "GYRO X=%d Y=%d Z=%d\r\n",
             (int)x, (int)y, (int)z);
    usb_send(out);
}
