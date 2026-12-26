CFLAGS = -std=gnu11 -Wall -Wextra -Wno-unused-parameter -pedantic -g -Idsa -Iutil -Inet
CC = gcc
CXXSTD = -std=c++17
CXXFLAGS = $(CXXSTD) -Wall -Wextra -pedantic -g
BENCH_FLAGS = -O2 -Iperfo/c -MMD -MP
GO = go

BUILD = build

.PHONY: all clean test bench potholez

all: test potholez

test: test_arena test_bloom test_csv test_fifo test_filez test_hashmap test_linkedlist \
      test_pool test_socket test_stringz test_vector

bench:
	python3 perfo/bench.py $(BENCH_ARGS)

$(BUILD):
	mkdir -p $@

clean:
	@$(RM) $(BUILD)/*

potholez: $(BUILD)/potholez
$(BUILD)/potholez: game/potholez.c util/arena.h util/filez.h util/stringz.h \
                dsa/fifo.h dsa/hashmap.h dsa/vector.h | $(BUILD)
	$(CC) $(CFLAGS) game/potholez.c -o $(BUILD)/potholez

# Unit tests

test_arena: $(BUILD)/test_arena
$(BUILD)/test_arena: tests/test_arena.c util/arena.h | $(BUILD)
	$(CC) $(CFLAGS) tests/test_arena.c -o $(BUILD)/test_arena

test_bloom: $(BUILD)/test_bloom
$(BUILD)/test_bloom: tests/test_bloom.c dsa/bloom.h | $(BUILD)
	$(CC) $(CFLAGS) tests/test_bloom.c -o $(BUILD)/test_bloom -lm

test_csv: $(BUILD)/test_csv
$(BUILD)/test_csv: tests/test_csv.c util/csv.h util/filez.h util/stringz.h | $(BUILD)
	$(CC) $(CFLAGS) tests/test_csv.c -o $(BUILD)/test_csv

test_fifo: $(BUILD)/test_fifo
$(BUILD)/test_fifo: tests/test_fifo.c dsa/fifo.h | $(BUILD)
	$(CC) $(CFLAGS) tests/test_fifo.c -o $(BUILD)/test_fifo

test_filez: $(BUILD)/test_filez
$(BUILD)/test_filez: tests/test_filez.c util/filez.h util/stringz.h | $(BUILD)
	$(CC) $(CFLAGS) tests/test_filez.c -o $(BUILD)/test_filez

test_hashmap: $(BUILD)/test_hashmap
$(BUILD)/test_hashmap: tests/test_hashmap.c dsa/hashmap.h | $(BUILD)
	$(CC) $(CFLAGS) tests/test_hashmap.c -o $(BUILD)/test_hashmap

test_linkedlist: $(BUILD)/test_linkedlist
$(BUILD)/test_linkedlist: tests/test_linkedlist.c dsa/linkedlist.h dsa/fifo.h | $(BUILD)
	$(CC) $(CFLAGS) tests/test_linkedlist.c -o $(BUILD)/test_linkedlist

test_pool: $(BUILD)/test_pool
$(BUILD)/test_pool: tests/test_pool.c util/pool.h dsa/fifo.h | $(BUILD)
	$(CC) $(CFLAGS) tests/test_pool.c -o $(BUILD)/test_pool

test_socket: $(BUILD)/test_socket
$(BUILD)/test_socket: tests/test_socket.c net/socket.h | $(BUILD)
	$(CC) $(CFLAGS) tests/test_socket.c -o $(BUILD)/test_socket

test_stringz: $(BUILD)/test_stringz
$(BUILD)/test_stringz: tests/test_stringz.c util/stringz.h | $(BUILD)
	$(CC) $(CFLAGS) tests/test_stringz.c -o $(BUILD)/test_stringz

test_vector: $(BUILD)/test_vector
$(BUILD)/test_vector: tests/test_vector.c dsa/vector.h | $(BUILD)
	$(CC) $(CFLAGS) tests/test_vector.c -o $(BUILD)/test_vector

# C benchmarks

-include $(wildcard $(BUILD)/bench_*.d)

$(BUILD)/bench_main.o: perfo/c/bench_main_linux.c perfo/c/bench.h Makefile | $(BUILD)
	$(CC) $(CFLAGS) $(BENCH_FLAGS) -c perfo/c/bench_main_linux.c -o $(BUILD)/bench_main.o

$(BUILD)/bench_arena: perfo/c/bench_arena.c util/arena.h $(BUILD)/bench_main.o
	$(CC) $(CFLAGS) $(BENCH_FLAGS) perfo/c/bench_arena.c $(BUILD)/bench_main.o -o $(BUILD)/bench_arena

$(BUILD)/bench_csv: perfo/c/bench_csv.c util/csv.h $(BUILD)/bench_main.o
	$(CC) $(CFLAGS) $(BENCH_FLAGS) perfo/c/bench_csv.c $(BUILD)/bench_main.o -o $(BUILD)/bench_csv

$(BUILD)/bench_fifo: perfo/c/bench_fifo.c dsa/fifo.h $(BUILD)/bench_main.o
	$(CC) $(CFLAGS) $(BENCH_FLAGS) perfo/c/bench_fifo.c $(BUILD)/bench_main.o -o $(BUILD)/bench_fifo

$(BUILD)/bench_filez: perfo/c/bench_filez.c util/filez.h $(BUILD)/bench_main.o
	$(CC) $(CFLAGS) $(BENCH_FLAGS) perfo/c/bench_filez.c $(BUILD)/bench_main.o -o $(BUILD)/bench_filez

$(BUILD)/bench_hashmap: perfo/c/bench_hashmap.c dsa/hashmap.h $(BUILD)/bench_main.o
	$(CC) $(CFLAGS) $(BENCH_FLAGS) perfo/c/bench_hashmap.c $(BUILD)/bench_main.o -o $(BUILD)/bench_hashmap

$(BUILD)/bench_linkedlist: perfo/c/bench_linkedlist.c dsa/linkedlist.h $(BUILD)/bench_main.o
	$(CC) $(CFLAGS) $(BENCH_FLAGS) perfo/c/bench_linkedlist.c $(BUILD)/bench_main.o -o $(BUILD)/bench_linkedlist

$(BUILD)/bench_pool: perfo/c/bench_pool.c util/pool.h $(BUILD)/bench_main.o
	$(CC) $(CFLAGS) $(BENCH_FLAGS) perfo/c/bench_pool.c $(BUILD)/bench_main.o -o $(BUILD)/bench_pool

$(BUILD)/bench_socket: perfo/c/bench_socket.c net/socket.h $(BUILD)/bench_main.o
	$(CC) $(CFLAGS) $(BENCH_FLAGS) perfo/c/bench_socket.c $(BUILD)/bench_main.o -o $(BUILD)/bench_socket

$(BUILD)/bench_stringz: perfo/c/bench_stringz.c util/stringz.h $(BUILD)/bench_main.o
	$(CC) $(CFLAGS) $(BENCH_FLAGS) perfo/c/bench_stringz.c $(BUILD)/bench_main.o -o $(BUILD)/bench_stringz

$(BUILD)/bench_vector: perfo/c/bench_vector.c dsa/vector.h $(BUILD)/bench_main.o
	$(CC) $(CFLAGS) $(BENCH_FLAGS) perfo/c/bench_vector.c $(BUILD)/bench_main.o -o $(BUILD)/bench_vector

# C++ benchmarks

$(BUILD)/bench_arena_cpp: perfo/cpp/bench_arena.cpp $(BUILD)/bench_main.o
	$(CXX) $(CXXFLAGS) $(BENCH_FLAGS) perfo/cpp/bench_arena.cpp $(BUILD)/bench_main.o -o $(BUILD)/bench_arena_cpp

$(BUILD)/bench_fifo_cpp: perfo/cpp/bench_fifo.cpp $(BUILD)/bench_main.o
	$(CXX) $(CXXFLAGS) $(BENCH_FLAGS) perfo/cpp/bench_fifo.cpp $(BUILD)/bench_main.o -o $(BUILD)/bench_fifo_cpp

$(BUILD)/bench_filez_cpp: perfo/cpp/bench_filez.cpp $(BUILD)/bench_main.o
	$(CXX) $(CXXFLAGS) $(BENCH_FLAGS) perfo/cpp/bench_filez.cpp $(BUILD)/bench_main.o -o $(BUILD)/bench_filez_cpp

$(BUILD)/bench_hashmap_cpp: perfo/cpp/bench_hashmap.cpp $(BUILD)/bench_main.o
	$(CXX) $(CXXFLAGS) $(BENCH_FLAGS) perfo/cpp/bench_hashmap.cpp $(BUILD)/bench_main.o -o $(BUILD)/bench_hashmap_cpp

$(BUILD)/bench_linkedlist_cpp: perfo/cpp/bench_linkedlist.cpp $(BUILD)/bench_main.o
	$(CXX) $(CXXFLAGS) $(BENCH_FLAGS) perfo/cpp/bench_linkedlist.cpp $(BUILD)/bench_main.o -o $(BUILD)/bench_linkedlist_cpp

$(BUILD)/bench_pool_cpp: perfo/cpp/bench_pool.cpp $(BUILD)/bench_main.o
	$(CXX) $(CXXFLAGS) $(BENCH_FLAGS) perfo/cpp/bench_pool.cpp $(BUILD)/bench_main.o -o $(BUILD)/bench_pool_cpp

$(BUILD)/bench_stringz_cpp: private CXXSTD = -std=c++23
$(BUILD)/bench_stringz_cpp: perfo/cpp/bench_stringz.cpp $(BUILD)/bench_main.o
	$(CXX) $(CXXFLAGS) $(BENCH_FLAGS) perfo/cpp/bench_stringz.cpp $(BUILD)/bench_main.o -o $(BUILD)/bench_stringz_cpp

$(BUILD)/bench_vector_cpp: perfo/cpp/bench_vector.cpp $(BUILD)/bench_main.o
	$(CXX) $(CXXFLAGS) $(BENCH_FLAGS) perfo/cpp/bench_vector.cpp $(BUILD)/bench_main.o -o $(BUILD)/bench_vector_cpp

# Go benchmarks

$(BUILD)/bench_csv_go: go.mod perfo/go/internal/bench/bench.go perfo/go/internal/bench/clock_linux.go perfo/go/csv/bench_csv.go | $(BUILD)
	$(GO) $(BUILD) -o $(BUILD)/bench_csv_go ./perfo/go/csv

$(BUILD)/bench_fifo_go: go.mod perfo/go/internal/bench/bench.go perfo/go/internal/bench/clock_linux.go perfo/go/fifo/bench_fifo.go | $(BUILD)
	$(GO) $(BUILD) -o $(BUILD)/bench_fifo_go ./perfo/go/fifo

$(BUILD)/bench_filez_go: go.mod perfo/go/internal/bench/bench.go perfo/go/internal/bench/clock_linux.go perfo/go/filez/bench_filez.go | $(BUILD)
	$(GO) $(BUILD) -o $(BUILD)/bench_filez_go ./perfo/go/filez

$(BUILD)/bench_hashmap_go: go.mod perfo/go/internal/bench/bench.go perfo/go/internal/bench/clock_linux.go perfo/go/hashmap/bench_hashmap.go | $(BUILD)
	$(GO) $(BUILD) -o $(BUILD)/bench_hashmap_go ./perfo/go/hashmap

$(BUILD)/bench_linkedlist_go: go.mod perfo/go/internal/bench/bench.go perfo/go/internal/bench/clock_linux.go perfo/go/linkedlist/bench_linkedlist.go | $(BUILD)
	$(GO) $(BUILD) -o $(BUILD)/bench_linkedlist_go ./perfo/go/linkedlist

$(BUILD)/bench_pool_go: go.mod perfo/go/internal/bench/bench.go perfo/go/internal/bench/clock_linux.go perfo/go/pool/bench_pool.go | $(BUILD)
	$(GO) $(BUILD) -o $(BUILD)/bench_pool_go ./perfo/go/pool

$(BUILD)/bench_socket_go: go.mod perfo/go/internal/bench/bench.go perfo/go/internal/bench/clock_linux.go perfo/go/socket/bench_socket.go | $(BUILD)
	$(GO) $(BUILD) -o $(BUILD)/bench_socket_go ./perfo/go/socket

$(BUILD)/bench_stringz_go: go.mod perfo/go/internal/bench/bench.go perfo/go/internal/bench/clock_linux.go perfo/go/stringz/bench_stringz.go | $(BUILD)
	$(GO) $(BUILD) -o $(BUILD)/bench_stringz_go ./perfo/go/stringz

$(BUILD)/bench_vector_go: go.mod perfo/go/internal/bench/bench.go perfo/go/internal/bench/clock_linux.go perfo/go/vector/bench_vector.go | $(BUILD)
	$(GO) $(BUILD) -o $(BUILD)/bench_vector_go ./perfo/go/vector
