#include <zephyr/kernel.h>
#include <stdio.h>
#include "pressure_sensor.h"

int main(void)
{
    struct sensor_value pressure;
    struct sensor_value temperature;

    int ret = pressure_sensor_init();

    if (ret < 0)
    {
        printk("Sensor initialization failed: %d\n", ret);
        return ret;
    }

    printk("Pressure sensor ready\n");

    while (1)
    {
        ret = pressure_sensor_read(&pressure, &temperature);

        if (ret == 0)
        {
            printf("Pressure: %.2f hPa; Temperature: %.2f C\n",
                   sensor_value_to_double(&pressure) * 10.0,
                   sensor_value_to_double(&temperature));
        }
        else
        {
            printk("Sensor read failed: %d\n", ret);
        }

        k_sleep(K_SECONDS(1));
    }

    return 0;
}