LIBNAME = zed
VER_MAJOR = 1
VER_MINOR = 13
VER_CUTOFF_COMMIT = 47e53a6fe23d9dbd7d03a67ff4a40bc12a20b665

#Auto-calculate patch version based on current commit.
#If patch version can't be calculated, just use the OS name.
LATEST_COMMIT = $(shell git rev-parse HEAD)
ifeq ($(LATEST_COMMIT),)
ifeq ($(OS),Windows_NT)
VER_PATCH = Windows
else
VER_PATCH = Linux
endif
else
VER_PATCH = $(shell git rev-list --count $(VER_CUTOFF_COMMIT)..HEAD^)
endif

ifeq ($(VER_PATCH),)
ifeq ($(OS),Windows_NT)
VER_PATCH = Windows
else
VER_PATCH = Linux
endif
endif

LIBDIR = /usr/lib
ICLDIR = /usr/include

D0 = $(sort $(dir $(wildcard z/*/)))
D1 = $(sort $(dir $(wildcard $(D0)*/)))
DIRS := $(sort $(dir $(wildcard $(D1)*/)) $(D0) $(D1) )
SRCS := $(wildcard $(addsuffix *.cpp, $(DIRS)))
HEADERS := $(wildcard $(addsuffix *.hpp, $(DIRS))) $(wildcard z/*.hpp)
OBJS := $(patsubst %.cpp,%.o,$(SRCS)) z/version.o
DEPENDS := $(patsubst %.cpp,%.d,$(SRCS)) z/version.d

LIBFULL = $(LIBNAME).$(VER_MAJOR).$(VER_MINOR)

#default compiler
CC = g++

#Little macro for converting text to lowercase
#It's gross but it works on all systems without installing extra libs!
lc = $(subst A,a,$(subst B,b,$(subst C,c,$(subst D,d,$(subst E,e,$(subst F,f,$(subst G,g,$(subst H,h,$(subst I,i,$(subst J,j,$(subst K,k,$(subst L,l,$(subst M,m,$(subst N,n,$(subst O,o,$(subst P,p,$(subst Q,q,$(subst R,r,$(subst S,s,$(subst T,t,$(subst U,u,$(subst V,v,$(subst W,w,$(subst X,x,$(subst Y,y,$(subst Z,z,$1))))))))))))))))))))))))))

#Linux is default target
TGT := $(call lc,$(TARGET))
ifneq ($(filter $(TGT),lin nix linux),)
TGT :=
endif

# 64-bit Windows
ifneq ($(filter $(TGT),win64 win windows),)
TGT := windows
CC = x86_64-w64-mingw32-g++
else
# 32-bit Windows
ifeq ($(TGT),win32)
TGT := windows
CC = i686-w64-mingw32-g++
else
ifneq ($(filter $(TGT),web webasm webassembly),)
TGT := webassembly
CC = em++
else

#If not Windows, Linux or Webassembly, error.
ifneq ($(TGT),)
$(error ERROR: Invalid `TARGET=...` flag. Should be one of `win64`, `win32`, `linux`, or `web`)
endif

endif
endif
endif

LN = $(CC)

#Automatically use latest std supported, if not manually specified.
ifeq ($(OS),Windows_NT)
STD = c++17
else
STD = $(shell scripts/cxx_latest_version.sh $(CC))
endif
#Fallback to 17 if nothing else.
ifeq ($(STD),)
STD = c++17
endif

ifeq ($(OS),Windows_NT)
VERSION_SCRIPT = scripts\build_version.bat
else
VERSION_SCRIPT = scripts/build_version.sh
endif

#If we're cross-compiling for Windows, set the OS variable to Windows_NT.
ifneq (,$(findstring mingw,$(CC)))
OS = Windows_NT
endif

ARCH = $(shell $(CC) -dumpmachine)

BITS =
ifeq ($(findstring x86_64,$(ARCH)),x86_64)
BITS = 64
else
ifeq ($(findstring i686,$(ARCH)),i686)
BITS = 32
else
ifeq ($(findstring wasm,$(ARCH)),wasm)
BITS = 64
endif
endif
endif
ifeq ($(BITS),)
CCTARGET =
else
CCTARGET = -m$(BITS)
endif


#Generate for specified std and arch,
#Show all warnings & handle exceptions,
#Let compiler know we're making a library,
#And separate the data & function sections so that unused symbols can be stripped.
#Also, some versions of GCC will falsely complain about "writing 1 byte into a region of size 0". Disable this warning with `-Wno-stringop-overflow`.
CCFLAGS = -std=$(STD) $(CCTARGET)
ifneq ($(TGT),webassembly)
CCFLAGS += -W -Wall -Wextra -Wno-psabi -Werror -Wno-stringop-overflow
endif
CCFLAGS += -pedantic -fexceptions -fPIC \
	-fdata-sections -ffunction-sections \
	$(EXTRA_CFLAGS)

LFLAGS = -shared $(CCTARGET) $(EXTRA_LFLAGS)

STATIC_LIB = lib$(LIBNAME).a

OLEVEL = $(OPT)

# opt defaults to -O3
ifndef OPT
OLEVEL = 3
endif

ifneq (,$(findstring $(OPT),F f Fast FAST))
OLEVEL = fast
endif
ifneq (,$(findstring $(OPT),S s size Size SIZE))
OLEVEL = s
endif

# if debug flag is not set
ifndef DEBUG
CCFLAGS += -O$(OLEVEL)
LFLAGS += -s
endif
ifdef DEBUG
CCFLAGS += -g$(DEBUG) -O$(OLEVEL) -DDEBUG
endif

# if rm exists use that, otherwise try Windows' "del"
ifeq (, $(shell rm --version))
RM = del
RMDIR = rd /s /q
else
RM = rm -f
RMDIR = rm -rf
endif

ifeq ($(TGT),webassembly)
AR = emar
else
AR = ar
endif

ifeq ($(OS),Windows_NT)
RMOBJS = $(subst /,\,$(OBJS))
SHARED_LIB = $(LIBNAME).dll
else
# link to std::filesystem if c++17 and linux
ifneq (,$(findstring $(STD),c++17 gnu++17 c++20 gnu++20 c++23 gnu++23 c++26 gnu++26))
ifneq ($(TGT),webassembly)
LFLAGS += -lstdc++fs
endif
endif
LFLAGS += -ldl
RMOBJS = $(OBJS)
SHARED_LIB = lib$(LIBNAME)-$(VER_MAJOR).$(VER_MINOR).so
endif

SONAME1 = lib$(LIBNAME).so.$(VER_MAJOR)
SONAME2 = lib$(LIBNAME).so

default: dynamic static headers

all: dynamic static headers examples lint tests

static: $(STATIC_LIB)
dynamic: $(SHARED_LIB)
shared: $(SHARED_LIB)

headers: libzed-headers.zip

libzed-headers.zip: $(HEADERS)
	zip -r $@ z -i '*.hpp'

install: static dynamic
	cp *.a $(LIBDIR)/
	cp $(SHARED_LIB) $(LIBDIR)/$(SHARED_LIB)
	rm -f $(LIBDIR)/$(SONAME1) $(LIBDIR)/$(SONAME2)
	ln -s $(LIBDIR)/$(SHARED_LIB) $(LIBDIR)/$(SONAME1)
	ln -s $(LIBDIR)/$(SHARED_LIB) $(LIBDIR)/$(SONAME2)
	ldconfig
	find z -name '*.hpp' -exec cp --parents '{}' $(ICLDIR) ';'

uninstall:
	rm -f $(LIBDIR)/lib$(LIBNAME)*
	ldconfig
	rm -rf $(ICLDIR)/z

examples: static
	$(MAKE) -C examples/ STD=$(STD)

test: tests
tests: static
	$(MAKE) -C tests/ STD=$(STD)
	./tests/bin/run_tests "$(FILTER)"

benchmark: benchmarks
benchmarks: static
	$(MAKE) -C benchmarks/ STD=$(STD)
	./benchmarks/bin/run_benchmarks "$(FILTER)"

coverage-html: tests
	$(MAKE) -C tests coverage.html STD=$(STD)
coverage: tests
	$(MAKE) -C tests coverage STD=$(STD)

$(SHARED_LIB): $(OBJS)
	$(LN) -o $@ $^ $(LFLAGS)

$(STATIC_LIB): $(OBJS)
	$(AR) rcs $@ $^
	ranlib $@

-include $(DEPENDS)

%.o: %.cpp %.hpp
	$(CC) $(CCFLAGS) -MMD -MP -o $@ -c $<

z/core/string.o: z/core/string.cpp z/core/string.hpp $(wildcard z/core/string/*.hpp)
	$(CC) $(CCFLAGS) -MMD -MP -o $@ -c $<

z/file/library.o: z/file/library.cpp z/file/library.hpp
	$(CC) $(CCFLAGS) -MMD -MP -o $@ -c $<

z/version.cpp: $(VERSION_SCRIPT) z/version.hpp
	$< $@ $(VER_MAJOR).$(VER_MINOR).$(VER_PATCH) $(STD)

clean: cleanbin cleanobjs cleandox cleancov
	$(RM) z/version.cpp libzed-headers.zip
	$(MAKE) clean -C examples/
	$(MAKE) clean -C tests/

cleanobjs:
	$(RM) $(RMOBJS) $(DEPENDS)

cleanbin:
	$(RM) driver *.so *.dll *.a

cleancov:
	$(RM) $(patsubst %.cpp,%.gcno,$(SRCS))

cleandox:
	$(RMDIR) html
	$(RM) *.log
	$(RM) Doxypages/examples.dox

rebuild: clean default

lint: lint.log
	@cat $^

lint.log: $(HEADERS) $(wildcard examples/src/*.cpp)
	@find z/ -type f \( -name '*.cpp' -or -name '*.hpp' \) -not -name '*Constructors.hpp' -not -name 'utf*.hpp' -not -name 'ascii.hpp' -not -name 'shared.hpp' -not -name version.cpp | xargs -P8 -I{} clang-tidy {} -header-filter=.* -- -std=c++17 -m64 -W -Wall -Wextra -Wno-psabi -Werror -pedantic -fexceptions -fPIC -fdata-sections -ffunction-sections -O3 -Wno-unused-private-field > lint.log 2>/dev/null || { cat $@; [ "$$(cat $@)" = '' ] && echo 'ERROR: Is clang-tidy installed?' && rm $@ -f; exit 1; }

format:
	find . -type f \( -name '*.cpp' -or -name '*.hpp' \) -not -name 'catch_amalgamated.*' -not -name version.cpp | xargs -P8 -I{} sh -c 'echo Formatting {}; clang-format -i {}'

try-format:
	@find . -type f \( -name '*.cpp' -or -name '*.hpp' \) -not -name 'catch_amalgamated.*' -not -name version.cpp | xargs -P8 -I{} sh -c 'clang-format --dry-run -Werror -i {}'

dox: docs
docs: html
	@cat doxygen.log

html: $(HEADERS) Doxyfile $(wildcard Doxypages/*.dox) Doxypages/examples.dox $(wildcard examples/src/*.cpp) README.md
	$(RMDIR) html
	PROJECT_NUMBER=$(VER_MAJOR).$(VER_MINOR).$(VER_PATCH) doxygen
	cp tests/coverage.html tests/coverage.svg html/ 2>/dev/null || :

Doxypages/examples.dox: examples/src/*.cpp
	@{ echo '/**'; for file in $^; do echo "@example $$(basename $$file)"; done; echo '*/'; } > $@

count-loc:
	@find z -type f \( -name "*.cpp" -o -name "*.hpp" \) -exec wc -l {} +

get-version:
	@echo $(VER_MAJOR).$(VER_MINOR).$(VER_PATCH)

get-revision:
	git rev-parse HEAD

.PHONY: rebuild clean cleanobjs cleanbin cleancov cleandox default headers install uninstall examples static dynamic shared all lint test tests benchmark benchmarks docs dox format try-format count-loc get-version get-revision coverage coverage-html
