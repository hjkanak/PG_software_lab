CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra
BUILD    := build

ALGOS := matrix/gemm \
         graph/bfs graph/dfs graph/sssp \
         graph/bellman_ford graph/floyd_warshall \
         graph/triangle_counting graph/betweenness graph/connected_components \
         graph/mst graph/maxflow graph/coloring graph/pagerank \
         optimization/gradient_descent \
         ml/kmeans ml/fastmap

GENERATORS := gen_graph gen_matrix gen_points gen_distance

COMMON_SRC := common/io_utils.cpp common/csr_graph.cpp common/driver_utils.cpp
COMMON_OBJ := $(patsubst common/%.cpp,$(BUILD)/common/%.o,$(COMMON_SRC))

ALGO_BINS := $(foreach a,$(ALGOS),$(BUILD)/$(notdir $(a)))
GEN_BINS  := $(foreach g,$(GENERATORS),$(BUILD)/tools/$(g))

.PHONY: all algorithms tools wrapper clean $(notdir $(ALGOS)) $(GENERATORS)

all: algorithms tools wrapper

algorithms: $(ALGO_BINS)
tools: $(GEN_BINS) $(BUILD)/tools/cross_check
wrapper: $(BUILD)/wrapper

# Object files of the shared code.
$(BUILD)/common/%.o: common/%.cpp $(wildcard common/*.hpp)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -Icommon -c $< -o $@

# One rule per algorithm: build/<name> from every .cpp in its folder + common code.
define ALGO_RULE
$(BUILD)/$(notdir $(1)): $(wildcard algorithms/$(1)/*.cpp) $(wildcard algorithms/$(1)/*.hpp) $(COMMON_OBJ)
	@mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) -Icommon -Ialgorithms/$(1) $(wildcard algorithms/$(1)/*.cpp) $(COMMON_OBJ) -o $$@
$(notdir $(1)): $(BUILD)/$(notdir $(1))
endef
$(foreach a,$(ALGOS),$(eval $(call ALGO_RULE,$(a))))

# Test data generators (single-file programs).
$(BUILD)/tools/%: tools/generators/%.cpp
	@mkdir -p $(BUILD)/tools
	$(CXX) $(CXXFLAGS) $< -o $@

$(foreach g,$(GENERATORS),$(eval $(g): $(BUILD)/tools/$(g)))

# Cross-check of Bellman-Ford against Floyd-Warshall.
$(BUILD)/tools/cross_check: tools/cross_check.cpp algorithms/graph/bellman_ford/bellman_ford.cpp \
    algorithms/graph/floyd_warshall/floyd_warshall.cpp $(COMMON_OBJ)
	@mkdir -p $(BUILD)/tools
	$(CXX) $(CXXFLAGS) -Icommon -Ialgorithms/graph/bellman_ford -Ialgorithms/graph/floyd_warshall \
	    tools/cross_check.cpp algorithms/graph/bellman_ford/bellman_ford.cpp \
	    algorithms/graph/floyd_warshall/floyd_warshall.cpp $(COMMON_OBJ) -o $@

# The menu program.
$(BUILD)/wrapper: wrapper/wrapper.cpp
	@mkdir -p $(BUILD)
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -rf $(BUILD)
