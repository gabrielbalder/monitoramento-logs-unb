# Variáveis de compilação
CXX = g++
CXXFLAGS = -std=c++14 -Wall -g -fprofile-arcs -ftest-coverage
LIBS = -lgtest_main -lgtest -lpthread

# Alvos principais
all: testa_monitora_logs

# Compila o executável de testes
testa_monitora_logs: monitora_logs.o testa_monitora_logs.o
	$(CXX) $(CXXFLAGS) monitora_logs.o testa_monitora_logs.o -o testa_monitora_logs $(LIBS)

# Compila o módulo
monitora_logs.o: monitora_logs.cpp monitora_logs.hpp
	$(CXX) $(CXXFLAGS) -c monitora_logs.cpp

# Compila o arquivo de testes
testa_monitora_logs.o: testa_monitora_logs.cpp monitora_logs.hpp
	$(CXX) $(CXXFLAGS) -c testa_monitora_logs.cpp

# 1) Executa os testes (TDD)
test: testa_monitora_logs
	./testa_monitora_logs

# 2) Verificador de estilo (Google Style / cpplint)
lint:
	cpplint --filter=-runtime/references,-legal/copyright,-build/include_subdir monitora_logs.cpp monitora_logs.hpp testa_monitora_logs.cpp

# 3) Verificador estático (cppcheck)
check:
	cppcheck --enable=warning .

# 4) Verificador dinâmico (Valgrind)
valgrind: testa_monitora_logs
	valgrind ./testa_monitora_logs

# 5) Verificador de cobertura (gcov)
coverage: test
	gcov monitora_logs.cpp

# Limpeza dos arquivos gerados
clean:
	rm -f *.o *.gcda *.gcno *.gcov testa_monitora_logs