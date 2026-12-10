CC      ?= gcc
CFLAGS  ?= -std=c11 -Wall -Wextra -Werror -O2
SRC     := $(wildcard src/*.c)
HDR     := $(wildcard src/*.h)
BIN     := lenguajito

# En Windows el interprete se llama python; en Linux y macOS, python3.
PYTHON  ?= $(if $(filter Windows_NT,$(OS)),python,python3)

.PHONY: all test test-oficial test-hito1 test-hito2 test-hito3 test-hito4 test-propias clean

all: $(BIN)

# En Windows gcc escribe lenguajito.exe, pero tests/run.py busca 'lenguajito'
# sin extension: se crea la copia con python (msys2 trata los dos nombres como
# el mismo archivo, por eso no sirve cp). En Linux no se ejecuta esta linea.
$(BIN): $(SRC) $(HDR)
	$(CC) $(CFLAGS) -o $@ $(SRC)
ifeq ($(OS),Windows_NT)
	@$(PYTHON) -c "import shutil; shutil.copyfile('$(BIN).exe', '$(BIN)')"
endif

test: test-oficial test-propias

test-oficial: $(BIN)
	$(PYTHON) tests/run.py

test-hito1: $(BIN)
	$(PYTHON) tests/run.py --hito1
	$(PYTHON) tests/propias/run.py --hito1

test-hito2: $(BIN)
	$(PYTHON) tests/run.py --hito2
	$(PYTHON) tests/propias/run.py --hito2

test-hito3: $(BIN)
	$(PYTHON) tests/run.py --hito3
	$(PYTHON) tests/propias/run.py --hito3

test-hito4: $(BIN)
	$(PYTHON) tests/run.py --hito4
	$(PYTHON) tests/propias/test_backend.py

test-propias: $(BIN)
	$(PYTHON) tests/propias/run.py
	$(PYTHON) tests/propias/test_temporales.py
	$(PYTHON) tests/propias/test_backend.py
	$(PYTHON) pruebas_propias/run.py

clean:
	rm -f $(BIN) $(BIN).exe
