/*
 * Copyright (c) 2021 Nordic Semiconductor ASA
 * SPDX-License-Identifier: Apache-2.0
 */

// Ponto de entrada. Inicializa o kernel, os periféricos e o power_manager.

// #include <zephyr/kernel.h>
// #include <zephyr/logging/log.h>
// #include <app/drivers/blink.h>
// #include <app_version.h>
// #include "battery_manager.h"
// #include "ble_manager.h"
// #include "gnss_manager.h"
// #include "imu_manager.h"
// #include "motion_sentinel.h"
// #include "nfc_reader.h"
// #include "power_manager.h"
// #include "sensor_fusion.h"

/* Definições e variáveis globais */
LOG_MODULE_REGISTER(main, CONFIG_APP_LOG_LEVEL);

#define BLINK_PERIOD_MS_STEP 100U
#define BLINK_PERIOD_MS_MAX  1000U

int main(void)
{
	int ret;
	unsigned int period_ms = BLINK_PERIOD_MS_MAX;


	// Print informando o nome e versão da aplicação
	printk("Palmilha Application %s\n", APP_VERSION_STRING);

	/* Inicialização dos módulos de hardware e software */
    int ret;

    // A ordem de inicialização é importante.
    // Comece com o que é mais fundamental.

    ret = power_manager_init();
    if (ret) {
        LOG_ERR("Falha ao inicializar o gerenciamento de energia.");
        return -1;
    }

    ret = motion_sentinel_init();
    if (ret) {
        LOG_ERR("Falha ao inicializar o sentinela de movimento.");
        return -1;
    }

    ret = battery_manager_init();
    if (ret) {
        LOG_ERR("Falha ao inicializar o gerenciamento de bateria.");
        return -1;
    }

    ret = ble_manager_init();
    if (ret) {
        LOG_ERR("Falha ao inicializar o gerenciamento Bluetooth.");
        return -1;
    }

    ret = nfc_reader_init();
    if (ret) {
        LOG_ERR("Falha ao inicializar o leitor NFC.");
        return -1;
    }
    
    // Os módulos abaixo devem ser inicializados apenas quando o sistema
    // for ativado, por exemplo, por um evento de movimento ou NFC.
    // A inicialização aqui é apenas para demonstração.

    ret = imu_manager_init();
    if (ret) {
        LOG_ERR("Falha ao inicializar o gerenciamento da IMU.");
        return -1;
    }

    ret = gnss_manager_init();
    if (ret) {
        LOG_ERR("Falha ao inicializar o gerenciamento GNSS.");
        return -1;
    }
    
    ret = sensor_fusion_init();
    if (ret) {
        LOG_ERR("Falha ao inicializar a fusão de sensores.");
        return -1;
    }
    
    LOG_INF("Todos os módulos inicializados com sucesso.");
	// -------------------------------------------------------------------------------------------
	sensor = DEVICE_DT_GET(DT_NODELABEL(example_sensor));
	if (!device_is_ready(sensor)) {
		LOG_ERR("Sensor not ready");
		return 0;
	}

	blink = DEVICE_DT_GET(DT_NODELABEL(blink_led));
	if (!device_is_ready(blink)) {
		LOG_ERR("Blink LED not ready");
		return 0;
	}

	ret = blink_off(blink);
	if (ret < 0) {
		LOG_ERR("Could not turn off LED (%d)", ret);
		return 0;
	}

	printk("Use the sensor to change LED blinking period\n");

	while (1) {
		ret = sensor_sample_fetch(sensor);
		if (ret < 0) {
			LOG_ERR("Could not fetch sample (%d)", ret);
			return 0;
		}

		ret = sensor_channel_get(sensor, SENSOR_CHAN_PROX, &val);
		if (ret < 0) {
			LOG_ERR("Could not get sample (%d)", ret);
			return 0;
		}

		if ((last_val.val1 == 0) && (val.val1 == 1)) {
			if (period_ms == 0U) {
				period_ms = BLINK_PERIOD_MS_MAX;
			} else {
				period_ms -= BLINK_PERIOD_MS_STEP;
			}

			printk("Proximity detected, setting LED period to %u ms\n",
			       period_ms);
			blink_set_period_ms(blink, period_ms);
		}

		last_val = val;

		k_sleep(K_MSEC(100));
	}

	return 0;
}

