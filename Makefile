CC 		 ?= gcc
CFLAGS   ?= -Wall -Wextra -O0 -Wpedantic -Iinclude
TFLAGS   := -Wall -Wextra -O0 -Wpedantic -Iinclude -Itests
VFLAGS 	 := valgrind --leak-check=full --track-origins=yes -s --show-leak-kinds=all
 
SRC 	 := src
TESTS    := tests
BUILD    := build
APP  	 := ctrace
EXAMPLES := examples

APP_MAIN    := $(SRC)/main.c
COMMON_SRC  := $(filter-out $(APP_MAIN), $(wildcard $(SRC)/*.c))
EXAMPLE_SRC := $(wildcard $(EXAMPLES)/*.c)
BINS 		:= $(patsubst %.c,build/%,$(EXAMPLE_SRC))

.PHONY: app clean examples

app: ${COMMON_SRC} ${APP_MAIN} | examples
	${CC} ${CFLAGS} $< -o ${BUILD}/${APP}
	${VFLAGS} ${BUILD}/ctrace $(exe)

examples: $(BINS)

${BUILD}/%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -r $(BUILD) ; mkdir -p build ; mkdir -p build/examples