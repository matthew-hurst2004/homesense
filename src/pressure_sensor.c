#include <errno.h>
#include <zephyr/device.h>
#include "pressure_sensor.h"

static const struct device *const sensor = DEVICE_DT_GET(DT_ALIAS(pressure_sensor));

int pressure_sensor_init(void)
{
    if (!device_is_ready(sensor))
    {
        return -ENODEV;
    }

    return 0;
}

int pressure_sensor_read(struct sensor_value *pressure, struct sensor_value *temperature)
{
    int ret;

    ret = sensor_sample_fetch(sensor);
    if (ret < 0)
    {
        return ret;
    }

    ret = sensor_channel_get(sensor, SENSOR_CHAN_PRESS, pressure);
    if (ret < 0)
    {
        return ret;
    }

    ret = sensor_channel_get(sensor, SENSOR_CHAN_AMBIENT_TEMP, temperature);
    if (ret < 0)
    {
        return ret;
    }

    return 0;
}