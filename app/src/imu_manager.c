// Gerencia os sensores BMI270 e LIS2MDL, processando os dados para a fusão de sensores.

// A API principal é a sensor.h. Ela é genérica para todos os sensores, o que significa que o seu código pode ler dados de um acelerômetro, 
// magnetômetro ou giroscópio usando as mesmas funções.

// device_get_binding(): Para obter uma referência ao driver do sensor.

// sensor_sample_fetch(): Para buscar novos dados do sensor.

// sensor_channel_get(): Para obter o valor de um canal específico (eixo X, Y, Z, temperatura, etc.).

// Nota: O Zephyr já tem drivers para o ADXL362, BMI270 e LIS2MDL. Você só precisa habilitá-los no prj.conf e no Device Tree.