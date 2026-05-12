package main

import (
	"image"
	_ "image/png"
	"log"
	"os"
)

const (
	tileSize  = 8
	gridCols  = 32
	gridRows  = 8
)

func main() {
	in, err := os.Open("images/charset.png")
	if err != nil {
		log.Fatal(err)
	}
	defer in.Close()

	img, _, err := image.Decode(in)
	if err != nil {
		log.Fatal(err)
	}

	out := make([]byte, gridCols*gridRows*tileSize)

	for tileY := range gridRows {
		for tileX := range gridCols {
			tile := tileY*gridCols + tileX
			for row := range tileSize {
				var b byte
				for col := range tileSize {
					r, _, _, a := img.At(tileX*tileSize+col, tileY*tileSize+row).RGBA()
					if a > 0 && r == 0 {
						b |= 1 << (7 - col)
					}
				}
				out[tile*tileSize+row] = b
			}
		}
	}

	if err := os.WriteFile("src/charset.bin", out, 0644); err != nil {
		log.Fatal(err)
	}
}
