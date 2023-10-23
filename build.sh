#!/bin/bash
export CROSS_COMPILE=arm-linux-gnueabihf
export ARCH=arm
make distclean
make grandneove3g_config
make -j16
make -j16 fdl2
