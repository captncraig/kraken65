#KRAKEN-65

![KRAKEN-65](images/logo.png)

## Kerbal Retro Avionics Kontrol and Execution Network

## Core controller specs

- 6502 CPU (from 1978) running at 8MHZ!
- 8kb of RAM!
- 32kb of ROM!
- Serial port!
- No io expanders!
- No i2c!
- 8k of pure Memory Mapped io.

## Modules

Each module is itself a memory-mapped peripheral to the cpu. No slow i2c expanders, just raw parallel input and output.

