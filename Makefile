CC 		?= gcc
CFLAGS  ?= -Wall -Wextra -O0 -Wpedantic -Iinclude -g
TFLAGS  := -Wall -Wextra -O0 -Wpedantic -Iinclude -Itests -g
VFLAGS 	:= valgrind --leak-check=full --track-origins=yes -s --show-leak-kinds=all

SRC 	:= src
TESTS   := tests
BUILD   := build
APP  	:= ctrace

APP_MAIN   := $(SRC)/main.c
COMMON_SRC := $(filter-out $(APP_MAIN), $(wildcard $(SRC)/*.c))

.PHONY: app test clean

app: ${COMMON_SRC} ${APP_MAIN}
	${CC} ${CFLAGS} $^ -o ${BUILD}/${APP}
	${VFLAGS} ${BUILD}/ctrace $(exe)

test: ${COMMON_SRC} ${TESTS}/*.c 
	${CC} ${TFLAGS} $^ -lcunit -o ${BUILD}/test
	${VFLAGS} ${BUILD}/test

clean:
	rm -r $(BUILD) ; mkdir -p build