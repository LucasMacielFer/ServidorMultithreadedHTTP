CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2
CPPFLAGS += -Iinclude -MMD -MP
LDLIBS   += -pthread -lcrypto

ifeq ($(OS),Windows_NT)
    LDLIBS += -lws2_32
    EXE := .exe
endif

BUILD := build

COMMON_SRC := $(wildcard src/file/*.cpp) $(wildcard src/network/*.cpp) $(wildcard src/protocol/*.cpp)
SERVER_SRC := $(wildcard src/server/*.cpp)

COMMON_OBJ := $(COMMON_SRC:%.cpp=$(BUILD)/%.o)
SERVER_OBJ := $(SERVER_SRC:%.cpp=$(BUILD)/%.o)

SERVER_BIN := $(BUILD)/server$(EXE)

.PHONY: all server clean

all: server

server: $(SERVER_BIN)

$(SERVER_BIN): $(SERVER_OBJ) $(COMMON_OBJ)
	$(CXX) $^ -o $@ $(LDLIBS)

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD)

-include $(SERVER_OBJ:.o=.d) $(COMMON_OBJ:.o=.d)