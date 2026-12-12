##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## Makefile
##

## ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ VARIABLES ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#             ~~~~~~~~~~~~~~~~~~~~ src variables ~~~~~~~~~~~~~~~~~~~            

#	global file lists
SRC_DIR	=	src/
SRC	:=	\
	$(sort $(shell find $(SRC_DIR) -type f -name '*.cpp'))
OBJ	:=	$(SRC:%.cpp=%.o)
HEADERS	=	$(sort $(shell find ./include -type f -name '*.hpp'))
PROJECT_FILES	=	$(SRC) $(HEADERS)

#             ~~~~~~~~~~~~ conventionnal makefile flags ~~~~~~~~~~~~            
SHELL = /bin/sh
MAKE	=	make

#             ~~~~~~~~~~~~~~~~~~ linker variables ~~~~~~~~~~~~~~~~~~            
LDFLAGS	=	-L./
LDLIBS	=	-lsfml-graphics -lsfml-window -lsfml-system

#             ~~~~~~~~~~~~~~~~~~~ compiler values ~~~~~~~~~~~~~~~~~~            
CXX	=	g++
CXXFLAGS	=	-std=c++20 -Wall -Wextra -Wpedantic -O0 # CPP (compiler) FLAGS
CPPFLAGS	=	-iquote./include # C(lang) P(re) P(rocessor) FLAGS

#             ~~~~~~~~~~~~~~~~~~~~~ bin name(s) ~~~~~~~~~~~~~~~~~~~~            
BIN	=	myFractal

#             ~~~~~~~~~~~~~~~~~~~~~~~~ libs ~~~~~~~~~~~~~~~~~~~~~~~~            
LIBS	=	# libfoo.a ...

#             ~~~~~~~~~~~~ clang linter/fixer commands ~~~~~~~~~~~~~            
CLANG_TIDY	=	clang-tidy
CLANG_TIDY_FLAGS	=	--config-file=.clang-tidy -p=.
#	parallel clang-tidy (one job per core by default)
RUN_CLANG_TIDY	=	run-clang-tidy
RUN_CLANG_TIDY_JOBS	=	$(shell nproc)
RUN_CLANG_TIDY_FLAGS	=	\
	-config-file=.clang-tidy -p=. -j $(RUN_CLANG_TIDY_JOBS) -quiet
CLANG_FORMAT	=	clang-format

#             ~~~~~~~~~~~~~~~~~~~~~~~ debug ~~~~~~~~~~~~~~~~~~~~~~~~            
DEBUG_BIN	=	$(BIN).debug
DEBUG_OBJ_DIR	=	debugObjs
DEBUG_CPPFLAGS += -DDEBUG
DEBUG_CXXFLAGS += -g3 --coverage
DEBUG_LDLIBS	=	-lcriterion
GCOVR_OUT	=	.coverage.txt
DEBUG_OBJ	=	$(addprefix $(DEBUG_OBJ_DIR)/, $(OBJ))
#	debug objects without any main, linked with the tests
DEBUG_TEST_OBJ	=	$(filter-out %/main.o, $(DEBUG_OBJ))
TEST_SRC	=	$(sort $(shell find ./tests -type f -name '*.cpp'))
TESTS_BIN	=	crit_tests

#             ~~~~~~~~~~~~~~~~~~~~~~~ debug Tsan ~~~~~~~~~~~~~~~~~~~
TSAN_BIN	=	$(BIN).tsan
TSAN_DEBUG_OBJ_DIR	=	tsanDebugObjs
TSAN_DEBUG_CXXFLAGS += $(DEBUG_CXXFLAGS) -fsanitize=thread
TSAN_DEBUG_OBJ	=	$(addprefix $(TSAN_DEBUG_OBJ_DIR)/, $(OBJ))

#             ~~~~~~~~~~~~~~~~~~~~~~~ debug Asan ~~~~~~~~~~~~~~~~~~~
AUBSAN_BIN	=	$(BIN).aubsan
AUBSAN_DEBUG_OBJ_DIR	=	aubsanDebugObjs
AUBSAN_DEBUG_CXXFLAGS += $(DEBUG_CXXFLAGS) -fsanitize=address,undefined
AUBSAN_DEBUG_OBJ	=	$(addprefix $(AUBSAN_DEBUG_OBJ_DIR)/, $(OBJ))

## ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ RECIPES ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#             ~~~~~~~~~~~~~~~~~~~ standard recipes ~~~~~~~~~~~~~~~~~            

all: $(BIN)

re: fclean all

#             ~~~~~~~~~~~~~~~~~ clang linter/fixer ~~~~~~~~~~~~~~~~~            

compile_commands.json: fclean
	bear -- make re

tidylint: compile_commands.json
	$(CLANG_TIDY) $(CLANG_TIDY_FLAGS) $(PROJECT_FILES)

formatlint: compile_commands.json
	$(CLANG_FORMAT) --dry-run $(SRC)

tidyfix: compile_commands.json
	$(CLANG_TIDY) $(CLANG_TIDY_FLAGS) -fix $(PROJECT_FILES)

formatfix: compile_commands.json
	$(CLANG_FORMAT) -i $(SRC)

lintall: tidylint formatlint

fixall: tidyfix formatlint formatfix

#	parallel versions: run-clang-tidy lints every file of compile_commands.json
para_tidylint: compile_commands.json
	$(RUN_CLANG_TIDY) $(RUN_CLANG_TIDY_FLAGS) $(SRC)

para_tidyfix: compile_commands.json
	$(RUN_CLANG_TIDY) $(RUN_CLANG_TIDY_FLAGS) -fix $(SRC)

para_fixall: para_tidyfix formatlint formatfix

#             ~~~~~~~~~~~~~~~~~~~~~~~~ clean ~~~~~~~~~~~~~~~~~~~~~~~            

mostlyclean:	# Like 'clean', but refrains from deleting a few files that
#				  people normally don’t want to recompile.
	$(RM) $(OBJ) $(GCOVR_OUT)

clean: mostlyclean

fclean: clean docs_fclean debug_fclean allsan_fclean
	$(RM) $(BIN) compile_commands.json

#             ~~~~~~~~~~~~~~~~~~~~~~~ binaries ~~~~~~~~~~~~~~~~~~~~~            

$(BIN): $(OBJ)
	$(CXX) $(LDFLAGS) $(CPPFLAGS) $(CXXFLAGS)	\
		-o $(BIN) $(OBJ) $(LDLIBS)

$(DEBUG_BIN): $(DEBUG_OBJ)
	$(CXX) $(LDFLAGS) $(CPPFLAGS) $(DEBUG_CPPFLAGS) $(CXXFLAGS)	\
		$(DEBUG_CXXFLAGS) -o $(DEBUG_BIN)	\
		$(DEBUG_OBJ) $(LDLIBS)

#             ~~~~~~~~~~~~~~~~~~~~~~~ sanitizers ~~~~~~~~~~~~~~~~~~~~~

$(TSAN_DEBUG_OBJ_DIR)/%.o: CPPFLAGS += $(DEBUG_CPPFLAGS)
$(TSAN_DEBUG_OBJ_DIR)/%.o: CXXFLAGS += $(TSAN_DEBUG_CXXFLAGS)
$(TSAN_DEBUG_OBJ_DIR)/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c -o $@ $<

$(AUBSAN_DEBUG_OBJ_DIR)/%.o: CPPFLAGS += $(DEBUG_CPPFLAGS)
$(AUBSAN_DEBUG_OBJ_DIR)/%.o: CXXFLAGS += $(AUBSAN_DEBUG_CXXFLAGS)
$(AUBSAN_DEBUG_OBJ_DIR)/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c -o $@ $<

$(TSAN_BIN): $(TSAN_DEBUG_OBJ)
	$(CXX) $(LDFLAGS) $(CPPFLAGS) $(DEBUG_CPPFLAGS) $(CXXFLAGS)	\
		$(TSAN_DEBUG_CXXFLAGS) -o $(TSAN_BIN)	\
		$(TSAN_DEBUG_OBJ) $(LDLIBS)

$(AUBSAN_BIN): $(AUBSAN_DEBUG_OBJ)
	$(CXX) $(LDFLAGS) $(CPPFLAGS) $(DEBUG_CPPFLAGS) $(CXXFLAGS)	\
		$(AUBSAN_DEBUG_CXXFLAGS) -o $(AUBSAN_BIN)	\
		$(AUBSAN_DEBUG_OBJ) $(LDLIBS)

aubsan: $(AUBSAN_BIN)
	./$(AUBSAN_BIN)

tsan: $(TSAN_BIN)
	setarch $(uname -m) -R ./$(TSAN_BIN) -i out -d 200,150 -t 4

allsan: aubsan tsan

allsan_clean:
	$(RM) -r $(TSAN_BIN)
	$(RM) -r $(AUBSAN_BIN)

allsan_fclean: allsan_clean
	$(RM) -r $(TSAN_DEBUG_OBJ_DIR)
	$(RM) -r $(AUBSAN_DEBUG_OBJ_DIR)

allsan_re: allsan_fclean allsan

#             ~~~~~~~~~~~~~~~~~~~~~~ libraries ~~~~~~~~~~~~~~~~~~~~~            

libs: $(LIBS)

lib%.a:
	make -C libs/lib$*

#             ~~~~~~~~~~~~~~~~~~~~~~ debug ~~~~~~~~~~~~~~~~~~~~~~~~~            

$(DEBUG_OBJ_DIR)/%.o: CPPFLAGS += $(DEBUG_CPPFLAGS)
$(DEBUG_OBJ_DIR)/%.o: CXXFLAGS += $(DEBUG_CXXFLAGS)
$(DEBUG_OBJ_DIR)/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c -o $@ $<

debug_clean:
	$(RM) -r $(DEBUG_OBJ_DIR)

debug_fclean: debug_clean
	$(RM) $(DEBUG_BIN) $(TESTS_BIN)
	$(RM) $(TESTS_BIN)-*.gcda $(TESTS_BIN)-*.gcno

debug: $(DEBUG_BIN)

debug_re: debug_fclean debug

#             ~~~~~~~~~~~~~~~~~~~~~~~~ tests ~~~~~~~~~~~~~~~~~~~~~~~            

# criterion
$(TESTS_BIN): LDLIBS += $(DEBUG_LDLIBS)
$(TESTS_BIN):	$(DEBUG_TEST_OBJ) $(TEST_SRC)
	$(CXX) $(LDFLAGS) $(CPPFLAGS) $(DEBUG_CPPFLAGS) $(CXXFLAGS)	\
		$(DEBUG_CXXFLAGS) -o $(TESTS_BIN) $(DEBUG_TEST_OBJ) $(TEST_SRC)	\
		$(LDLIBS)

# coverage
$(GCOVR_OUT): $(TESTS_BIN)
	./$(TESTS_BIN)
	gcovr --txt $(GCOVR_OUT)

# all
tests_run: $(TESTS_BIN) $(GCOVR_OUT)
	@cat $(GCOVR_OUT)

#             ~~~~~~~~~~~~~~~~~~~~~~~~ docs ~~~~~~~~~~~~~~~~~~~~~~~~            

docs:
	doxygen Doxyfile

docs_fclean:
	$(RM) -r docs/html

docs_re: docs_fclean docs

#             ~~~~~~~~~~~~~~~~~~~ special targets ~~~~~~~~~~~~~~~~~~            

.PHONY: all clean debug docs docs_fclean docs_re fclean fixall formatfix	\
		formatlint libs lintall mostlyclean re tests_run tidyfix tidylint 	\
		debug_clean debug_fclean debug_re para_tidylint para_tidyfix		\
		para_fixall allsan aubsan tsan

.NOTPARALLEL: re lintall fixall para_fixall
