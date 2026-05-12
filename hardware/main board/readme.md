## Main Board

This is the core cpu board with ram and rom built in. 

It also has a uart and two usb-c ports (one for power and one for serial).

![Mainboard](../../images/mainboard.png)

### Components needed

This is so far the only board I designed to have assembled at the factory. Most passives and glue logic are pre-assembled. See production files for details.

Through hole components should be sourced and installed seperately:

1. 65c02 CPU [mouser](https://www.mouser.com/ProductDetail/Western-Design-Center-WDC/W65C02S6TPG-14?qs=opBjA1TV903lvWo9AEKH5w%3D%3D).
2. AS7C164A-15PCN 8kBx8 RAM [mouser](https://www.mouser.com/ProductDetail/913-AS7C164A-15PCN)
3. ROM - SST39SF010A [mouser](https://www.mouser.com/ProductDetail/Microchip-Technology/SST39SF010A-70-4C-PHE?qs=QvO7Tx5jqMVuuIOitIyveA%3D%3D)
   - Other parts are viable. For development I highly recommend [PicoROM](https://peanutbutterretro.com/products/picorom?variant=53689735512277) as a drop-in replacement.
4. 74AHC138 3:8 decoder [mouser](https://www.mouser.com/ProductDetail/595-CD74AC138E).
   - 74HC is probably fine for this one, but other modules will definitely require the faster variant.
5. (Optional) DS1233 Power Supervisor [mouser](https://www.mouser.com/ProductDetail/700-DS1233-10)
   - This helps make sure reset has a good long pulse on startup and reset, so things have time to set up properly. Not strictly required, but good for peace of mind.
6. 2x20 male header to backplane.
7. Various other male headers to front panel switches and leds.
8. (Optional) 2x3 shrouded header for SNES controllers. Intended for use with [SNES D'Otterboard](http://tindie.com/products/wavicle/snes-dotterboard/).


## Front Panel

![Panel](../../images/mainboard-panel.png)

This is the front panel for the mainboard module.

### Components needed

1. 0805 Red leds x9
   - In Flight indicator for game mode
   - Vessel Recoverable status indicator
   - In Atmosphere indicator
   - Commnet indicator
   - Vehicle Control indicator
   - Uart Connection active indicator
   - RX activity indicator
   - Power on indicator
   - 1202 error indicator
      - As well as an homage to the [Apollo 11 lunar descent](https://www.discovermagazine.com/apollo-11s-1202-alarm-explained-185), this has a real purpose. Our cpu, like the agc has limited time to do calculations. We hope to run at a constant frame rate, but it is possible we have too much math to do in a single frame and we overflow into the next frame's time slot. If this happens the alarm light will indicate we need to further optimize or risk lagging out.

2. SMT male headers [mouser](https://www.mouser.com/ProductDetail/649-1012938090801BLF). 
    - For user-facing panels, we will use these pins for connections on underside to avoid unsightly holes in pcb.

