package main

import (
	"fmt"
	"math"
	"strconv"
)

func main() {
	fmt.Println("hello")
	inputs := []float32{
		0, 1, 10, 123, 1234, 12345, 123456, 1234567,
		12345678,
		123456789,
		1234567890.123,
		12345678903.123,
		123456789032.123,
		1772345678903.123,
		13.23,
	}
	for _, input := range inputs {
		hex := hexformat(input)
		fmt.Printf("%f(%s) -> %s\n", input, hex, expectedString(input))
	}
}
func hexformat(input float32) string {
	return fmt.Sprintf("%08x", math.Float32bits(input))
}
// toBCD packs a 6-digit display string ("000013", "1.23457M", "1234.56G")
// into 3 packed BCD bytes and a magnitude byte. BCD is LSD-first:
//   bcd[0] low  = digit 0 (units), bcd[0] high = digit 1
//   bcd[1] low  = digit 2,         bcd[1] high = digit 3
//   bcd[2] low  = digit 4,         bcd[2] high = digit 5
// mag bits 0-5 are DP one-hot, bit N = DP to the right of digit N.
// mag bit 6 = M lamp, bit 7 = G lamp.
func toBCD(s string) (bcd [3]byte, mag byte) {
	if n := len(s); n > 0 {
		switch s[n-1] {
		case 'M':
			mag |= 0x40
			s = s[:n-1]
		case 'G':
			mag |= 0x80
			s = s[:n-1]
		}
	}
	pos := 0
	for i := len(s) - 1; i >= 0; i-- {
		c := s[i]
		if c == '.' {
			mag |= 1 << pos
			continue
		}
		d := byte(c - '0')
		if pos%2 == 0 {
			bcd[pos/2] |= d
		} else {
			bcd[pos/2] |= d << 4
		}
		pos++
	}
	return
}

func expectedString(input float32) string {
	if input < 1e6 {
		return fmt.Sprintf("%06d", int(input))
	}
	if input < 1e9 {
		return formatScaled(float64(input)/1e6) + "M"
	}
	return formatScaled(float64(input)/1e9) + "G"
}

// formatScaled renders v with exactly 6 significant digits, truncating the
// fractional part (never rounding) and always emitting trailing zeros.
// Examples: 1.0 -> "1.00000", 5.051235 -> "5.05123", 1772.345 -> "1772.34".
func formatScaled(v float64) string {
	intPart := int64(v)
	intStr := strconv.FormatInt(intPart, 10)
	if len(intStr) >= 6 {
		return intStr[:6]
	}
	fracDigits := 6 - len(intStr)
	mult := math.Pow10(fracDigits)
	fracInt := int64((v - float64(intPart)) * mult)
	if cap := int64(mult); fracInt >= cap {
		fracInt = cap - 1
	}
	return fmt.Sprintf("%s.%0*d", intStr, fracDigits, fracInt)
}
