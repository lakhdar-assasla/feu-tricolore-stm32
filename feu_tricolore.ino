void setup() {
  RCC->IOPENR |= RCC_IOPENR_GPIOAEN;

  // PA0, PA1, PA4, PA7 en sortie
  GPIOA->MODER = (GPIOA->MODER & ~((3U<<0)|(3U<<2)|(3U<<8)|(3U<<14)))
               | ((1U<<0)|(1U<<2)|(1U<<8)|(1U<<14));

  // PA6 en entrée avec pull-up
  GPIOA->MODER &= ~(3U<<12);
  GPIOA->PUPDR = (GPIOA->PUPDR & ~(3U<<12)) | (1U<<12);

  GPIOA->BSRR = (1U<<4);        // vert allumé
}

void loop() {
  if ((GPIOA->IDR & (1U<<6)) != 0) return;  // pas d'appui : le vert reste

  GPIOA->BSRR = (1U<<(4+16)) | (1U<<1);     // vert -> orange
  delay(3000);
  GPIOA->BSRR = (1U<<(1+16)) | (1U<<0);     // orange -> rouge
  delay(1000);
  GPIOA->BSRR = (1U<<7);                    // piétons : passez
  delay(6000);
  GPIOA->BSRR = (1U<<(7+16));               // piétons : stop
  delay(2000);
  GPIOA->BSRR = (1U<<(0+16)) | (1U<<4);     // rouge -> vert
  delay(5000);                              // temps minimal au vert
}
