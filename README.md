# Monitor de queda de energia com ESP8266

Alerta no celular quando a energia acaba, usando **duas placas ESP8266 e nenhum outro componente**. Uma placa fica na tomada e a outra no nobreak. Quando a da tomada some da rede, a do nobreak avisa pelo celular.

## Como funciona

```
 Tomada da parede                      Nobreak
┌──────────────┐   ping (Wi-Fi)    ┌──────────────┐   internet    ┌──────────┐
│   Placa 1    │ ────────────────▶ │   Placa 2    │ ────────────▶ │ ntfy.sh  │ ──▶ 📱 celular
│ envia ping   │   a cada 5 s      │ escuta pings │  notificação  └──────────┘
└──────────────┘                   └──────────────┘
                                    └ roteador e modem também no nobreak
```

1. A **Placa 1** envia um pacote UDP (`ping-energia`) para a rede a cada 5 segundos.
2. A **Placa 2** escuta esses pacotes. Se passar **30 segundos** sem ouvir nenhum, ela entende que a energia caiu e envia uma notificação pelo [ntfy.sh](https://ntfy.sh).
3. Quando os pings voltam, ela envia "A energia voltou."

O LED da Placa 2 mostra o estado: **piscando** = recebendo o sinal, **aceso fixo** = sem sinal.

## O que você precisa

- 2 placas ESP8266 (NodeMCU, Wemos D1 mini etc.)
- Wi-Fi de **2,4 GHz**
- **Roteador e modem ligados no nobreak**, senão a Placa 2 não consegue mandar o aviso
- App **ntfy** no celular (gratuito)
- Arduino IDE com o pacote de placas **esp8266 by ESP8266 Community**

## Como usar

1. Na Arduino IDE, em *Arquivo > Preferências*, adicione em *URLs Adicionais para Gerenciadores de Placas*:
   `https://arduino.esp8266.com/stable/package_esp8266com_index.json`
   e instale **esp8266** em *Gerenciador de Placas*.
2. Em cada pasta (`placa1_tomada` e `placa2_nobreak`), **copie `config.h.example` para `config.h`** e preencha o Wi-Fi (e o tópico, na Placa 2).
3. No celular, instale o **ntfy** e inscreva-se no mesmo tópico que você pôs no `config.h`.
4. Grave cada `.ino` em uma placa (*Ferramentas > Placa > ESP8266*, escolha seu modelo e a porta).
5. Ligue a Placa 1 na tomada e a Placa 2 no nobreak.
6. **Teste:** tire a Placa 1 da tomada. Em cerca de 30 segundos chega "Acabou a energia!".

## Limitações

- Se a **internet** cair junto com a energia (problema do provedor), o aviso só chega quando ela voltar.
- O aviso também sai se a Placa 1 perder o Wi-Fi ou for desconectada, não só em queda de energia.
- O ntfy.sh público não exige login: **use um tópico longo e difícil de adivinhar** para que ninguém leia seus avisos nem envie alertas falsos.
- O código usa `setInsecure()` (não valida o certificado do servidor) para ficar simples.
- A Placa 2 só detecta a queda se ela mesma continuar ligada, por isso o nobreak.

## Estrutura

```
placa1_tomada/     código da placa que fica na tomada
placa2_nobreak/    código da placa que fica no nobreak
config.h.example   modelo das credenciais (o config.h real fica só no seu computador)
```

## Licença

MIT
