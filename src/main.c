/*
Программа демонстрирует возможности отладки аппаратно-программной системы 
на базе zedboard без управления ОС (baremetal)

Программа выполняет следующие действия:
* инициаизация UART (баудрейт 115200) и платформы в целом
* вход и выход из программы сопровождается сообщением в консоль
 */

#include "platform.h"
#include "xparameters.h"
#include "xil_printf.h"

int main()
{
	init_platform();

    xil_printf("\nApp has started\r\n");

    if (init_gpio() != XST_SUCCESS) {
        xil_printf("GPIO initialization error!\r\n");
        cleanup_platform();
        return -1;
    }

    xil_printf("\nApp is finished\r\n");

    cleanup_platform();
    return 0;
}