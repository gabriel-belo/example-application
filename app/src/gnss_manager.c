//  Cuida da ativação e desativação do GNSS, obtendo o fix e enviando as informações via 4G.
// API (modem_gnss.h, modem_api.h)

// API de Modem: A API de Modem fornece acesso a funcionalidades de baixo nível do chip.

// API de GNSS: A API modem_gnss.h é o que você usará para obter a localização. Ela tem funções para iniciar o GNSS, configurar o modo de 
// energia e ler as coordenadas (NMEA, por exemplo).

// API de Soquete: Para enviar dados para a nuvem via 4G, você usará a API de Soquetes (net_socket.h), que é a API padrão do Zephyr para 
// comunicação de rede (TCP/IP).