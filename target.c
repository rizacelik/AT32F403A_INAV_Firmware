#include <stdint.h>
#include "platform.h"
#include "common/axis.h"
#include "drivers/io.h"
#include "drivers/timer.h"
#include "drivers/pwm_mapping.h"
#include "drivers/bus.h"

#include "io/piniobox.h"

void targetConfiguration(void)
{
    pinioBoxConfigMutable()->permanentId[0] = BOX_PERMANENT_ID_USER1;
}

timerHardware_t timerHardware[] = {
    DEF_TIM(TMR3, CH1, PA6, TIM_USE_OUTPUT_AUTO, 0, 0), // Motor 1
    DEF_TIM(TMR3, CH2, PA7, TIM_USE_OUTPUT_AUTO, 0, 0), // Motor 2
    DEF_TIM(TMR3, CH3, PB0, TIM_USE_OUTPUT_AUTO, 0, 0), // Motor 3
    DEF_TIM(TMR3, CH4, PB1, TIM_USE_OUTPUT_AUTO, 0, 0), // Motor 4

    DEF_TIM(TMR4, CH3, PB8, TIM_USE_SERVO,       0, 0), // Servo 1
    DEF_TIM(TMR4, CH4, PB9, TIM_USE_SERVO,       0, 0), // Servo 2

    DEF_TIM(TMR1, CH1, PA8, TIM_USE_LED,         0, 0), // WS2812 LED Strip
};

const int timerHardwareCount = sizeof(timerHardware) / sizeof(timerHardware[0]);







// #include <stdint.h>
// #include "platform.h"
// #include "common/axis.h"
// #include "drivers/io.h"
// #include "drivers/timer.h"
// #include "drivers/pwm_mapping.h"
// #include "drivers/bus.h"

// #include "sensors/gyro.h"

// // void targetPreInit(void)
// // {
// //     crm_periph_clock_enable(CRM_IOMUX_PERIPH_CLOCK, TRUE);
// //     gpio_pin_remap_config(SWJTAG_MUX_100, TRUE); // PB4'u JTAG'dan kurtar (SWD acik kalir)
// //     gpio_pin_remap_config(TMR3_GMUX_0010, TRUE);  // TMR3_CH1 -> PB4, TMR3_CH2 -> PB5 yonlendir
// // }

// void targetConfiguration(void)
// {
//     gyroConfigMutable()->looptime = 1000;
// }



// // 4 Motor PWM Çıkışı
// timerHardware_t timerHardware[] = {
//     // DEF_TIM(TMR3, CH4, PB1, TIM_USE_OUTPUT_AUTO, 0, 0), // Motor 1
//     // DEF_TIM(TMR4, CH3, PB8, TIM_USE_OUTPUT_AUTO, 0, 0), // Motor 2
//     // DEF_TIM(TMR3, CH1, PA6, TIM_USE_OUTPUT_AUTO, 0, 0), // Motor 3
//     // DEF_TIM(TMR1, CH1, PA8, TIM_USE_OUTPUT_AUTO, 0, 0), // Motor 4

//     DEF_TIM(TMR3, CH1, PB4,  TIM_USE_OUTPUT_AUTO, 0, 0), // S1 (Motor 1)
//     DEF_TIM(TMR3, CH2, PB5,  TIM_USE_OUTPUT_AUTO, 0, 0), // S2 (Motor 2)
//     DEF_TIM(TMR3, CH3, PB0,  TIM_USE_OUTPUT_AUTO, 0, 0), // S3 (Motor 3)
//     DEF_TIM(TMR3, CH4, PB1,  TIM_USE_OUTPUT_AUTO, 0, 0), // S4 (Motor 4)

//     // DEF_TIM(TMR3, CH1, PA6, TIM_USE_OUTPUT_AUTO, 0, 0), // Motor 1
//     // DEF_TIM(TMR3, CH2, PA7, TIM_USE_OUTPUT_AUTO, 0, 0), // Motor 2
//     // DEF_TIM(TMR3, CH3, PB0, TIM_USE_OUTPUT_AUTO, 0, 0), // Motor 3
//     // DEF_TIM(TMR3, CH4, PB1, TIM_USE_OUTPUT_AUTO, 0, 0), // Motor 4

// };

// const int timerHardwareCount = sizeof(timerHardware) / sizeof(timerHardware[0]);

