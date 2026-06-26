# ================= PROJECT SETTINGS =================
progname := main

BUILDS := builds

ifeq ($(MAKECMDGOALS),release)
    BUILD_DIR := $(BUILDS)/release
else
    BUILD_DIR := $(BUILDS)/debug
endif

CXX = g++
CXXFLAGS = -Wall -Wextra -Werror -std=c++11 -Iheaders -MMD -MP -Wno-missing-field-initializers -Wno-implicit-fallthrough

debug:   CXXFLAGS += -g3
release: CXXFLAGS += -O2 -DNDEBUG

# ================= GTEST =================
GTEST_LIBS = -lgtest -lpthread
UTEST_SRC  = main_utest.cpp

BENCH_LIBS = -lbenchmark -lpthread
BENCH_SRC  = main_bench.cpp

UTEST_BIN  = $(BUILD_DIR)/utest
BENCH_BIN  = $(BUILD_DIR)/bench

# ================= SOURCES =================
CORE_SOURCES = $(wildcard templates/*.cpp)
MAIN_SOURCE  = $(progname).cpp

SOURCES = $(CORE_SOURCES) $(MAIN_SOURCE)

PREPROCS  = $(SOURCES:%.cpp=$(BUILD_DIR)/%.ii)
ASSEMBLES = $(SOURCES:%.cpp=$(BUILD_DIR)/%.s)
OBJS      = $(SOURCES:%.cpp=$(BUILD_DIR)/%.o)
CORE_OBJS = $(CORE_SOURCES:%.cpp=$(BUILD_DIR)/%.o)

# ================= TEST FILES =================
TESTS = $(notdir $(wildcard tests/*))

# ================= DEFAULT TARGETS =================
debug: qa 
release: qa

qa: $(BUILD_DIR)/$(progname) $(TESTS)

# ================= TEST RUNNER =================
$(TESTS): $(BUILD_DIR)/$(progname)
	@echo "\e[1;36m----Running $@----\e[0m"
	@mkdir -p $(BUILD_DIR)/tests/$@
	@./$< < ./tests/$@/$@.input > $(BUILD_DIR)/tests/$@/$@.output \
		|| echo "\t\e[1mNegative case...\e[0m"
	@diff -q $(BUILD_DIR)/tests/$@/$@.output ./tests/$@/$@.expected \
		&& echo "\t\e[1;92m$@ PASSED\e[0m" \
		|| echo "\t\e[1;91m$@ FAILED\e[0m"

# ================= RUN =================
run: $(BUILD_DIR)/$(progname)
	@echo "\e[4;32m----Running \e[4;34m$(progname)\e[4;32m----\e[0m"
	@./$<

# ================= BUILD EXECUTABLE =================
$(BUILD_DIR)/$(progname): $(OBJS)
	@echo "\e[4;93m---- Building $(progname) ($(BUILD_DIR)) ----\e[0m"
	@mkdir -p $(BUILD_DIR)
	@$(CXX) $(CXXFLAGS) $^ -o $@
	@ln -f $@ $(progname)
	@echo "\e[1;92mHard link created: ./$(progname)\e[0m"

# ================= UNIT TEST =================
utest: $(UTEST_BIN)
	@echo "\e[4;36m---- Running Google Tests ----\e[0m"
	@./$(UTEST_BIN)

bench: $(BENCH_BIN)
	@echo "\e[4;36m---- Running Google Benchmark ----\e[0m"
	@./$(BENCH_BIN)

$(UTEST_BIN): $(CORE_OBJS) $(UTEST_SRC)
	@echo "\e[4;93m---- Building Unit Tests ($(BUILD_DIR)) ----\e[0m"
	@mkdir -p $(BUILD_DIR)
	@$(CXX) $(CXXFLAGS) $(CORE_OBJS) $(UTEST_SRC) -o $@ $(GTEST_LIBS)

$(BENCH_BIN): $(CORE_OBJS) $(BENCH_SRC)
	@echo "\e[4;93m---- Building Unit Tests ($(BUILD_DIR)) ----\e[0m"
	@mkdir -p $(BUILD_DIR)
	@$(CXX) $(CXXFLAGS) $(CORE_OBJS) $(BENCH_SRC) -o $@ $(BENCH_LIBS)
# ================= PREPROCESS =================
$(BUILD_DIR)/%.ii: %.cpp
	@mkdir -p $(dir $@)
	@echo "\e[4;93m---- Preprocessing $< ----\e[0m"
	@$(CXX) -E $(CXXFLAGS) $< -o $@

# ================= ASSEMBLY =================
$(BUILD_DIR)/%.s: $(BUILD_DIR)/%.ii
	@echo "\e[4;93m---- Assembly $< ----\e[0m"
	@$(CXX) -S $(CXXFLAGS) $< -o $@

# ================= OBJECT =================
$(BUILD_DIR)/%.o: $(BUILD_DIR)/%.s
	@echo "\e[4;93m---- Object $< ----\e[0m"
	@$(CXX) -c $(CXXFLAGS) $< -o $@

# ================= DEPENDENCIES =================
-include $(OBJS:.o=.d)
-include $(CORE_OBJS:.o=.d)

# ================= CLEAN =================
clean:
	@echo "\e[4;95m----Cleaning----\e[0m"
	@rm -rf $(BUILDS)
	@rm -f $(progname)

# ================= OPTIONAL: AUTO-GITIGNORE =================
.gitignore:
	@echo $(progname) > .gitignore

# ================= TEST DIRECTORY =================
testdir:
	-@mkdir tests

# ================= MAKE TEST =================
mt%: testdir
	@echo "\e[4;34m----Making test$*----\e[0m"
	@echo "\t\e[1;34m----Creating test$* folder----\e[0m"
	-@mkdir -p tests/test$*
	@echo "\t\e[1;34m----Creating test$* .input & .expected ----\e[0m"
	-@touch tests/test$*/test$*.input
	-@touch tests/test$*/test$*.expected

# ================= MAKE CPP FILE =================
cppfile:
	@touch ./$(progname).cpp
	@echo '#include <iostream>' > $(progname).cpp
	@echo '' >> $(progname).cpp
	@echo 'int' >> $(progname).cpp
	@echo 'main()' >> $(progname).cpp
	@echo '{' >> $(progname).cpp
	@echo '    return 0;' >> $(progname).cpp
	@echo '}' >> $(progname).cpp

folders:
	-@mkdir templates
	-@mkdir headers

class: folders
	@read -p "Enter filename: " name; \
	if [ -n "$$name" ]; then \
		touch ./templates/$$name.cpp; \
		touch ./headers/$$name.hpp; \
	else \
		echo "No filename entered!"; \
	fi
full: utest bench
# ================= PHONY =================
.PHONY: debug release qa clean run testdir cppfile utest
.PRECIOUS: $(PREPROCS) $(ASSEMBLES)
.SECONDARY: $(PREPROCS) $(ASSEMBLES)