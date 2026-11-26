CC ?= cc
CXX ?= c++
CFLAGS ?= -O2
CXXFLAGS ?= -O2

C_SOURCES := $(wildcard *.c)
CPP_SOURCES := $(wildcard *.cpp)
OBJECTS := $(C_SOURCES:.c=.o) $(CPP_SOURCES:.cpp=.o)

.PHONY: all debug clean

all: a.out

debug: clean
	$(MAKE) CFLAGS="-O0 -g" CXXFLAGS="-O0 -g" a.out

a.out: $(OBJECTS)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

%.o: %.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJECTS) a.out
