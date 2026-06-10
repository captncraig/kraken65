CC     = cc65
AS     = ca65
LD     = ld65
INCDIR = /usr/local/share/cc65/asminc
LIBDIR = /usr/local/share/cc65/lib
CFG    = kraken65.cfg
OUTDIR = out

CFLAGS  = --target none --cpu 65SC02
ASFLAGS = --cpu 65SC02 -I $(INCDIR)

C_SRCS   = main.c uart.c via.c
ASM_SRCS = crt0.s zeropage.s irq.s vectors.s

OBJS = $(addprefix $(OUTDIR)/, \
	$(C_SRCS:.c=.o) \
	$(ASM_SRCS:.s=.o))

TARGET = $(OUTDIR)/kraken65.bin

.PHONY: all clean dis

all: $(OUTDIR) $(TARGET)

$(OUTDIR):
	mkdir -p $(OUTDIR)

# C -> asm -> obj (two steps via cc65 + ca65)
$(OUTDIR)/%.s: %.c
	$(CC) $(CFLAGS) -o $@ $<

$(OUTDIR)/%.o: $(OUTDIR)/%.s
	$(AS) $(ASFLAGS) -o $@ $<

# asm -> obj (direct)
$(OUTDIR)/%.o: %.s
	$(AS) $(ASFLAGS) -o $@ $<

$(TARGET): $(OBJS)
	$(LD) -C $(CFG) -o $@ $^ $(LIBDIR)/none.lib

dis: $(TARGET)
	da65 --cpu 65SC02 --start-addr 0x8000 $(TARGET) > $(OUTDIR)/kraken65.dis

clean:
	rm -rf $(OUTDIR)
