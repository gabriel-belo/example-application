// Lógica para o BQ25121A e o MAX17048. Gerencia a leitura de temperatura e a porcentagem da bateria.

// API de Gerenciamento de Energia: O Zephyr tem uma API de Gerenciamento de Energia, mas a lógica de sua máquina de estados (IDLE, ACTIVE-SENSE, etc.) 
// será implementada principalmente em seu próprio código usando eventos do kernel para alternar entre os estados de sono do sistema. Você usará funções 
// como k_sleep() ou k_cpu_idle().

// API de Sensores: Para o MAX17048, o Zephyr tem um driver para o fuel gauge, que também usaria a API genérica de sensores para obter o percentual da 
// bateria.

// API de GPIO: Para controlar os load switches (TPS22916) e ligar/desligar outros componentes, você usará a API de GPIO (gpio.h).