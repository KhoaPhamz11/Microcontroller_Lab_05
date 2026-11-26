# Microprocessors & Microcontrollers - Lab 5: Flow and Error Control in Communication

## Project Overview
This repository contains the firmware and Proteus simulation for **Lab 5: Flow and Error Control in Communication**, implemented on the **STM32F103C6** ARM Cortex-M3 microcontroller.

The project implements a **Stop-and-Wait ARQ** (*Automatic Repeat Request*) communication protocol over asynchronous **UART** between the STM32 microcontroller and a Virtual Terminal. Using interrupt-driven serial reception paired with two decoupled Finite State Machines (FSMs), the system parses delimited console commands, samples an analog sensor input via the internal ADC, and reliably retransmits unacknowledged packets after a $3\text{ s}$ timeout.

## System Specifications
- **Target MCU:** STM32F103C6 (HSI $8\text{ MHz}$)
- **Serial Interface:** USART2 (`PA2`-TX, `PA3`-RX), Asynchronous, $9600\text{ bps}$, 8N1, NVIC Global Interrupt enabled
- **Analog Input:** ADC1 Channel 0 (`PA0`), Continuous Conversion Mode, 12-bit right-aligned, ADC Clock Prescaler `/8` ($1\text{ MHz}$), Sampling Time $239.5\text{ cycles}$ (buffered via an OPAMP voltage follower and $1\text{ k}\Omega$ potentiometer)
- **Status Output (Active-Low):**
  - `PA5`: `LED_RED` non-blocking heartbeat indicator (toggle every $500\text{ ms}$, $1\text{ s}$ optical period via `HAL_GetTick()`)
- **Communication Protocol:**
  - Data Request (Terminal $\to$ STM32): `!RST#`
  - Sensor Response (STM32 $\to$ Terminal): `!ADC=xxxx#`
  - Acknowledgment (Terminal $\to$ STM32): `!OK#`
  - ARQ Timeout: $3000\text{ ms}$ (retransmits the previously latched `ADC_value` until `!OK#` is received)

## Core Architecture
- **Interrupt-Driven Circular Buffer (`main.c`, `global.c`):** `HAL_UART_RxCpltCallback()` captures incoming bytes into a 100-byte `volatile` circular buffer (`MAX_BUFFER_SIZE = 100`) and asserts `buffer_flag`. `HAL_UART_ErrorCallback()` together with a main-loop safety check clears hardware error flags (`ORE`, `FE`, `NE`, `PE`) to prevent RX lockup.
- **`command_parser_fsm()` (`command_parser.c`):** A two-state FSM (`INIT_PARSER`, `READ_CMD`) that extracts valid `!RST#` and `!OK#` frames, discards leading noise, resynchronizes on mid-frame `!` characters, and aborts oversized/malformed inputs.
- **`uart_communication_fsm()` (`uart_communication.c`):** A three-state FSM (`WAIT_RST`, `SEND_ADC`, `WAIT_OK`) that latches fresh ADC readings via `read_adc()` upon `!RST#`, transmits formatted packets, and enforces the $3\text{ s}$ ARQ retransmission timer until `!OK#` terminates the session.

## Directory Layout
```text
├── Core/
│   ├── Inc/
│   │   ├── command_parser.h
│   │   ├── global.h
│   │   ├── main.h
│   │   └── uart_communication.h
│   └── Src/
│       ├── command_parser.c
│       ├── global.c
│       ├── main.c
│       └── uart_communication.c
├── Lab5_UART.ioc
├── simulation/
│   └── Lab5_schematic.pdsprj
├── .gitignore
└── README.md
```