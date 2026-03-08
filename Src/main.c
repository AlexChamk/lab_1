#include <stdint.h>

typedef struct {
    uint32_t MODER;
    uint32_t OTYPER;
    uint32_t OSPEEDR;
    uint32_t PUPDR;
    uint32_t IDR;
    uint32_t ODR;
    uint32_t BSRR;
    uint32_t LCKR;
    uint32_t AFRL;
    uint32_t AFRH;
} GPIO_TypeDef;

#define PERIPH_BASE       0x40000000UL
#define AHB1PERIPH_BASE   (PERIPH_BASE + 0x00020000UL)

#define GPIOC_BASE        (AHB1PERIPH_BASE + 0x0800UL)
#define GPIOD_BASE        (AHB1PERIPH_BASE + 0x0C00UL)

#define GPIOC             ((GPIO_TypeDef*) GPIOC_BASE)
#define GPIOD             ((GPIO_TypeDef*) GPIOD_BASE)

#define RCC_AHB1ENR       (*(volatile uint32_t*)0x40023830UL)

#define LED_FIRST_PIN 4
#define LED_COUNT     8

int main(void)
{
    RCC_AHB1ENR |= (1 << 2);
    RCC_AHB1ENR |= (1 << 3);

    for(int pin = LED_FIRST_PIN; pin < LED_FIRST_PIN + LED_COUNT; pin++)
    {
        GPIOC->MODER &= ~(3 << (pin * 2));
        GPIOC->MODER |=  (1 << (pin * 2));
    }

    GPIOD->MODER &= ~(3 << (2 * 2));
    GPIOD->PUPDR &= ~(3 << (2 * 2));
    GPIOD->PUPDR |=  (1 << (2 * 2));

    GPIOC->MODER &= ~(3 << (13 * 2));
    GPIOC->PUPDR &= ~(3 << (13 * 2));
    GPIOC->PUPDR |=  (1 << (13 * 2));

    uint8_t value = 0;

    while (1)
    {
        GPIOC->ODR &= ~(0xFF << LED_FIRST_PIN);
        GPIOC->ODR |= ((value & 0xFF) << LED_FIRST_PIN);

        if((GPIOC->IDR & (1 << 13)) == 0)
        {
            value++;

            while((GPIOC->IDR & (1 << 13)) == 0);
        }

        if((GPIOD->IDR & (1 << 2)) == 0)
        {
            value--;

            while((GPIOD->IDR & (1 << 2)) == 0);
        }
    }
}