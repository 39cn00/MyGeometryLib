cc := g++
SRCS := main.cpp lageometry.cpp
OBJS := main.o lageometry.o
OUTPUTFILR := test.out
#FLAGS := -g -O0 -lpthread -fopenmp
#FLAGS := -g -O0 -lpthread
FLAGS := -S -O3 -mcpu=cortex-a53 -mfloat-abi=hard -mfpu=neon-fp-armv8 -mneon-for-64bits

all: ${OBJS}
	${cc} $(FLAGS) main.o lageometry.o -o ${OUTPUTFILR}
	@echo ${OUTPUTFILR}
	@echo ${OBJS}
	@echo ${SRCS}

%.o: %.cpp
	@echo compling $<
	${cc} -c $(FLAGS) $< -o $@

install:
	make all

uninstall:
	make clean

${OUTPUTFILR}:
	make all

runTimed: ${OUTPUTFILR}
	time ./${OUTPUTFILR}

clean:
	rm -f *.o
	rm -f ${OUTPUTFILR}
