# ⚡ Monitor de queda de energia com ESP8266

![Plataforma](https://img.shields.io/badge/plataforma-ESP8266-blue)
![Arduino IDE](https://img.shields.io/badge/Arduino-IDE-00979D)
![Notificações](https://img.shields.io/badge/notifica%C3%A7%C3%B5es-ntfy.sh-green)
![Licença](https://img.shields.io/badge/licen%C3%A7a-MIT-lightgrey)

Receba um aviso no celular quando a energia da sua casa acabar, usando **duas placas ESP8266 e nenhum outro componente**: sem sensores, sem fios, sem servidor próprio e sem custo.

Uma placa fica ligada na **tomada da parede** e a outra no **nobreak**. Quando a placa da tomada some da rede, a placa do nobreak percebe e manda uma notificação para o seu celular.

## Índice

- [Como funciona](#como-funciona)
- [O que você precisa](#o-que-você-precisa)
- [Instalação passo a passo](#instalação-passo-a-passo)
- [Configuração](#configuração)
- [Como testar](#como-testar)
- [Significado do LED](#significado-do-led)
- [Ajustando os tempos](#ajustando-os-tempos)
- [Solução de problemas](#solução-de-problemas)
- [Limitações](#limitações)
- [Segurança e privacidade](#segurança-e-privacidade)
- [Ideias para evoluir](#ideias-para-evoluir)
- [Estrutura do projeto](#estrutura-do-projeto)
- [Licença](#licença)

## Como funciona

```
 Tomada da parede                       Nobreak
┌──────────────┐    ping (Wi-Fi)    ┌──────────────┐    internet    ┌──────────┐
│   Placa 1    │ ─────────────────▶ │   Placa 2    │ ─────────────▶ │ ntfy.sh  │ ──▶ 📱 celular
│ envia ping   │    a cada 5 s      │ escuta pings │  notificação   └──────────┘
└──────────────┘                    └──────────────┘
                                     └ roteador e modem também no nobreak
```

1. A **Placa 1** envia um pacote UDP com o texto `ping-energia` para toda a rede local (broadcast), a cada 5 segundos.
2. A **Placa 2** escuta esses pacotes. Cada vez que um chega, ela anota o horário.
3. Se passarem **30 segundos** sem nenhum ping, ela entende que a energia caiu e envia a mensagem "Acabou a energia!" para o [ntfy.sh](https://ntfy.sh), que entrega a notificação no app do celular.
4. Quando os pings voltam, ela envia "A energia voltou."

Como a Placa 2 está no nobreak (junto com o roteador e o modem), ela continua funcionando durante a queda, e é por isso que consegue avisar.

### Detalhes técnicos

| Item | Valor |
|---|---|
| Protocolo entre as placas | UDP, broadcast (`255.255.255.255`) |
| Porta | `4210` |
| Mensagem | `ping-energia` |
| Intervalo entre pings | 5 s |
| Tempo sem ping para enviar o aviso | 30 s |
| Tempo sem ping para o LED ficar fixo | 12 s |
| Nova tentativa se o envio do aviso falhar | a cada 5 s |
| Serviço de notificação | ntfy.sh (HTTPS, método POST) |

Para evitar **alarme falso**, se a própria Placa 2 perder o Wi-Fi, o contador de 30 segundos é reiniciado em vez de disparar o aviso.

## O que você precisa

- 2 placas **ESP8266** (NodeMCU, Wemos D1 mini ou parecidas)
- 2 cabos USB de dados e 2 carregadores ou fontes USB
- Rede Wi-Fi de **2,4 GHz** (o ESP8266 não conecta em 5 GHz)
- **Roteador e modem ligados no nobreak**, senão a Placa 2 não consegue enviar o aviso
- App **ntfy** no celular (gratuito, Android e iPhone)
- **Arduino IDE** com o pacote de placas do ESP8266

### A placa usada

<p align="center">
  <img src="imagens/esp8266-nodemcu.png" alt="Placa NodeMCU com ESP8266" width="220">
</p>

Placa **NodeMCU com módulo ESP8266** (ESP8266MOD), com Wi-Fi 2,4 GHz embutido. Na parte de baixo ficam o conector micro USB e dois botões:

- **FLASH**: segure durante a gravação se a Arduino IDE ficar presa em "Connecting..."
- **RST**: reinicia a placa

## Instalação passo a passo

### 1. Preparar a Arduino IDE

1. Abra *Arquivo > Preferências*.
2. Em *URLs Adicionais para Gerenciadores de Placas*, adicione:
   ```
   https://arduino.esp8266.com/stable/package_esp8266com_index.json
   ```
3. Abra o *Gerenciador de Placas* (`Ctrl + Shift + B`), procure **esp8266** e instale **esp8266 by ESP8266 Community**.
4. Em *Ferramentas > Placa > ESP8266*, escolha seu modelo (por exemplo **NodeMCU 1.0 (ESP-12E Module)** ou **LOLIN(WEMOS) D1 R2 & mini**).

### 2. Baixar o projeto

```
git clone https://github.com/Manducaaa/monitor-energia-esp8266.git
```

Ou use o botão verde **Code > Download ZIP** nesta página.

### 3. Criar o arquivo de configuração

Em **cada pasta** (`placa1_tomada` e `placa2_nobreak`), copie o `config.h.example` para `config.h` e preencha com os seus dados. Veja a seção [Configuração](#configuração).

### 4. Gravar as placas

1. Abra `placa1_tomada/placa1_tomada.ino`, conecte a primeira placa, escolha a porta em *Ferramentas > Porta* e clique em **Carregar**.
2. Faça o mesmo com `placa2_nobreak/placa2_nobreak.ino` na segunda placa.
3. Se quiser, marque as placas com fita ("tomada" e "nobreak") para não trocar.

### 5. Preparar o celular

1. Instale o app **ntfy**.
2. Toque em **+** e inscreva-se no **mesmo tópico** que você colocou no `config.h` da Placa 2.
3. Permita as notificações quando o celular pedir.

### 6. Instalar em casa

Ligue a **Placa 1 na tomada** da parede e a **Placa 2 no nobreak**, com o roteador e o modem.

## Configuração

| Campo | Onde | Descrição |
|---|---|---|
| `WIFI_REDE` | as duas placas | Nome da sua rede Wi-Fi (2,4 GHz) |
| `WIFI_SENHA` | as duas placas | Senha da rede Wi-Fi |
| `NTFY_TOPICO` | só a Placa 2 | Nome do tópico do ntfy, igual ao do app |

O arquivo `config.h` está no `.gitignore` e **nunca vai para o GitHub**. Só os modelos `config.h.example` ficam no repositório.

## Como testar

1. Ligue as duas placas e espere cerca de 1 minuto.
2. Confira que o LED da Placa 2 está **piscando** (ela está ouvindo a Placa 1).
3. **Tire a Placa 1 da tomada.**
4. Em cerca de 30 segundos chega "Acabou a energia!" no celular, e o LED da Placa 2 fica fixo.
5. Ligue a Placa 1 de novo. Chega "A energia voltou." e o LED volta a piscar.

Para testar só o celular, sem as placas, abra no navegador (trocando pelo seu tópico):
```
https://ntfy.sh/SEU_TOPICO/publish?message=teste
```

## Significado do LED

O LED embutido da **Placa 2** mostra o estado em tempo real:

| LED | Significado |
|---|---|
| Piscando | Está recebendo os pings da Placa 1 |
| Aceso fixo | Não está recebendo (sem ping há mais de 12 s, ou acabou de ligar e ainda não ouviu nenhum) |

A Placa 1 não usa o LED.

## Ajustando os tempos

No topo de cada `.ino` há constantes que você pode mudar:

| Constante | Arquivo | Efeito |
|---|---|---|
| `INTERVALO_PING` | placa1_tomada | De quanto em quanto tempo a Placa 1 envia o ping |
| `LIMITE_AVISO` | placa2_nobreak | Quanto tempo sem ping até enviar o aviso |
| `LIMITE_LED` | placa2_nobreak | Quanto tempo sem ping até o LED ficar fixo |
| `PORTA_UDP` | os dois | Porta usada na comunicação (precisa ser igual nos dois) |

Mantenha `LIMITE_AVISO` bem maior que `INTERVALO_PING` (pelo menos umas 4 vezes), pois um ping perdido não deve virar alarme falso.

## Solução de problemas

| Problema | O que fazer |
|---|---|
| `This chip is ESP8266, not ESP32` | Você escolheu a placa errada. Selecione uma placa da família **ESP8266** |
| `no upload port provided` | Selecione a porta em *Ferramentas > Porta* |
| A porta COM não aparece | Troque o cabo (alguns só carregam), reconecte a placa e instale o driver **CH340** ou **CP2102** |
| Fica em "Connecting..." | Segure o botão **FLASH** da placa enquanto clica em Carregar |
| LED da Placa 2 sempre fixo | Confira nome e senha do Wi-Fi nas duas placas e se a rede é 2,4 GHz. Veja também se as duas estão na **mesma rede** |
| Não chega notificação | Confira se o tópico do app é idêntico ao do `config.h` e se as notificações do ntfy estão permitidas |
| O LED pisca, mas nunca avisa | Isso é o esperado enquanto a energia está ligada. Faça o teste tirando a Placa 1 da tomada |
| Funciona sem energia mas o aviso não sai | O roteador ou o modem não estão no nobreak |

Dica: abra o *Monitor Serial* em **115200** para acompanhar a Placa 2.

## Limitações

- Se a **internet** do provedor cair junto com a energia, o aviso só chega quando ela voltar.
- O aviso também sai se a Placa 1 for desconectada ou perder o Wi-Fi, não só em queda de energia.
- Redes de **convidados** ou roteadores com **isolamento de clientes** (AP isolation) podem bloquear o broadcast. As duas placas precisam estar na mesma rede.
- A autonomia do aviso depende do nobreak: ele precisa manter a Placa 2, o roteador e o modem ligados por tempo suficiente.
- O código usa `setInsecure()`, que não valida o certificado do servidor, para ficar simples.

## Segurança e privacidade

- O ntfy.sh público **não exige login**. Quem souber o nome do tópico consegue ler seus avisos e enviar alertas falsos. **Use um tópico longo e difícil de adivinhar**, como `energia-casa-x7k29qf83m`.
- Nunca coloque o nome e a senha do seu Wi-Fi no código que vai para o GitHub. Por isso o projeto usa o `config.h`, ignorado pelo Git.
- Para mais controle, o ntfy pode ser **hospedado por você** ou usado com contas e senhas. Veja a [documentação do ntfy](https://docs.ntfy.sh/).

## Ideias para evoluir

- Enviar o aviso também por Telegram ou e-mail
- Mandar notificação com prioridade alta e som de alarme
- Registrar a duração de cada queda
- Usar uma terceira placa para monitorar outro circuito da casa
- Validar o certificado HTTPS em vez de usar `setInsecure()`
- Trocar o broadcast por ESP-NOW, que não depende do roteador entre as placas

## Estrutura do projeto

```
monitor-energia-esp8266/
├── placa1_tomada/
│   ├── placa1_tomada.ino     código da placa que fica na tomada
│   └── config.h.example      modelo das credenciais (Wi-Fi)
├── placa2_nobreak/
│   ├── placa2_nobreak.ino    código da placa que fica no nobreak
│   └── config.h.example      modelo das credenciais (Wi-Fi e tópico)
├── imagens/
│   └── esp8266-nodemcu.png   foto da placa usada
├── .gitignore                ignora o config.h com seus dados
├── LICENSE
└── README.md
```

## Licença

Distribuído sob a licença [MIT](LICENSE). Use, modifique e compartilhe à vontade.
