package main

import "testing"

func TestExpectedString(t *testing.T) {
	cases := []struct {
		in   float32
		want string
	}{
		// m: no scale, drop fraction, always 6 digits
		{0, "000000"},
		{0.99, "000000"},
		{1, "000001"},
		{10, "000010"},
		{13, "000013"},
		{13.23, "000013"},
		{123, "000123"},
		{123.45, "000123"},
		{1234, "001234"},
		{1234.567, "001234"},
		{12345, "012345"},
		{123456, "123456"},
		{999999, "999999"},

		// M: divide by 1e6, truncate to 6 sig figs, always 6 digits
		{1000000, "1.00000M"},
		{1234567, "1.23456M"},
		{5051235, "5.05123M"},
		{12345678, "12.3456M"},
		{17634562, "17.6345M"},
		{123456789, "123.456M"}, // float32 stores 123456792

		// G: divide by 1e9, truncate to 6 sig figs, always 6 digits
		{1234567890.123, "1.23456G"},   // stored as 1234567936
		{12345678903.123, "12.3456G"},  // stored as 12345678848
		{123456789032.123, "123.456G"}, // stored as 123456790528
		{1772345678903.123, "1772.34G"},
	}
	for _, c := range cases {
		got := expectedString(c.in)
		if got != c.want {
			t.Errorf("expectedString(%g) = %q, want %q", c.in, got, c.want)
		}
	}
}
