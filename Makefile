TARGET = kraken65
SRC = src
OUT = out

INCS = $(wildcard $(SRC)/*.inc)

$(OUT)/$(TARGET).bin: $(SRC)/main.s $(SRC)/kraken65.cfg $(INCS) | $(OUT)
	ca65 $(SRC)/main.s -o $(OUT)/main.o -l $(OUT)/main.lst
	ld65 -C $(SRC)/kraken65.cfg $(OUT)/main.o -o $(OUT)/$(TARGET).bin -m $(OUT)/$(TARGET).map

$(OUT):
	mkdir -p $(OUT)

clean:
	rm -rf $(OUT)
