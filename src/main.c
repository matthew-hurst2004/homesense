#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>

static const struct device *const sensor =
    DEVICE_DT_GET(DT_ALIAS(pressure_sensor));

int main(void)
{
    if (!device_is_ready(sensor)) {
        printk("BMP581 is not ready\n");
        return -1;
    }

    printk("BMP581 ready\n");

    int ret;
    struct sensor_value sensor_press;
    struct sensor_value sensor_temp;

    while (1)
    {
        ret = sensor_sample_fetch(sensor);
        if (ret != 0)
        {
            printk("Failed to get sample from device.\n\r");
            continue;
        }

        ret = sensor_channel_get(sensor, SENSOR_CHAN_PRESS, &sensor_press);
        ret = sensor_channel_get(sensor, SENSOR_CHAN_AMBIENT_TEMP, &sensor_temp);
        printf("Pressure: %.2f hPa; Temperature: %.2f C\n",
            sensor_value_to_double(&sensor_press) * 10.0,
            sensor_value_to_double(&sensor_temp));

        k_sleep(K_SECONDS(1));
    }

    return 0;
}