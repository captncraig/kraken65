package main

// set up serial port with:
//   socat -d -d pty,raw,echo=0,link=/dev/ttys004 pty,raw,echo=0,b115200,link=/dev/ttys001
// then point the game at /dev/ttys004 and this proxy at /dev/ttys001.

import (
	"io"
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

	// device, err := serial.Open(devicePort, &serial.Mode{BaudRate: 115200})
	// if err != nil {
	// 	log.Fatalf("open %s: %v", devicePort, err)
	// }
	// defer device.Close()

	go readPackets(game, nil, "game")
	//go readPackets(device, game, "device")

	select {}
}

func readPackets(from io.Reader, to io.Reader, name string) {
	//packetBuf := make([]byte, 256)
	buf := make([]byte, 1)
	for {
		n, err := from.Read(buf)
		if err != nil {
			log.Printf("%s read: %v", name, err)
			return
		}
		if n == 0 {
			log.Printf("%s: zero read", name)
			return
		}
		log.Println(name, "read", buf[:n])
	}
}
