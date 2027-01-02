#pragma once

#define TARGET_BOARD_IDENTIFIER "A403"
#define USBD_PRODUCT_STRING "AT32F403ACGU7"

// LED
#define LED0                    PC13
#define LED0_INVERTED

// Buzzer
#define USE_BEEPER
#define BEEPER                  PA13
#define BEEPER_INVERTED

// SPI2 - MPU6500 IMU & MAX7456 Analog OSD
#define USE_SPI
#define USE_SPI_DEVICE_2
#define SPI2_SCK_PIN            PB13
#define SPI2_MISO_PIN           PB14
#define SPI2_MOSI_PIN           PB15
#define SPI2_NSS_PIN            NONE

// MPU6000
#define USE_IMU_MPU6000
#define IMU_MPU6000_ALIGN       CW0_DEG
#define MPU6000_CS_PIN          PB12
#define MPU6000_SPI_BUS         BUS_SPI2

// MPU6500
#define USE_IMU_MPU6500
#define IMU_MPU6500_ALIGN       CW0_DEG
#define MPU6500_CS_PIN          PB12
#define MPU6500_SPI_BUS         BUS_SPI2

// ICM42605/ICM42688P
#define USE_IMU_ICM42605
#define IMU_ICM42605_ALIGN      CW0_DEG
#define ICM42605_SPI_BUS        BUS_SPI2
#define ICM42605_CS_PIN         PB12

// MPU9250   
#define USE_IMU_MPU9250
#define IMU_MPU9250_ALIGN       CW0_DEG
#define MPU9250_SPI_BUS         BUS_SPI2
#define MPU9250_CS_PIN          PB12

// BMI160
#define USE_IMU_BMI160
#define IMU_BMI160_ALIGN       CW270_DEG
#define BMI160_SPI_BUS         BUS_SPI2
#define BMI160_CS_PIN          PB12

// BMI270
#define USE_IMU_BMI270
#define IMU_BMI270_ALIGN        CW90_DEG
#define BMI270_SPI_BUS          BUS_SPI2
#define BMI270_CS_PIN           PB12

#define USE_OSD
#define USE_MAX7456
#define MAX7456_SPI_BUS         BUS_SPI2
#define MAX7456_CS_PIN          PA4

// External Blackbox SPI Flash Chip (via SPI2, CS = PA15)
#define USE_FLASHFS
#define USE_FLASH_M25P16
#define M25P16_SPI_BUS          BUS_SPI2
#define M25P16_CS_PIN           PA15
#define ENABLE_BLACKBOX_LOGGING_ON_SPIFLASH_BY_DEFAULT
#undef USE_USB_MSC

// PINIO (VTX Power Switch / Camera Switcher)
#define USE_PINIO
#define USE_PINIOBOX
#define PINIO1_PIN              PB2

#define USE_LED_STRIP
#define WS2811_PIN              PA8

// I2C1 - Barometer and Compass (Automatic Detection)
#define USE_I2C
#define USE_I2C_DEVICE_1
#define I2C1_SCL                PB6
#define I2C1_SDA                PB7

#define USE_BARO
#define BARO_I2C_BUS            BUS_I2C1
#define USE_BARO_ALL

// BMP280
#define USE_BARO_BMP280
#define USE_BARO_SPI_BMP280
#define BMP280_SPI_BUS          BUS_SPI2
#define BMP280_CS_PIN           PA14


#define USE_MAG
#define MAG_I2C_BUS             BUS_I2C1
#define USE_MAG_ALL

#define TEMPERATURE_I2C_BUS     BUS_I2C1

#define USE_RANGEFINDER
#define USE_RANGEFINDER_VL53L0X
#define RANGEFINDER_I2C_BUS     BUS_I2C1

#define PITOT_I2C_BUS           BUS_I2C1


// USB VCP + 4 hardware UART (USART1, USART2, USART3, UART7)
#define USE_VCP

#define USE_UART1
#define UART1_TX_PIN            PA9
#define UART1_RX_PIN            PA10

#define USE_UART2
#define UART2_TX_PIN            PA2
#define UART2_RX_PIN            PA3

#define USE_UART3
#define UART3_TX_PIN            PB10
#define UART3_RX_PIN            PB11

#define USE_UART7
#define UART7_TX_PIN            PB4
#define UART7_RX_PIN            PB3

#define SERIAL_PORT_COUNT       5 // VCP + UART1 + UART2 + UART3 + UART7

//Default Recipient Settings (UART2 -> PA3)
#define DEFAULT_RX_TYPE         RX_TYPE_SERIAL
#define SERIALRX_PROVIDER       SERIALRX_IBUS
#define SERIALRX_UART           SERIAL_PORT_USART2

// ADC (Battery Voltage and Current Sensor)
#define USE_ADC
#define ADC_INSTANCE            ADC1
#define ADC_CHANNEL_1_PIN       PA0
#define ADC_CHANNEL_2_PIN       PA1
#define ADC_CHANNEL_3_PIN       PA5
#define VBAT_ADC_CHANNEL        ADC_CHN_1
#define CURRENT_METER_ADC_CHANNEL ADC_CHN_2
#define AIRSPEED_ADC_CHANNEL    ADC_CHN_3

#define DEFAULT_FEATURES        (FEATURE_TX_PROF_SEL | FEATURE_VBAT | FEATURE_CURRENT_METER | FEATURE_TELEMETRY | FEATURE_OSD | FEATURE_LED_STRIP)

// Motor, Servo and WS2812 LED Strip
#define USE_DSHOT
#define MAX_PWM_OUTPUT_PORTS    7 // 4 Motor + 2 Servo + 1 LED Strip

// Mask of Usable IO Pins
#define TARGET_IO_PORTA         0xffff
#define TARGET_IO_PORTB         0xffff
#define TARGET_IO_PORTC         (BIT(13) | BIT(14) | BIT(15))
#define TARGET_IO_PORTD         (BIT(0) | BIT(1))
