CXX := g++
CXXFLAGS := -std=c++23 -Wall \
	    -Wextra -Wshadow \
	    -Wconversion -Wunreachable-code \
	    -Wfloat-equal -Weffc++ \
	    -Wnon-virtual-dtor \
	    -Wold-style-cast \
	    -Woverloaded-virtual -O3
SRCS := $(wildcard ./*.cpp)

all: runner

runner: ${SRCS}
	@${CXX} ${CXXFLAGS} $^ -lz3 -o $@
	@chmod +x ./$@

run: runner
	./$<

clean:
	-@rm -rf ./*.out runner

.PHONY: all clean
