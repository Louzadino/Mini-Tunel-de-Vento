#ifndef HCSR04_H
#define HCSR04_H

void hcsr04_init(void);

/* Retorna a distancia em cm com casas decimais, ou -1.0f em caso de falha */
float hcsr04_ler_cm(void);

#endif /* HCSR04_H */