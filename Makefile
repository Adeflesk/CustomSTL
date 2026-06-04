CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I.
COVERAGE_FLAGS = -fprofile-arcs -ftest-coverage
SANITIZE_FLAGS = -fsanitize=address,undefined -fno-omit-frame-pointer

SRCS = test/test_main.cpp \
       test/vendor/catch_amalgamated.cpp \
       test/test_searching.cpp \
       test/test_sorting.cpp \
       test/test_vector.cpp \
       test/test_singlylinkedlist.cpp \
       test/test_doublylinkedlist.cpp \
       test/test_stack_queue.cpp \
       test/test_bst.cpp \
       test/test_hashtable.cpp \
       test/test_heap.cpp \
       test/test_graph.cpp \
       test/test_graph_algorithms.cpp

OBJS = $(SRCS:.cpp=.o)
TEST_BIN = test_runner

.PHONY: all clean coverage sanitize

all: $(TEST_BIN)

$(TEST_BIN): $(OBJS)
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) -c $< -o $@

coverage: $(TEST_BIN)
	./$(TEST_BIN)
	gcov test/test_searching.cpp test/test_sorting.cpp test/test_vector.cpp \
	     test/test_singlylinkedlist.cpp test/test_doublylinkedlist.cpp \
	     test/test_stack_queue.cpp test/test_bst.cpp test/test_hashtable.cpp \
	     test/test_heap.cpp test/test_graph.cpp test/test_graph_algorithms.cpp

sanitize:
	$(CXX) $(CXXFLAGS) $(SANITIZE_FLAGS) -o $(TEST_BIN)_sanitized $(SRCS)
	./$(TEST_BIN)_sanitized
	rm -f $(TEST_BIN)_sanitized

clean:
	rm -f $(OBJS) $(TEST_BIN) $(TEST_BIN)_sanitized
	rm -f test/*.gcda test/*.gcno test/*.gcov
	rm -f test/vendor/*.gcda test/vendor/*.gcno
	rm -f *.gcov
