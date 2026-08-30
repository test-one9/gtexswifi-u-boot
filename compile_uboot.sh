#!/usr/bin/env bash
# U-Boot Compiler & DHTB-Signierer für SM-T280

UBOOT_SRC="~/sm-t280/u-boot-source"
OUT_DIR="~/sm-t280/output"
mkdir -p "$OUT_DIR"

cd "$UBOOT_SRC" || exit 1

# 1. Umgebungsvariablen für Cross-Compiling setzen
export ARCH=arm
export CROSS_COMPILE=~/sm-t280/toolchain/bin/arm-eabi-

echo "--> Bereinige Build-Umgebung..."
make mrproper

echo "--> Lade Board-Konfiguration (SC8830)..."
make gtexswifi_defconfig

echo "--> Kompiliere U-Boot mit Device Tree..."
make -j$(nproc)

if [ ! -f "u-boot-dtb.bin" ]; then
    echo "FEHLER: u-boot-dtb.bin wurde nicht erzeugt!"
    exit 1
fi

echo "--> Erzeuge 512-Byte DHTB-Signatur..."
printf "DHTB" > "$OUT_DIR/dhtb.bin"
dd if=/dev/zero bs=1 count=508 >> "$OUT_DIR/dhtb.bin" 2>/dev/null

echo "--> Kopiere und verpacke finales Image..."
cat "$OUT_DIR/dhtb.bin" u-boot-dtb.bin > "$OUT_DIR/u-boot_signed.img"

# Aufräumen von temporären Dateien
rm "$OUT_DIR/dhtb.bin"

echo "=========================================================="
echo " ERFOLG: Signiertes U-Boot-Image erstellt unter:"
echo " $OUT_DIR/u-boot_signed.img"
echo "=========================================================="
