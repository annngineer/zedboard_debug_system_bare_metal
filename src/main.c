/*
Программа демонстрирует возможности отладки аппаратно-программной системы 
на базе zedboard без управления ОС (baremetal)

Программа выполняет следующие действия:
* инициаизация UART (баудрейт 115200) и платформы в целом
* опрос кнопки в бесконченом цикле
* если детектировано нажатие кнопки, то моргнуть светодиодом 3 раза
* нажатие кнопки сопровождается сообщением в консоль
* вход в программу сопровождается сообщением в консоль

Функция моргания светодиодом вынесена в функцию для удобства испльзования.
 */

#include "platform.h"
#include "sleep.h"
#include "xparameters.h"
#include "xil_printf.h"
#include "xgpiops.h"

// Номер пина для LED0 на ZedBoard
#define LED_PIN 7 // MIO7 - LED9
#define BTN_PIN 50 // MIO50 - BTN8
#define PS_GPIO_ID XPAR_XGPIOPS_0_DEVICE_ID // ID контроллера GPIO

// Глобальный объект драйвера
XGpioPs gpio;

int init_gpio() {

    XGpioPs_Config *config;
    int status;

    // Получаем конфигурацию GPIO
    config = XGpioPs_LookupConfig(PS_GPIO_ID);
    if (!config) return XST_FAILURE;

    // Инициализируем драйвер
    status = XGpioPs_CfgInitialize(&gpio, config, config->BaseAddr);
    if (status != XST_SUCCESS) return XST_FAILURE;

    // Настраиваем LED пин как выход
    XGpioPs_SetDirectionPin(&gpio, LED_PIN, 1);      // 1 = выход
    XGpioPs_SetOutputEnablePin(&gpio, LED_PIN, 1);   // разрешить вывод

    // Настраиваем BTN пин как выход
    XGpioPs_SetDirectionPin(&gpio, BTN_PIN, 0);      // 0 = вход

    return XST_SUCCESS;
}

void blink_3_times() {
    for (int i = 0; i < 3; i++) {
        XGpioPs_WritePin(&gpio, LED_PIN, 1);  // вкл
        sleep(1);
        XGpioPs_WritePin(&gpio, LED_PIN, 0);  // выкл
        sleep(1);
    }
    xil_printf("Blink trice\r\n");
}

int main()
{
    int btn_state = 1;
    int prev_btn_state = 1;

    init_platform();

    xil_printf("\nApp has started\r\n");

    if (init_gpio() != XST_SUCCESS) {
        xil_printf("GPIO initialization error!\r\n");
        cleanup_platform();
        return -1;
    }

    while (1) {
        btn_state = XGpioPs_ReadPin(&gpio, BTN_PIN);

        if (prev_btn_state == 0 && btn_state == 1) {
            xil_printf("Button has been pressed\r\n");
            blink_3_times();
        }

        prev_btn_state = btn_state;
    }

    cleanup_platform();
    return 0;
}