#ifndef HARDWARE_MAP_H_
#define HARDWARE_MAP_H_

#include <stdint.h>

#define NUM_ZONES      4U
#define MMIO_BASE_ADDR 0x20002000UL

typedef struct {
    volatile uint32_t LEDS;
    volatile uint32_t SWITCHES;  
    volatile uint32_t SENSOR_TEMP[NUM_ZONES]; 
    volatile uint32_t FAN_PWM[NUM_ZONES];     
} mmio_peripherals_t;

#define HW_MMIO ((volatile mmio_peripherals_t *)MMIO_BASE_ADDR)

#endif