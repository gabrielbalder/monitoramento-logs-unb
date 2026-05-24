#include <gtest/gtest.h>
#include <string>
#include <vector>
#include "monitora_logs.hpp"

TEST(MonitoraLogsTest, ArquivoInexistente) {
    bool resultado = verifica_arquivo_existe("fantasma.txt");
    EXPECT_FALSE(resultado);
}

TEST(MonitoraLogsTest, ListaDeLogsInexistente) {
    std::vector<std::string> lista = le_lista_logs("logs_fantasma.txt");
    EXPECT_EQ(lista.size(), 0);
}
