# sys is stored on my mounted usb drive and thats ok
SYSDIR=/mnt/usb1/sys

KMOD= mutex
SRCS= mutex.c

.include <bsd.kmod.mk>
