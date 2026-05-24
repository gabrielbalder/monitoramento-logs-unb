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

TEST(MonitoraLogsTest, GeraNomeTotalComCaminhoWindows) {
    // Simulando o exemplo exato do enunciado da UnB
    std::string resultado = gera_nome_arquivo_total("c:\\logs\\log1.txt");
    
    // O sistema deve ignorar as pastas e colocar "total_" na frente do nome
    EXPECT_EQ(resultado, "total_log1.txt");
}
