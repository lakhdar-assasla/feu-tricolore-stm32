#define LED_ROUGE   0
#define LED_ORANGE  1
#define LED_VERTE   4
#define LED_PIETON  7
#define BOUTON      6

void allumer(int broche) {
  GPIOA->BSRR = (1U << broche);
}

void eteindre(int broche) {
  GPIOA->BSRR = (1U << (broche + 16));
}

void setup() {
  RCC->IOPENR |= RCC_IOPENR_GPIOAEN;

  // PA0, PA1, PA4, PA7 en sortie
  GPIOA->MODER = (GPIOA->MODER & ~((3U<<0)|(3U<<2)|(3U<<8)|(3U<<14)))
               | ((1U<<0)|(1U<<2)|(1U<<8)|(1U<<14));

  // PA6 en entrée avec pull-up
  GPIOA->MODER &= ~(3U<<12);
  GPIOA->PUPDR = (GPIOA->PUPDR & ~(3U<<12)) | (1U<<12);

  allumer(LED_VERTE);       // vert allumé
}

void loop() {
  
  // pas d'appui : le feu reste au vert
  if ((GPIOA->IDR & (1U<<BOUTON)) != 0) return;

  eteindre(LED_VERTE);    // vert -> orange
  allumer(LED_ORANGE);
  delay(3000);

  eteindre(LED_ORANGE);   // orange -> rouge
  allumer(LED_ROUGE);
  delay(1000);

  allumer(LED_PIETON);
  delay(6000);

  eteindre(LED_PIETON);
  delay(2000);
 
  eteindre(LED_ROUGE);   // rouge -> vert
  allumer(LED_VERTE);
  delay(5000);

}
