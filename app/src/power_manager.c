// Contém a lógica de máquina de estados de energia (IDLE, ACTIVE-SENSE, GNSS-BURST, HIBERNATE).

// Para controlar os load switches (TPS22916) e ligar/desligar outros componentes, você usará a API de GPIO (gpio.h).