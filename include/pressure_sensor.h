#ifndef PRESSURE_SENSOR_H
#define PRESSURE_SENSOR_H

#include <zephyr/drivers/sensor.h>

int pressure_sensor_init(void);

int pressure_sensor_read(struct sensor_value *pressure,
                         struct sensor_value *temperature);

#endif