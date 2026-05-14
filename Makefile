TARGET = kraken65
SRC = src
OUT = out

INCS = $(wildcard $(SRC)/*.inc)

SIMPIT_DIR     = KerbalSimpitRevamped
SIMPIT_DLL     = $(SIMPIT_DIR)/Bin/KerbalSimpit.dll
KSP_DIR        = $(HOME)/Library/Application Support/Steam/steamapps/common/Kerbal Space Program
KSP_GAMEDATA   = $(KSP_DIR)/GameData
SIMPIT_INSTALL = $(KSP_GAMEDATA)/KerbalSimpit/KerbalSimpit.dll
KSP_BIN        = $(KSP_DIR)/KSP.app/Contents/MacOS/KSP

.PHONY: all disasm usage clean simpit ksp

all: $(OUT)/$(TARGET).dis
	@$(MAKE) --no-print-directory usage

src/charset.bin: images/charset.png scripts/font2bin/main.go
	go run scripts/font2bin/main.go

$(OUT)/$(TARGET).bin $(OUT)/$(TARGET).lbl: $(SRC)/main.s $(SRC)/kraken65.cfg $(INCS) | $(OUT)
	ca65 -g $(SRC)/main.s -o $(OUT)/main.o -l $(OUT)/main.lst
	ld65 -C $(SRC)/kraken65.cfg $(OUT)/main.o -o $(OUT)/$(TARGET).bin -m $(OUT)/$(TARGET).map -Ln $(OUT)/$(TARGET).lbl
	for i in $$(seq 8); do cat $(OUT)/$(TARGET).bin; done > $(OUT)/$(TARGET)_mirror.bin

$(OUT)/$(TARGET).dis: $(OUT)/$(TARGET).bin $(OUT)/$(TARGET).lbl
	awk '/^al /{ addr=toupper(substr($$2,3)); name=substr($$3,2); if (!(addr in seen) && name !~ /^_/) { seen[addr]=1; printf "LABEL { ADDR $$%s; NAME \"%s\"; };\n", addr, name } }' \
		$(OUT)/$(TARGET).lbl > $(OUT)/$(TARGET).info
	awk '/^RODATA /{ printf "RANGE { START $$%s; END $$%s; TYPE BYTETABLE; };\n", toupper($$2), toupper($$3) }' \
		$(OUT)/$(TARGET).map >> $(OUT)/$(TARGET).info
	da65 --cpu W65C02 --info $(OUT)/$(TARGET).info $(OUT)/$(TARGET).bin -o $(OUT)/$(TARGET).dis

disasm: $(OUT)/$(TARGET).dis

usage: $(OUT)/$(TARGET).map
	@awk '\
	function h(s,  r,i,c){r=0;for(i=1;i<=length(s);i++){c=substr(s,i,1);r=r*16+(c>="a"?10+index("abcdef",c)-1:c>="A"?10+index("ABCDEF",c)-1:c+0)};return r}\
	/^CODE /    {code=h($$4);   code_start=h($$2)}\
	/^RODATA /  {rodata=h($$4); rodata_start=h($$2)}\
	/^BSS /     {bss=h($$4)}\
	/^ZEROPAGE /{zp=h($$4)}\
	END{\
		pad=rodata_start-(code_start+code);\
		rom=code+rodata+pad; rom_t=32762;\
		ram=bss;             ram_t=7680;\
		zp_t=255;\
		printf "ROM: %5d / %5d bytes (%5.1f%%)  code=%d rodata=%d pad=%d\n", rom, rom_t, rom*100/rom_t, code, rodata, pad;\
		printf "RAM: %5d / %5d bytes (%5.1f%%)\n", ram, ram_t, ram*100/ram_t;\
		printf " ZP: %5d / %5d bytes (%5.1f%%)\n", zp,  zp_t,  zp*100/zp_t;\
	}' $(OUT)/$(TARGET).map

$(OUT):
	mkdir -p $(OUT)

clean:
	rm -rf $(OUT)

simpit:
	cd $(SIMPIT_DIR) && xbuild /p:Configuration=Release Main.csproj
	cp "$(SIMPIT_DLL)" "$(SIMPIT_INSTALL)"
	@echo "Installed $(SIMPIT_INSTALL)"

ksp:
	"$(KSP_BIN)"
