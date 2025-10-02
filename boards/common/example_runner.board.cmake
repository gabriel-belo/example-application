#common/: Este diretório contém arquivos que são compartilhados entre várias placas personalizadas. 

#O sufixo .board.cmake indica que este arquivo é específico para a configuração do build de uma placa. 
#No seu caso, este arquivo define um "runner" chamado example. Um runner é um script que o Zephyr usa para executar 
#e depurar seu código em um hardware específico. Este arquivo em particular configura um "simulador de runner", o que 
#é útil para testes. Ele não é algo que você usaria para a sua placa nRF9160 DK, mas mostra como você pode criar 
#scripts personalizados para o seu próprio hardware.

# SPDX-License-Identifier: Apache-2.0

board_set_sim_runner_ifnset(example)
board_finalize_runner_args(example) # No default arguments to provide.
