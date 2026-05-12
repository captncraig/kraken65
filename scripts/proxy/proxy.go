package main

// set up serial port with:
//   socat -d -d pty,raw,echo=0,link=/dev/ttys004 pty,raw,echo=0,b115200,link=/dev/ttys001
// then point the game at /dev/ttys004 and this proxy at /dev/ttys001.

import (
	"fmt"
	"log"

	"go.bug.st/serial"
)

const devicePort = "/dev/ttyUSB0"
const gamePort = "/dev/ttys001"

func main() {
	game, err := serial.Open(gamePort, &serial.Mode{BaudRate: 115200})
	if err != nil {
		log.Fatalf("open %s: %v", gamePort, err)
	}
	defer game.Close()

	buf := make([]byte, 1)
	for {
		n, err := game.Read(buf)
		if err != nil {
			log.Fatalf("read: %v", err)
		}
		if n == 0 {
			continue
		}
		fmt.Printf("%02X\n", buf[0])
	}
}
