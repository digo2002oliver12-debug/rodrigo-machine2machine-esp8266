# Machine2Machine – Acesso remoto ao ESP8266 via HTTP

Repositório de **Rodrigo de Oliveira** (RA 20041406) para a disciplina **Machine2Machine – Prática (218140P)**, PUC-Campinas, Prof. César.

## Objetivo

Estabelecer uma conexão com um ESP8266 (servidor) instalado em outra localidade e conectado à internet. O acesso é feito pelo celular ou computador, que abre uma página web hospedada no próprio ESP8266 e liga ou desliga uma carga (LED ou lâmpada via relé).

## Como funciona

- O ESP8266 conecta-se ao Wi-Fi e sobe um servidor HTTP na porta 80 (biblioteca `ESP8266WebServer`).
- Rotas disponíveis:

| Rota | Função |
| --- | --- |
| `GET /` | Página com o estado da carga e os botões LIGAR/DESLIGAR |
| `GET /ligar` | Liga a carga |
| `GET /desligar` | Desliga a carga |
| `GET /status` | Retorna o estado em JSON, para comunicação máquina a máquina |

- Para acesso a partir de outra rede: redirecionamento de porta no roteador (ex.: porta 8080 → IP do ESP, porta 80) com DNS dinâmico, ou túnel reverso (ex.: `ngrok http <ip-do-esp>:80`).

## Topologia

Cliente-servidor: celular/PC → roteador A (NAT) → internet → roteador B (porta 8080→80) → ESP8266 → LED/relé.

## Hardware

- NodeMCU ESP8266
- LED + resistor de 220 Ω no pino D1 (ou módulo relé com lâmpada)

## Teste

O funcionamento foi validado em simulação no [Tinkered.ai](https://www.tinkered.ai): o ESP8266 virtual conectou-se à rede, serviu a página e respondeu aos comandos LIGAR e DESLIGAR, registrados no Monitor Serial.

## Arquivos

- `README.md` – esta descrição
