Concurrency programming

Primary IRQ sources:

1. UART rx
2. VIA timer ~(1ms)
3. Frame. (30 fps or ~33ms)


## UART 

- RX is important. UART irq -> consume data till fifo empty.
- On full packet receieved, interpret it immediately. But only superficially. Copy data into appropriate places and set flags for further processing.

## Timer

- Short timer. If 1k ops is too fast, can do actions every N irqs.
- Flush output buffer if fifo has space
- Can read and debounce buttons, but no heavy processing.
- Time multiplexing of 7 seg displays, but no calculations.

## FRAME

- Do everything else.
- Any float math should wait till here. Update displays and screen.
- PID loops and such.
- Minimal time with irqs disabled is preferred. Copy volatile data immidiately into dedicated space.
- Frame IRQ sets frame_due variable for main loop.
- Main loop waits for frame_due, and then runs update logic.
- Main loop clears frame_due at END of logic update.
- If second frame irq fires while frame_due still not cleared, we have overrun the frame. Signal 1202 error and skip frame.