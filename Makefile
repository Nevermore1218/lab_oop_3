CXXFLAGS ?= -O2 -Wall -Wextra -Wpedantic
ifeq ($(shell uname -s),Darwin)
XML_FLAGS := -I$(shell xcrun --show-sdk-path)/usr/include/libxml2
else
XML_FLAGS := $(shell xml2-config --cflags)
endif

SOURCES := $(wildcard src/*.cpp)
OBJECTS := $(patsubst src/%.cpp,build/%.o,$(SOURCES))

build/address_stats: $(OBJECTS)
	$(CXX) $(LDFLAGS) $^ -lxml2 -o $@

build/%.o: src/%.cpp | build
	$(CXX) $(CPPFLAGS) $(XML_FLAGS) $(CXXFLAGS) -std=c++17 -MMD -MP -c $< -o $@

build:
	mkdir -p $@

-include $(OBJECTS:.o=.d)
