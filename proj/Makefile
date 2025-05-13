# name of the program (Minix service)
PROG=proj

.PATH: ${.CURDIR}/src
.PATH: ${.CURDIR}/src/libs/Timer
.PATH: ${.CURDIR}/src/libs/Mouse_Keyboard
.PATH: ${.CURDIR}/src/libs/VBE



# source code files to be compiled
SRCS = main.c utils.c GPU.c timer.c keyboard.c mouse.c map.c sprites.c player.c

# additional compilation flags
# "-Wall -Wextra -Werror -I . -std=c11 -Wno-unused-parameter" are already set
CFLAGS += -pedantic -DLAB3

# list of library dependencies (for Lab 2, only LCF library)
DPADD += ${LIBLCF, liblm.a, libxpm.a}
LDADD += -llcf

# include LCOM's makefile that does all the "heavy lifting"
.include <minix.lcom.mk>
