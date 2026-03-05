#pragma once

void sensor_init();
void sensorTask(void *pvParameters);

void sensor_get_latest_all(float *t, float *h, int *light);